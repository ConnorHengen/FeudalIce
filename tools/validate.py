"""Run with blender -b --factory-startup --python-exit-code 1 -P tools/validate.py"""

import bpy, json, pathlib

assets = pathlib.Path("assets").resolve()
teams = json.loads((assets / "teams.json").read_text())
assert len(teams) == 10
for i, t in enumerate(teams):
    assert t["arena"] and len(t["players"]) == 6
    assert len(set(p["name"] for p in t["players"])) == 6
    assert (assets / f"{i}.png").stat().st_size > 100
    for name in [f"{i}a", f"{i}b", f"hall{i}"]:
        bpy.ops.wm.read_factory_settings(use_empty=True)
        bpy.ops.import_scene.gltf(filepath=str(assets / (name + ".glb")))
        print(name, [(m.name, len(m.vertices)) for m in bpy.data.meshes])
        assert len(bpy.data.meshes["Mesh_0"].vertices) > 100
        if name.startswith("hall"):
            continue
        assert len(bpy.data.armatures[0].bones) == 23 and bpy.data.actions
        for v in bpy.data.meshes["Mesh_0"].vertices:
            assert (
                1 <= len(v.groups) <= 4
                and abs(sum(x.weight for x in v.groups) - 1) < 0.001
            )
print("Validated ten squads, twenty animated skins and ten halls")
