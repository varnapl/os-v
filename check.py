"""Offline SDK checks. The packer only inspects the data inside the VAPP."""
from pathlib import Path
import hashlib
import shutil
import subprocess
from zipfile import ZipFile
import sys
import tempfile
import unittest

import ast
import vbus_data as vd
from services import zeros, kicks, wave, earth
from vgui import pickup


class Examples(unittest.TestCase):
    def test_services(self):
        self.assertEqual(zeros.run("OSV.SCR", bytes(6911)+b"x")[1], b"ZEROS 6911 / 6912 BYTES")
        self.assertIn(b"KICKS 2", kicks.run("A_SYNC.BIN", bytes((128,0,128)))[1])
        for module, name, data in [(zeros,"A.SCR",b"x"), (zeros,"A.BIN",b""),
                                   (kicks,"A_SYNC.BIN",b""), (kicks,"A.BIN",b"x")]:
            with self.assertRaises(ValueError):
                module.run(name, data)

    def test_data(self):
        for service in (earth,wave):
            tree=ast.parse(Path(service.__file__).read_text(encoding="utf-8"))
            self.assertEqual(vd.methods(tree,service.SERVICE["extensions"]),service.VBUS_API["methods"])
        method=wave.VBUS_API["methods"]["PATH"]
        raw=wave.run("PATH.BIN",bytes([75]))[1]
        for rows in (0,1,2040,2048):
            part=raw[:2*rows]
            recovered=bytearray()
            for index in range(1+int(rows>2040)):
                page=vd.page(method,part,index)
                start,total,last,body=vd.unpack(page,"XY01",2)
                self.assertEqual((start,total,last),(index*2040,rows,int(rows<=2040 or index==1)))
                recovered+=body
                with self.assertRaises(ValueError):vd.unpack(page[:-1],"XY01",2)
            self.assertEqual(recovered,part)
        with self.assertRaises(ValueError):wave.run("PATH.BIN",bytes([76]))

    def test_wave_batches(self):
        full = wave.run("LOOP.BIN", b"")[1]
        self.assertEqual(len(full), 1024 * 4)
        batches = [wave.run("SURF.BIN", bytes([i]))[1] for i in range(16)]
        self.assertEqual(full, b"".join(batches))
        for filename, data in [("SURF.BIN", b""), ("SURF.BIN", bytes([16])),
                               ("LOOP.BIN", b"x")]:
            with self.assertRaises(ValueError):
                wave.run(filename, data)

    def test_workshop(self):
        folder = Path("vgui")
        self.assertEqual(hashlib.sha256((folder / "TIMING.TAP").read_bytes()).hexdigest(),
                         pickup.SHA256)
        with ZipFile(folder / "START.ZIP") as archive:
            for name in ("TIMING.ASM", "TIMING.SCR"):
                self.assertEqual(archive.read(name), (folder / name).read_bytes())
        self.assertEqual((folder / "TIMING.SCR").stat().st_size, 6912)

    @unittest.skipUnless(shutil.which("sjasmplus"), "sjasmplus not installed")
    def test_rebuild_examples(self):
        with tempfile.TemporaryDirectory() as tmp:
            for folder in ("ORBIT", "WAVE", "Flow", "RUN"):
                with self.subTest(folder=folder):
                    src = Path("vapp") / folder
                    out = Path(tmp) / (folder.upper() + ".VAPP")
                    binary = out.with_suffix(".BIN")
                    subprocess.run(["sjasmplus", "--nologo", "--inc=vapp", f"--inc={src}",
                                    f"--raw={binary}", str(src / "MAIN.ASM")], check=True)
                    subprocess.run([sys.executable, "-B", "vapp/pack.py", str(src), str(out),
                                    "--bin", str(binary)], check=True)
                    # Compare the actual files, independent of zlib or platform.
                    with ZipFile(out) as new, ZipFile(Path("vapp") / out.name) as expected:
                        self.assertEqual(sorted(new.namelist()), sorted(expected.namelist()))
                        for name in expected.namelist():
                            self.assertEqual(new.read(name), expected.read(name), name)

    def test_pack(self):
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp)/"RET.BIN"
            src.write_bytes(bytes((201,)))
            out = Path(tmp)/"RET.VAPP"
            for args in (["vapp/TEMPLATE",str(out),"--bin",str(src)],
                         [str(out)], ["vapp/ORBIT.VAPP"], ["vapp/WAVE.VAPP"], ["vapp/EARTH.VAPP"], ["vapp/RIFT.VAPP"],
                         ["vapp/RUN.VAPP"], ["vapp/FLOW.VAPP"], ["vgui/TIMING.VAPP"]):
                subprocess.run([sys.executable,"-B","vapp/pack.py",*args],check=True)


if __name__ == "__main__":
    unittest.main()
