"""Count zero bytes in a ZX screen or a binary file."""
SERVICE = dict(id="ZEROS", title="COUNT ZERO BYTES",
               extensions=["BIN", "SCR"], kind="TOOL")


def run(name, data):
    if not data:
        raise ValueError("EMPTY INPUT")
    if name.endswith(".SCR") and len(data) != 6912:
        raise ValueError("BAD SCR SIZE")
    line = f"ZEROS {data.count(0)} / {len(data)} BYTES"
    return {"type": "text"}, line.encode("ascii")
