"""Offline SDK checks. The packer only inspects the data inside the VAPP."""
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

import ast
import vbus_data as vd
from services import zeros, kicks, wave, earth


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

    def test_pack(self):
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp)/"RET.BIN"
            src.write_bytes(bytes((201,)))
            out = Path(tmp)/"RET.VAPP"
            for args in (["vapp/TEMPLATE",str(out),"--bin",str(src)],
                         [str(out)], ["vapp/ORBIT.VAPP"], ["vapp/WAVE.VAPP"], ["vapp/EARTH.VAPP"], ["vapp/RIFT.VAPP"]):
                subprocess.run([sys.executable,"-B","vapp/pack.py",*args],check=True)


if __name__ == "__main__":
    unittest.main()
