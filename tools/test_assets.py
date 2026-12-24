"""Check shipped data without loading a GPU driver."""

from pathlib import Path
import json
import struct

assets = Path(__file__).resolve().parents[1] / "assets"
teams = json.loads((assets / "teams.json").read_text())
assert len(teams) == len({t["arena"] for t in teams}) == 10
roster = [p for t in teams for p in t["players"]]
assert len(roster) == len({p["number"] for p in roster}) == 60
assert all(0 < p["speed"] < 2 and 0 < p["power"] < 2 for p in roster)
assert (assets / "crown.png").read_bytes().startswith(b"\x89PNG")
assert (assets / "Cinzel.ttf").stat().st_size > 50000
for n in range(21):
    assert (assets / f"{n}.ogg").read_bytes().startswith(b"OggS")
for n in range(10):
    assert (assets / f"{n}.png").read_bytes().startswith(b"\x89PNG")
names = (
    [str(i) + suffix for i in range(10) for suffix in "ab"]
    + ["10a", "stick"]
    + ["hall" + str(i) for i in range(10)]
)
for name in names:
    raw = (assets / (name + ".glb")).read_bytes()
    magic, revision, size, length, tag = struct.unpack_from("<4sIII4s", raw)
    assert (magic, revision, size, tag) == (b"glTF", 2, len(raw), b"JSON")
    data = json.loads(raw[20 : 20 + length])
    assert data["buffers"][0]["byteLength"] == len(raw) - length - 28
    prim = data["meshes"][0]["primitives"][0]
    assert data["accessors"][prim["attributes"]["POSITION"]]["count"] % 3 == 0
    if name[0].isdigit():
        assert "TEXCOORD_0" in prim["attributes"]
        assert len(data["skins"][0]["joints"]) == 23
        assert data["animations"] and "WEIGHTS_0" in prim["attributes"]
print("All data and container checks passed")
