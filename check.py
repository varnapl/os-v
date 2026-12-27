"""Offline SDK checks. The packer only inspects the data inside the VAPP."""
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

from services import zeros, kicks


class Examples(unittest.TestCase):
    def test_services(self):
        self.assertEqual(zeros.run("OSV.SCR", bytes(6911)+b"x")[1], b"ZEROS 6911 / 6912 BYTES")
        self.assertIn(b"KICKS 2", kicks.run("A_SYNC.BIN", bytes((128,0,128)))[1])
        for module, name, data in [(zeros,"A.SCR",b"x"), (zeros,"A.BIN",b""),
                                   (kicks,"A_SYNC.BIN",b""), (kicks,"A.BIN",b"x")]:
            with self.assertRaises(ValueError):
                module.run(name, data)

    def test_pack(self):
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp)/"RET.BIN"
            src.write_bytes(bytes((201,)))
            out = Path(tmp)/"RET.VAPP"
            for args in (["vapp/TEMPLATE",str(out),"--bin",str(src)],
                         [str(out)], ["vapp/ORBIT.VAPP"]):
                subprocess.run([sys.executable,"-B","vapp/pack.py",*args],check=True)


if __name__ == "__main__":
    unittest.main()
