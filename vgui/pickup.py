"""OS V workshop. One game, one fixed address, one verified tape."""
import hashlib
from urllib.request import urlopen

SERVICE = dict(id="PICKUP", title="GET TIMING FROM SPECTRUMV.PL",
               extensions=["TXT"], kind="TOOL")
URL = "https://spectrumv.pl/vgui/TIMING.TAP"
SHA256 = "415e881b880fb3d48ddbbdd5f082c03311c8958626fef26b0795fd45c4f3ab22"


def run(name, data):
    if data.strip() != b"TIMING":
        raise ValueError("USE GAME.TXT CONTAINING TIMING")
    with urlopen(URL, timeout=6) as response:
        tape = response.read(1024)
    if hashlib.sha256(tape).hexdigest() != SHA256:
        raise ValueError("TAPE CHECK FAILED")
    item = {"name": "TIMING.TAP", "size": len(tape)}
    return {"type": "files", "entries": [item]}, tape
