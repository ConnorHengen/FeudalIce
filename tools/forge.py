"""Generate glTF 2.0 meshes in metres, Y up, skaters facing +Z."""

import numpy as np, struct, json, math, random
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

out = Path("assets")
teams = []
for i, line in enumerate(
    """Northmen|Valhalla's Fjord|ae1739|ffc05a|.95|1.24|Bjorn Erik Ulf Ivar Harald Leif
Bone Legion|The Frozen Crypt|254941|e4e2bc|1.03|1.05|Marrow Rattle Dust Mort Fang Crypt
Court Fools|The Fool's Court|97228a|a3d22e|1.16|.84|Pip Flip Quip Jack Motley Grin
Free Company|Mercenary Bastion|ce3520|2867be|1.05|1|Marco Paolo Dante Luca Enzo Rocco
Peasant Revolt|Frozen Commons|824629|ffe1aa|1|1.12|Hob Cobb Ned Thom Will Bran
Arcane Order|Astral Observatory|202464|abcafa|1|1.1|Orion Aster Sol Rune Vale Lux
Crimson Court|The Rose Palace|df1632|ffbf2a|1.17|.88|Elise Anne Rose Ada Joan Maeve
Iron Guard|Ironhold Fortress|ffc022|ac1615|.93|1.28|Rolf Gregor Otto Kurt Wolfram Hans
Azure Crusaders|Frozen Citadel|075fd0|f4ffff|1.04|1.03|Pierre Arno Louis Henri Claude Jean
Royal Lions|Crownstone Castle|173792|ffda71|1.06|1.06|Edwin Arthur Leon Gavin Hugh Roland""".splitlines()
):
    name, arena, a, b, s, p, names = line.split("|")
    teams.append(
        dict(
            name=name,
            arena=arena,
            home=a,
            away=b,
            players=[
                dict(
                    name=n,
                    number=10 * i + k + 1,
                    speed=round(float(s) * r, 3),
                    power=round(float(p) * (2 - r), 3),
                )
                for k, (n, r) in enumerate(
                    zip(names.split(), [1, 1.06, 1.04, 0.96, 0.94, 1])
                )
            ],
        )
    )
    im = Image.new("RGBA", (256, 288))
    d = ImageDraw.Draw(im)
    for j, c in [(0, "#11192a"), (5, "#ffcf74"), (13, "#" + a)]:
        d.polygon(
            [
                (8 + j, 25 + j),
                (128, 3 + j),
                (248 - j, 25 + j),
                (237 - j, 175),
                (200 - j, 231 - j),
                (128, 284 - j),
                (56 + j, 231 - j),
                (19 + j, 175),
            ],
            fill=c,
        )
    ink = "#" + b
    edge = "#151829"

    def poly(*coords):
        d.polygon(coords, ink, edge, width=4)

    def orb(x, y, r, color):
        d.ellipse((x - r, y - r, x + r, y + r), color, edge, width=3)

    def crown():
        poly(68, 95, 54, 46, 96, 67, 128, 30, 160, 67, 202, 46, 188, 95)

    if i == 0:
        for s in [-1, 1]:
            poly(
                128 + 41 * s,
                99,
                128 + 76 * s,
                85,
                128 + 88 * s,
                50,
                128 + 91 * s,
                116,
                128 + 55 * s,
                145,
            )
        poly(
            67, 156, 75, 105, 128, 68, 181, 105, 189, 156, 142, 149, 128, 218, 114, 149
        )
    elif i == 1:
        orb(128, 139, 61, ink)
        crown()
        d.rectangle((96, 171, 160, 211), ink, edge, width=3)
        for x in [104, 152]:
            orb(x, 142, 15, edge)
        for x in [114, 128, 142]:
            d.line((x, 193, x, 211), edge, width=4)
    elif i == 2:
        poly(79, 175, 51, 89, 109, 117, 128, 56, 147, 117, 205, 89, 177, 175)
        for x, y in [(51, 89), (128, 56), (205, 89)]:
            orb(x, y, 16, ink)
    elif i == 3:
        poly(128, 38, 202, 136, 128, 234, 54, 136)
        d.polygon((128, 83, 166, 136, 128, 189, 90, 136), "#" + a)
    elif i == 4:
        for s in [-1, 1]:
            d.line((128 - s * 55, 204, 128 + s * 48, 92), ink, width=15)
            poly(128 + 7 * s, 54, 128 + 82 * s, 105, 128 + 82 * s, 129, 128 + 2 * s, 78)
    elif i == 5:
        orb(119, 137, 78, ink)
        orb(154, 111, 67, "#" + a)
        d.polygon(
            (
                157,
                73,
                168,
                102,
                196,
                115,
                168,
                126,
                157,
                155,
                147,
                126,
                119,
                115,
                147,
                102,
            ),
            ink,
        )
    elif i == 6:
        crown()
        for k in range(6):
            orb(
                128 + 40 * math.sin(k * math.pi / 3),
                155 + 40 * math.cos(k * math.pi / 3),
                26,
                ink,
            )
        orb(128, 155, 26, "#" + a)
    elif i == 7:
        for y in (50, 120):
            poly(
                55, y + 71, 128, y, 201, y + 71, 201, y + 112, 128, y + 45, 55, y + 112
            )
    elif i == 8:
        for y in (64, 119, 174):
            d.rectangle((46, y, 210, y + 26), ink)
    else:
        # Rampant lion, split tail and raised forepaws.
        poly(
            84,
            201,
            100,
            174,
            89,
            154,
            113,
            120,
            85,
            122,
            60,
            112,
            47,
            114,
            44,
            100,
            58,
            103,
            59,
            94,
            70,
            102,
            95,
            104,
            114,
            91,
            92,
            90,
            79,
            78,
            82,
            66,
            100,
            65,
            110,
            49,
            132,
            48,
            150,
            38,
            146,
            56,
            164,
            69,
            154,
            72,
            164,
            86,
            151,
            84,
            160,
            107,
            143,
            101,
            149,
            130,
            163,
            149,
            159,
            177,
            177,
            200,
            174,
            217,
            142,
            217,
            150,
            206,
            158,
            204,
            139,
            189,
            124,
            181,
            113,
            202,
            112,
            218,
            71,
            218,
            72,
            208,
        )
        d.line([(125, 109), (92, 145), (55, 142), (53, 132)], ink, width=12)
        d.line(
            [
                (152, 162),
                (180, 160),
                (191, 139),
                (174, 112),
                (175, 87),
                (197, 77),
                (206, 89),
                (199, 103),
            ],
            ink,
            width=9,
        )
        poly(189, 96, 211, 100, 201, 117)
        orb(111, 65, 4, edge)
        d.line([(139, 133), (124, 148), (144, 159)], edge, width=5)
        d.line([(138, 60), (125, 84), (136, 80), (128, 99)], edge, width=4)
    for x, y in [(24, 41), (232, 41), (128, 258)]:
        orb(x, y, 5, "#f8d986")
    # Forge a directional highlight along the enamel and brass.
    pixels = np.array(im).astype(float)
    yy, xx = np.mgrid[:288, :256]
    gain = (
        0.92
        + 0.15 * np.cos((xx + yy) / 61)
        + 0.19 * np.exp(-(((xx + yy - 148) / 24) ** 2))
        + 0.028 * np.sin(xx * 4 + yy)
    )
    pixels[:, :, :3] *= gain[:, :, None]
    im = Image.fromarray(np.clip(pixels, 0, 255).astype("uint8"))
    im.save(out / f"{i}.png")
(out / "teams.json").write_text(json.dumps(teams, indent=2))


def reset():
    global nodes, pos, ids, verts, normals, colors, joints
    nodes = []
    pos = []
    ids = {}
    verts = []
    normals = []
    colors = []
    joints = []


def bone(name, parent, x, y, z):
    ids[name] = len(nodes)
    v = np.array([x, y, z], float)
    if parent:
        k = ids[parent]
        nodes[k].setdefault("children", []).append(len(nodes))
        v -= pos[k]
    nodes.append(
        dict(name="mixamorig:" + name if parent else name, translation=v.tolist())
    )
    pos.append(np.array([x, y, z]))


def part(name, c, x, y, z, w, h, l, n=8, t=0.8, dx=0, dz=0):
    rgb = np.array(list(bytes.fromhex(c)))
    rings = [
        [
            np.array(
                [
                    x + math.cos(k * math.tau / n + math.pi / n) * w * r + dx * j,
                    y + h * j,
                    z + math.sin(k * math.tau / n + math.pi / n) * l * r + dz * j,
                ]
            )
            for k in range(n)
        ]
        for j, r in [(0, 1), (1, t)]
    ]

    def tri(a, b, f):
        v = np.cross(b - a, f - a)
        v /= np.linalg.norm(v)
        verts.extend([a, b, f])
        normals.extend([v] * 3)
        colors.extend([[*np.clip(rgb * random.uniform(0.85, 1.09), 0, 255), 255]] * 3)
        joints.extend([[ids.get(name, 0), 0, 0, 0]] * 3)

    for k in range(n):
        a, b = rings[0][k - 1 : k + 1] if k else (rings[0][-1], rings[0][0])
        q, r = rings[1][k - 1], rings[1][k]
        tri(a, q, b)
        tri(b, q, r)
        tri(a, b, np.array([x, y, z]))
        tri(r, q, np.array([x + dx, y + h, z + dz]))


def sculpt(name, c, x, z, profile, n=12):
    # Smooth rings with elliptical cross sections, shaped cheeks and tapered joints.
    rgb = np.array(list(bytes.fromhex(c)))
    rows = []
    for j, (y, w, d) in enumerate(profile):
        low = profile[max(j - 1, 0)]
        high = profile[min(j + 1, len(profile) - 1)]
        slope = ((low[1] + low[2]) - (high[1] + high[2])) / (2 * (high[0] - low[0]))
        row = []
        for k in range(n):
            a = k * math.tau / n
            u, v = math.cos(a), math.sin(a)
            normal = np.array([u, slope, v * w / d])
            row.append(([x + w * u, y, z + d * v], normal / np.linalg.norm(normal)))
        rows.append(row)
    for lo, hi in zip(rows, rows[1:]):
        for k in range(n):
            tint = random.uniform(0.96, 1.04)
            for p, normal in [lo[k - 1], hi[k - 1], lo[k], lo[k], hi[k - 1], hi[k]]:
                verts.append(p)
                normals.append(normal)
                colors.append([*np.clip(rgb * tint, 0, 255), 255])
                joints.append([ids[name], 0, 0, 0])


def sleeve(name, color, side, profile):
    start = len(verts)
    sculpt(name, color, 0, 0, [(d, r, r * 0.94) for d, r in profile], 10)
    for index in range(start, len(verts)):
        x, y, z = verts[index]
        verts[index] = [side * y, 1.44 - side * x, z]
        x, y, z = normals[index]
        normals[index] = [side * y, -side * x, z]


def save(path):
    data = bytearray()
    views = []
    acc = []

    def add(values, typ="VEC3", code=5126):
        a = np.array(values, {5126: "<f4", 5121: "u1"}[code])
        views.append(dict(buffer=0, byteOffset=len(data), byteLength=a.nbytes))
        data.extend(a.tobytes())
        acc.append(
            dict(bufferView=len(views) - 1, componentType=code, count=len(a), type=typ)
        )
        if typ in ["VEC3", "SCALAR"]:
            acc[-1].update(min=a.min(axis=0).tolist(), max=a.max(axis=0).tolist())
        return len(acc) - 1

    attr = dict(
        POSITION=add(verts), NORMAL=add(normals), COLOR_0=add(colors, "VEC4", 5121)
    )
    acc[-1]["normalized"] = True
    if nodes:
        # Texture coordinates in bind pose keep the jersey print attached while leaning.
        uv = []
        for (x, y, z), joint in zip(verts, joints):
            uv.append(
                [0.5 + x * 1.84, (1.483 - y) * 2.43] if joint[0] == 4 else [-10, -10]
            )
        attr["TEXCOORD_0"] = add(uv, "VEC2")
    doc = dict(
        asset=dict(version="2.0"),
        scene=0,
        scenes=[dict(nodes=[0, len(nodes)] if nodes else [0])],
        nodes=nodes,
        meshes=[dict(primitives=[dict(attributes=attr, material=0)])],
        materials=[dict(doubleSided=True)],
        accessors=acc,
        bufferViews=views,
    )
    if nodes:
        attr.update(
            JOINTS_0=add(joints, "VEC4", 5121),
            WEIGHTS_0=add([[1, 0, 0, 0]] * len(verts), "VEC4"),
        )
        matrices = []
        for v in pos:
            m = np.eye(4)
            m[3, :3] = -v
            matrices.append(m.flatten())
        doc["skins"] = [
            dict(
                joints=list(range(len(nodes))),
                inverseBindMatrices=add(matrices, "MAT4"),
            )
        ]
        doc["animations"] = [
            dict(
                name="Stride",
                channels=[
                    dict(
                        sampler=j,
                        target=dict(node=ids[side + "UpLeg"], path="rotation"),
                    )
                    for j, side in enumerate(["Left", "Right"])
                ],
                samplers=[
                    dict(
                        input=add([[0], [0.25], [0.5]], "SCALAR"),
                        output=add(
                            [[s * k, 0, 0, math.sqrt(0.96)] for k in [1, -1, 1]], "VEC4"
                        ),
                    )
                    for s in [0.2, -0.2]
                ],
            )
        ]
        nodes.append(dict(mesh=0, skin=0))
    else:
        nodes.append(dict(mesh=0))
    doc["buffers"] = [dict(byteLength=len(data))]
    b = json.dumps(doc).encode()
    b += b" " * (-len(b) % 4)
    (out / (path + ".glb")).write_bytes(
        struct.pack("<4sIII4s", b"glTF", 2, 28 + len(b) + len(data), len(b), b"JSON")
        + b
        + struct.pack("<I4s", len(data), b"BIN\0")
        + data
    )


random.seed(4)
steel = "728397"
gold = "f6bd54"
dark = "211d29"
white = "fff3d2"
for i, team in enumerate(teams + [dict(home="151822", away="ffffff")]):
    for away in range(1 if i == 10 else 2):
        reset()
        a, b = team["home"], team["away"]
        if away:
            a, b = b, a
        skin = white if i == 1 else "e4a474"
        bone("Root", None, 0, 0, 0)
        parent = "Root"
        for name, y in zip(
            ["Hips", "Spine", "Spine1", "Spine2", "Neck", "Head"],
            [0.94, 1, 1.19, 1.38, 1.54, 1.6],
        ):
            bone(name, parent, 0, y, 0)
            parent = name
        H = "Head"
        S = "Spine2"
        if i == 1:
            part(S, white, 0, 0.96, -0.07, 0.055, 0.56, 0.054)
            for y in range(5):
                part(S, white, 0, 1.15 + 0.077 * y, 0, 0.19 + 0.018 * y, 0.04, 0.15)
        else:
            sculpt(
                S,
                a,
                0,
                0,
                [
                    (0.94, 0.19, 0.15),
                    (1.06, 0.235, 0.19),
                    (1.17, 0.26, 0.21),
                    (1.34, 0.33, 0.25),
                    (1.44, 0.36, 0.235),
                    (1.52, 0.28, 0.19),
                    (1.57, 0.16, 0.14),
                ],
                16,
            )
        part("Hips", a, 0, 0.75, 0, 0.32 if i != 5 else 0.4, 0.31, 0.245, 10, 0.7)
        part("Hips", b, 0, 0.75, 0, 0.324, 0.06, 0.25, 10, 0.97)
        part("Hips", dark, 0, 0.99, 0, 0.247, 0.085, 0.203)
        part("Hips", gold, 0, 1, 0.19, 0.073, 0.067, 0.03, 4)
        for y in ([1.14, 1.31, 1.46] if i == 8 else [1.4]):
            if i != 1:
                part(
                    S,
                    b,
                    0,
                    y,
                    0,
                    0.26 + (y - 1.2) * 0.18,
                    0.07,
                    0.2 + (y - 1.2) * 0.11,
                    10,
                    1,
                )
        part(S, steel, 0, 1.47, 0, 0.25, 0.14, 0.22)
        jaw = [
            0.166,
            0.124,
            0.138,
            0.148,
            0.157,
            0.158,
            0.128,
            0.161,
            0.155,
            0.155,
            0.153,
        ][i]
        sculpt(
            H,
            skin,
            0,
            0.05,
            [
                (1.535, 0.06, 0.09),
                (1.565, jaw * 0.85, 0.15),
                (1.61, jaw, 0.165),
                (1.68, 0.19, 0.169),
                (1.74, 0.178, 0.153),
                (1.82, 0.18, 0.173),
                (1.91, 0.14, 0.124),
                (1.935, 0.01, 0.01),
            ],
            16,
        )
        for sign in [-1, 1]:
            if i != 1:
                sculpt(
                    H,
                    skin,
                    sign * 0.107,
                    0.12,
                    [
                        (1.625, 0.018, 0.02),
                        (1.664, 0.052, 0.065),
                        (1.685, 0.048, 0.061),
                        (1.705, 0.02, 0.02),
                    ],
                    10,
                )
            if i != 1:
                part(H, "241721", sign * 0.059, 1.713, 0.229, 0.012, 0.035, 0.012, 7, 1)
        if i != 1:
            part(H, "d08e64", 0, 1.665, 0.224, 0.038, 0.082, 0.048, 5, 0.45)
            part(H, "833e32", 0, 1.624, 0.216, 0.059, 0.016, 0.012, 6, 0.96)
        else:
            for x in range(-2, 3):
                part(H, white, x * 0.037, 1.52, 0.176, 0.017, 0.073, 0.023, 4)
        part("Hips", gold, 0, 0.793, 0, 0.313, 0.018, 0.24, 12, 0.98)
        if i == 10:
            for j in [-2, -1, 0, 1, 2]:
                for z in [-1, 1]:
                    part(
                        S,
                        white,
                        j * 0.095,
                        1.08,
                        z * 0.158,
                        0.029,
                        0.419,
                        0.034,
                        5,
                        1,
                        j * 0.017,
                        z * 0.055,
                    )
        if i in [5, 6, 9]:
            for x in [-0.09, 0.09]:
                part(S, gold, x, 1.38, 0.218, 0.036, 0.062, 0.026)
        if i == 7:
            for s in [-1, 1]:
                part(
                    S, b, s * 0.167, 1.16, 0.19, 0.047, 0.225, 0.025, 5, 0.9, -s * 0.167
                )
        if i == 5:
            for x, y in [(-0.135, 1.22), (0, 1.36), (0.126, 1.14)]:
                part(S, white, x, y, 0.185, 0.042, 0.071, 0.032, 4, 0.05)
        if i == 4:
            part("Hips", "58422f", 0.227, 0.852, 0.135, 0.103, 0.13, 0.076)
        if i == 3:
            part(H, "9d2024", 0, 1.83, 0, 0.234, 0.16, 0.214, 9, 0.45)
        if i == 2:
            for s in [-1, 1]:
                part(H, gold, s * 0.31, 2.001, 0, 0.052, 0.071, 0.05)

        hair = [
            "884024",
            white,
            a,
            "542712",
            "714328",
            white,
            gold,
            steel,
            steel,
            "6a3719",
            dark,
        ][i]
        part(H, hair, 0, 1.57, -0.062, 0.188, 0.32, 0.14, 10)
        if i in [7, 9, 8]:
            beard = ["9e461f", "533027", "39271c"][i - 7]
            for s in [-1, 1]:
                sculpt(
                    H,
                    beard,
                    s * 0.148,
                    0.084,
                    [
                        (1.543, 0.018, 0.048),
                        (1.602, 0.046, 0.07),
                        (1.698, 0.038, 0.053),
                        (1.751, 0.023, 0.021),
                    ],
                    8,
                )
                if i != 9:
                    part(
                        H,
                        beard,
                        0.077 * s,
                        1.603,
                        0.219,
                        0.057,
                        0.058,
                        0.029,
                        8,
                        0.66,
                        -0.055 * s,
                    )
            if i != 9:
                sculpt(
                    H,
                    beard,
                    0,
                    0.091,
                    [
                        (1.403, 0.023, 0.04),
                        (1.482, 0.126, 0.11),
                        (1.58, 0.165, 0.149),
                        (1.612, 0.151, 0.118),
                    ],
                    12,
                )
            else:
                part(H, "5d281c", 0, 1.599, 0.21, 0.091, 0.043, 0.016, 8, 1)
                part(H, white, 0, 1.615, 0.224, 0.076, 0.022, 0.01, 8, 1)
        if i in [0, 3, 4, 5]:
            part(H, hair, 0, 1.36, 0.173, 0.056, 0.272, 0.059, 7, 2.38)
        if i in [0, 7, 8, 9, 10]:
            sculpt(
                H,
                steel if i != 7 else "b08244",
                0,
                0,
                [
                    (1.79, 0.226, 0.239),
                    (1.86, 0.225, 0.237),
                    (1.948, 0.178, 0.201),
                    (2.002, 0.107, 0.132),
                    (2.028, 0.008, 0.012),
                ],
                16,
            )
            sculpt(
                H,
                gold,
                0,
                0,
                [(1.799, 0.23, 0.248), (1.817, 0.232, 0.25), (1.834, 0.226, 0.24)],
                16,
            )
            sculpt(
                H,
                steel if i != 7 else "ad6d32",
                0,
                0,
                [(2.001, 0.058, 0.062), (2.035, 0.046, 0.044), (2.062, 0.015, 0.018)],
                8,
            )
            for j in range(12):
                theta = j * math.pi / 6
                part(
                    H,
                    "ffe6a6",
                    0.228 * math.cos(theta),
                    1.801,
                    0.245 * math.sin(theta),
                    0.013,
                    0.022,
                    0.014,
                    5,
                )
            for side in [-1, 1]:
                part(
                    H, steel, 0.188 * side, 1.596, -0.018, 0.043, 0.221, 0.137, 8, 1.34
                )
        elif i != 1:
            part(
                H,
                steel if i in [0, 7, 8] else a,
                0,
                1.81,
                0,
                0.209,
                0.39 if i == 5 else 0.182,
                0.216,
                10,
                0.05 if i in [5, 7] else 0.6,
            )
            part(
                H,
                gold if i != 3 else a,
                0,
                1.8,
                0,
                0.32 if i == 3 else 0.211,
                0.046,
                0.22,
                10,
                1,
            )
        if i == 3:
            part(H, white, 0.14, 1.85, 0, 0.04, 0.36, 0.06, 6, 0.35, 0.2)
        for s, side in [(-1, "Left"), (1, "Right")]:
            if i != 1:
                part(H, skin, s * 0.158, 1.652, 0.026, 0.041, 0.103, 0.039)
                part(
                    H,
                    "482718",
                    s * 0.073,
                    1.763,
                    0.21,
                    0.066,
                    0.024,
                    0.023,
                    5,
                    1,
                    s * 0.019,
                )
                if i in [0, 3, 4, 5]:
                    part(H, hair, s * 0.036, 1.63, 0.217, 0.063, 0.03, 0.04, 6, 0.77)
            part(H, dark, s * 0.067, 1.699, 0.196, 0.049, 0.062, 0.022, 5)
            part(
                H,
                "10ffff" if i == 1 else white,
                s * 0.066,
                1.71,
                0.217,
                0.041,
                0.036,
                0.01,
            )
            if i in [0, 2, 6]:
                part(
                    H,
                    white if i == 0 else b,
                    s * 0.144,
                    1.87,
                    0,
                    0.083,
                    0.16,
                    0.08,
                    7,
                    0.58,
                    s * 0.155,
                )
                if i == 0:
                    part(
                        H,
                        white,
                        s * 0.299,
                        2.03,
                        0,
                        0.05,
                        0.16,
                        0.05,
                        7,
                        0.05,
                        -s * 0.03,
                    )
            if i == 6:
                part(H, gold, s * 0.162, 1.34, -0.05, 0.057, 0.49, 0.067)
            parent = S
            for key, x in zip(
                ["Shoulder", "Arm", "ForeArm", "Hand"], [0.15, 0.306, 0.645, 0.964]
            ):
                bone(side + key, parent, x * s, 1.44, 0)
                parent = side + key
            arm = side + "Arm"
            fore = side + "ForeArm"
            sculpt(
                arm,
                a if i != 1 else steel,
                s * 0.346,
                0,
                [
                    (1.28, 0.114, 0.117),
                    (1.36, 0.174, 0.196),
                    (1.45, 0.19, 0.221),
                    (1.54, 0.17, 0.188),
                    (1.598, 0.104, 0.121),
                    (1.612, 0.014, 0.021),
                ],
            )
            sculpt(
                arm,
                white if i == 9 else b,
                s * 0.346,
                0,
                [(1.34, 0.174, 0.191), (1.39, 0.19, 0.216), (1.41, 0.191, 0.22)],
            )
            part(arm, gold, s * 0.346, 1.402, 0, 0.202, 0.022, 0.232, 12, 1)
            if i == 1:
                sleeve(arm, white, s, [(0.32, 0.044), (0.595, 0.035), (0.66, 0.06)])
                sleeve(fore, white, s, [(0.635, 0.056), (0.712, 0.035), (0.94, 0.044)])
            else:
                sleeve(
                    arm,
                    skin if i == 0 else a,
                    s,
                    [
                        (0.31, 0.094),
                        (0.461, 0.136),
                        (0.521, 0.127),
                        (0.613, 0.098),
                        (0.676, 0.113),
                    ],
                )
                sleeve(arm, b, s, [(0.505, 0.133), (0.552, 0.122)])
                sleeve(
                    fore,
                    steel if i in [0, 7, 8, 9] else b,
                    s,
                    [
                        (0.609, 0.068),
                        (0.656, 0.131),
                        (0.733, 0.135),
                        (0.85, 0.109),
                        (0.954, 0.085),
                    ],
                )
            sleeve(
                fore,
                dark,
                s,
                [(0.781, 0.115), (0.816, 0.131), (0.925, 0.115), (0.972, 0.09)],
            )
            sleeve(fore, gold, s, [(0.794, 0.132), (0.811, 0.134)])
            sleeve(
                side + "Hand",
                "472b21",
                s,
                [
                    (0.896, 0.06),
                    (0.944, 0.111),
                    (1.038, 0.123),
                    (1.096, 0.083),
                    (1.128, 0.01),
                ],
            )
            for j in range(3):
                part(
                    side + "Hand",
                    "614639",
                    s * 1.021,
                    1.366 + j * 0.05,
                    0.078,
                    0.082,
                    0.039,
                    0.054,
                    5,
                    0.95,
                )
            part(side + "Hand", b, s * 0.952, 1.393, 0.108, 0.037, 0.09, 0.059, 6)
            parent = "Hips"
            for key, y in zip(
                ["UpLeg", "Leg", "Foot", "ToeBase"], [0.94, 0.545, 0.146, 0.075]
            ):
                bone(side + key, parent, 0.144 * s, y, 0.16 if key == "ToeBase" else 0)
                parent = side + key
            x = 0.144 * s
            part(
                side + "UpLeg",
                white if i == 1 else b,
                x,
                0.48,
                0,
                0.054 if i == 1 else 0.122,
                0.47,
                0.112,
            )
            part(
                side + "Leg",
                steel if i in [7, 8, 9] else a,
                x,
                0.156,
                0,
                0.087,
                0.4,
                0.102,
                8,
                1.34,
            )
            sculpt(
                side + "Leg",
                steel if i in [0, 7, 8, 9] else b,
                x,
                0.069,
                [
                    (0.391, 0.071, 0.071),
                    (0.478, 0.134, 0.114),
                    (0.55, 0.119, 0.103),
                    (0.588, 0.064, 0.044),
                ],
            )
            part(side + "Leg", b, x, 0.309, 0, 0.112, 0.052, 0.125, 10, 1.09)
            part(side + "Leg", gold, x, 0.365, 0, 0.12, 0.018, 0.128, 10, 1)
            sculpt(
                side + "UpLeg",
                dark if i != 1 else white,
                x,
                0,
                [
                    (0.535, 0.089, 0.088),
                    (0.659, 0.132, 0.143),
                    (0.755, 0.146, 0.162),
                    (0.94, 0.11, 0.1),
                ],
            )
            part(side + "Foot", dark, x, 0.06, 0.06, 0.113, 0.166, 0.213, 8, 0.78)
            part(side + "Foot", steel, x, 0, 0.06, 0.027, 0.068, 0.23, 4, 1)
        # Exaggerate the heads, gauntlets and chest for high camera readability.
        for j, (boneid, *_) in enumerate(joints):
            center = pos[boneid]
            scale = 1.22 if boneid == 6 else 1.24 if boneid in [10, 18] else 1
            verts[j] = center + (np.array(verts[j]) - center) * scale
        save(str(i) + ("b" if away else "a"))
    if i == 10:
        break
    reset()
    for x in range(-32, 33, 4):
        for z in [-21, 21]:
            h = 6 + (i % 3) + random.random()
            stone = [
                "49526b",
                "303738",
                "84566e",
                "7d6355",
                "876246",
                "34356e",
                "b07870",
                "4b535d",
                "7191b3",
                "817572",
            ][i]
            part("", stone, x, 0, z, 3, h, 2, 4, 1)
            part("", team["home"], x, 2.9, z * 0.922, 1.08, 3, 0.16, 4, 1)
            part("", team["away"], x, 3.2, z * 0.916, 0.21, 2.3, 0.13, 4, 1)
            if i % 2 == 0:
                for j in [-1, 0, 1]:
                    part("", stone, x + j * 1.42, h, z * 0.935, 0.64, 0.85, 0.63, 4, 1)
            if i in [1, 5, 8]:
                part("", team["away"], x, h, z, 0.56, 3.5, 0.55, 6, 0.02)
            if i in [0, 4, 3]:
                for j in [-1, 1]:
                    part("", "5c3526", x + j * 1.72, 0, z * 0.915, 0.226, h, 0.22, 6, 1)
            part(
                "",
                team["home"],
                x,
                h,
                z,
                2.7,
                1 + i * 0.34,
                2,
                4,
                0.05 if i % 2 else 0.78,
            )
            part("", gold, x, 4, z * 0.934, 0.28, 1, 0.28)
    save("hall" + str(i))
reset()
part("", "a96932", 0, 0, 0, 0.04, 1, 0.04, 4, 1)
part("", dark, 0, 0, 0.138, 0.057, 0.085, 0.29, 4, 1)
save("stick")
