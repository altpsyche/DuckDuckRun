# DuckDuckRun

A tiny 3D game: a rubber duck crosses the floor of a living room between toy cars. It has three levels. In the last one, the cars come at random.

It is built on the [VizPsyche engine](https://github.com/altpsyche/vis-psyche). Chapters 66f and 66g of [the book](https://github.com/altpsyche/vis-psyche-docs) show how to make it, step by step. Since Chapter 68, it uses an installed engine.

| Key | Gamepad | Action |
|---|---|---|
| W A S D, arrow keys | Left stick | Hop |
| Space | A | Start |
| Escape | Start | Pause |

## 1. Get the engine

Clone both repositories into the same folder. The README of the engine lists the compilers and packages you need.

```bash
git clone --recursive https://github.com/altpsyche/vis-psyche.git
git clone https://github.com/altpsyche/DuckDuckRun.git
```

Build the engine once, and install it into a folder beside them:

```bash
cd vis-psyche

# Linux
cmake -B build-release -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build-release --parallel
cmake --install build-release --prefix ../VizPsycheEngine

# Windows
cmake -B build
cmake --build build --config RelWithDebInfo --parallel
cmake --install build --config RelWithDebInfo --prefix ../VizPsycheEngine

cd ../DuckDuckRun
```

The game needs the same kind of compiler as the engine. It was last checked with engine commit `e4792df`.

## 2. Get the models and photos

They are not in this repository. Download these four files. On Windows, write `curl.exe` instead of `curl`:

```bash
mkdir assets/polyhaven
curl -L -o assets/Duck.glb https://github.com/KhronosGroup/glTF-Sample-Assets/raw/5109ab2a499c5a2c784b86e460fa491d52256e25/Models/Duck/glTF-Binary/Duck.glb
curl -L -o assets/ToyCar.glb https://github.com/KhronosGroup/glTF-Sample-Assets/raw/5109ab2a499c5a2c784b86e460fa491d52256e25/Models/ToyCar/glTF-Binary/ToyCar.glb
curl -L -o assets/polyhaven/lythwood_lounge_1k.hdr https://dl.polyhaven.org/file/ph-assets/HDRIs/hdr/1k/lythwood_lounge_1k.hdr
curl -L -o assets/polyhaven/lythwood_room_1k.hdr https://dl.polyhaven.org/file/ph-assets/HDRIs/hdr/1k/lythwood_room_1k.hdr
```

Then download these sets from their pages, with **1K** and **glTF**. Unpack each one into a folder with its name, for example `assets/polyhaven/chess_set/chess_set_1k.gltf`:

- [herringbone_parquet](https://polyhaven.com/a/herringbone_parquet)
- [quatrefoil_jacquard_fabric](https://polyhaven.com/a/quatrefoil_jacquard_fabric)
- [book_encyclopedia_set_01](https://polyhaven.com/a/book_encyclopedia_set_01)
- [chess_set](https://polyhaven.com/a/chess_set)
- [baseball_01](https://polyhaven.com/a/baseball_01)
- [vintage_oil_lamp](https://polyhaven.com/a/vintage_oil_lamp)

The files from Poly Haven are CC0. The licenses of the two Khronos models are in the [glTF Sample Assets](https://github.com/KhronosGroup/glTF-Sample-Assets) repository.

## 3. Build and run

If you have a `build` folder from an older version of this repository, delete it first.

```bash
# Linux
cmake -B build -DCMAKE_PREFIX_PATH=../VizPsycheEngine
cmake --build build
../VizPsycheEngine/bin/Player build/DuckDuckRun.paths.json

# Windows
cmake -B build -DCMAKE_PREFIX_PATH=../VizPsycheEngine
cmake --build build --config Debug
..\VizPsycheEngine\bin\Player.exe build\Debug\DuckDuckRun.paths.json
```

To open the game in the editor, start `Editor` instead of `Player`.

## License

The code, scenes and prefabs of this repository are under the MIT License, see [LICENSE](LICENSE). The downloaded models and photos have their own licenses.
