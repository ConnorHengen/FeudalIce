# Feudal Ice

**Many Kingdoms. One Cup. No Mercy.**

A playable native C++20 arcade hockey game. This is an early release. See [development notes](DEVELOPMENT.md) for scope, known gaps and asset authoring.

![Feudal Ice title screen](docs/title.png)
![Exhibition on the ice](docs/rink.png)

## Build on Mac

Install Apple's developer tools with `xcode-select --install` and CMake 3.22 or newer with `brew install cmake` or the installer from cmake.org. Ensure `cmake` is on PATH. Run these commands in Terminal after installation completes.

```sh
git clone https://github.com/ConnorHengen/FeudalIce.git
cd FeudalIce
bash tools/build-mac.sh
```

The script selects the native architecture of your Terminal, builds, runs tests, signs the bundle locally and produces a ZIP. Run the matching command below.

- Apple silicon — `open build/mac-arm64/FeudalIce.app`
- Intel — `open build/mac-x64/FeudalIce.app`

Use native Terminal on Apple silicon to avoid a Rosetta build. No Xcode project generation is required. Local ad hoc signing does not include Apple notarization. To distribute publicly, sign with a Developer ID and notarize separately.

## Windows and Linux

Windows requires Visual Studio 2022 with Desktop development with C++ and CMake 3.22+. Run `tools\build-windows.bat` in a developer command prompt. Launch `build\windows\Release\FeudalIce.exe` with its adjacent assets folder. The target machine needs the x64 Visual C++ 2015–2022 redistributable.

For Debian Linux install Git, CMake, build-essential, libgl-dev, libx11-dev, libxcursor-dev, libxinerama-dev, libxi-dev and libxrandr-dev.

```sh
cmake --preset release
cmake --build --preset release --parallel
ctest --test-dir build/release --output-on-failure
./build/release/FeudalIce
(cd build/release && cpack -C Release)
```

The initial configure downloads raylib 5.5. The game runs offline. Python and Blender are optional development tools. Use the debug preset in place of release for a local debug build.

## Play

Use arrows and Enter or the D-pad and A to choose. In setup, use left and right on a row to change it. The home team attacks right. A triangle marks your skater. Control follows possession. The bar shows energy, then shot charge while held. Aim up or down while releasing a shot to pick a corner. Enter skips a goal replay.

| Action | Home | Away | Xbox-style pad |
|---|---|---|---|
| Skate | WASD | Arrows | Left stick |
| Pass | J | Keypad 1 | A |
| Hold and release shot | K | Keypad 2 | B or flick right stick |
| Body check | L | Keypad 3 | X |
| Sprint | Left Shift | Right Shift | RT |
| Deke or poke | U | Keypad 4 | LT |
| Brake or block | Space | Right Ctrl | LB |
| Switch | I | Keypad 5 | Y |
| Lift modifier | O | Keypad 6 | RB |

Hold lift while passing for a saucer or while poking for a stick lift. Brake and check for a lateral hit. Release shoot just before receiving a pass for a one-timer. In a shootout, move vertically to defend your net. Practice uses G or Back to toggle home goalie training. Pause with Esc, P or Start. F11 switches fullscreen. Options includes remapping, camera, audio, display and rules.

In local two-player, one connected controller goes to Away. Two controllers map in connection order. Both keyboards remain active on their respective bindings. Rebind Away if your Mac has no number pad.

Feudal Mayhem minimizes interruptions. Classic adds simplified icing, offside, freezing and interference calls. Exhibition supports zero, one or two humans. Practice has no time limit. The Cup draws two preliminary pairings and six byes, then quarterfinals, semifinals and a final. The player's club always enters qualifying. Continue Cup resumes the last saved round. Starting a new Cup replaces the previous bracket. Preferences and Cup state live in `~/.feudal-ice.json` or `%APPDATA%\.feudal-ice.json`.
