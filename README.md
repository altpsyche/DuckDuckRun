# DuckDuckRun

A tiny 3D game: a rubber duck crosses the floor of a living room between toy cars. It has two levels.

It is built on the [VizPsyche engine](https://github.com/altpsyche/vis-psyche). Chapters 66f and 66g of [the book](https://github.com/altpsyche/vis-psyche-docs) show how to make it, step by step.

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
cd DuckDuckRun
```

The game was last checked with engine commit `b73c12d`.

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

```bash
# Linux
cmake -B build -DVIZPSYCHE_DIR=../vis-psyche
cmake --build build
./build/bin/Player build/bin/DuckDuckRun.paths.json

# Windows
cmake -B build -DVIZPSYCHE_DIR=../vis-psyche
cmake --build build --config Debug
build\bin\Debug\Player.exe build\bin\Debug\DuckDuckRun.paths.json
```

## License

The code, scenes and prefabs of this repository are under the MIT License, see [LICENSE](LICENSE). The downloaded models and photos have their own licenses.
