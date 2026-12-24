# Development checklist and decisions

## Implemented

- [x] Native C++20, CMake presets, OpenGL 3.3, raylib 5.5 pinned by commit and archive digest. Offline runtime. Vendored nlohmann JSON 3.11.3.
- [x] Exhibition, practice, shootout and a saved single-player elimination Cup. Three periods, sudden death and alternating shootout attempts. Local controls, AI opponents, pause, results and replay.
- [x] Ten clubs, six named players per club, home and away skins, one rigged official, ten hall models, crests, a reusable stick, procedural ice shading and animated crowds.
- [x] Generated title music, menu feedback, impact, whistle, skate, horn and crowd effects, two outcome cues and ten club stings.
- [x] Simulation tests, content checks, headless Blender import checks, Linux package build and graphics smoke path.

## Design

The simulation in src/game.hpp advances at 120 Hz. The rink uses X for attack and Z for its width. Puck altitude is independent. Swept goal-plane crossing accounts for puck radius. A rounded rectangle constrains player and puck motion. Twelve skaters and one puck permit direct pairwise checks. These constraints favor a small custom solver over Jolt. A general rigid body and ragdoll engine would add complexity without improving the current skating model. Exact replay across architectures is not guaranteed.

src/main.cpp owns input, menus, fixed step accumulation, a rolling 250-tick replay buffer, camera, saves and audio. src/cup.hpp maintains the bracket. src/view.hpp owns resources and constructs runtime poses. The rig uses 23 joints with rigid normalized weights and jersey UVs. The renderer solves bent arms toward two grip locations, rotates the stick from the upper grip and procedurally adjusts stride, stance, impacts and celebration. The included GLB stride clip is an editable authoring example. The game generates its poses in C++. The rink, boards, goals, benches and spectators are composed at runtime with a faction hall.

## Editing and testing

Edit assets/teams.json before building. Keep ten entries and six players in center, wings, defenders, goalie order. Colors are six-digit RGB. Speed and power multiply the simulation defaults. assets/balance.json tunes movement, shooting, penalties and recovery. Change uniforms and crest geometry in tools/forge.py. Running it overwrites generated meshes, teams.json and crest PNGs. Run from the repository root with Python 3, NumPy and Pillow. The generator directly writes binary glTF and uses a fixed seed. Import the GLBs into Blender for inspection. Preserve joint order, unit scale, facing along positive Z and original bind pose. The current loader requires the generated hierarchy.

```sh
python3 tools/forge.py
python3 tools/test_assets.py
blender -b --factory-startup --python-exit-code 1 -P tools/validate.py
```

CTest runs tests/checks.cpp plus content checks when Python is available. The executable accepts --smoke on a graphical desktop to exercise menus, all faction matchups and shootout setup. It writes frame captures beside the executable when writable. Run the default build target to stage asset edits. Keep all licenses with the package.

Version 0.2 introduces independent CPU decision intervals. The single-player opponent waits before challenging a new carrier, steers at a reduced target speed, and considers space and interception risk. Tune cpu_grace and cpu_reaction in seconds, and cpu_speed as a multiplier. Tests use fixed seeds. Live games get new seeds. The ice pass renders mirrored skaters first and blends the scratched surface over them with view-dependent highlights.

The new title illustration was generated with ImageGen. Cinzel and MedievalSharp use the included OFL licenses. Sound created the audio. Ogg Vorbis files 0 through 6 cover menu music, goal crowd, stick, armor impact, whistle, skate and UI. Files 7 and 8 are victory and defeat. Files 9 through 18 correspond to roster order. Files 19 and 20 loop match music and crowd ambience. Replace with your own licensed recordings under the same names. The recordings are included, with no runtime generator.

## Remaining work

- [ ] Platform sign-off. [GitHub Actions](https://github.com/ConnorHengen/FeudalIce/actions/runs/51537636839) built Apple silicon, Intel Mac and Windows x64 packages at c9393c7 and passed both CTest suites on each. Interactive playtesting on those platforms remains open. No controller hardware, real audio output or steady 60 FPS benchmark was verified on Linux.
- [ ] The stylized low-poly characters share a base rig and team geometry. Player variation includes scale, number, handedness and stats. Individual faces, full costume detail, dedicated goalie kits, interchangeable rigs, full contact animation sets, detachable equipment and undead disassembly are incomplete.
- [ ] Rink architecture shares a common layout. The themed halls vary silhouettes, colors and trim. More distinct environments, functional penalty boxes, richer crowd animation, reflections and lighting remain.
- [ ] Rules and AI are arcade approximations. No bench substitutions, delayed calls, tactical goalie pulling, full rule toggles, separate advanced control profile, full defensive strategy or specialized training drills. Hand and blade contact can drift. AI Cup pairings use randomized winners. Practice and shootout cover basic goalie movement.
- [ ] Music and effects are a small bank. Crowd and horn share a clip. No dedicated boo track, commentary or full broadcast sequences. The save tracks the current round, without a match history.
