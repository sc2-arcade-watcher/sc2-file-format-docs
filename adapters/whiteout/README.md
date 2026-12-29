# sc2::sdk_whiteout

Reads component files directly from an MPQ archive (`.SC2Map`, `.SC2Mod`) through [WhiteoutLib](https://github.com/FernandoS27/WhiteoutLib). Optional: the rest of the SDK does not need it.

```cpp
#include <sc2/format/map_info.hpp>
#include <sc2/whiteout/mpq_source.hpp>

auto archive = sc2::mpq_source::open("MyMap.SC2Map");
if (!archive) return report(archive.err());
auto map = sc2::read_from<sc2::format::MapInfo>(*archive, "MapInfo");
```

For a map saved as a component folder use `sc2::directory_source` from `sc2/source.hpp`; it has no dependency.

## Build

Install WhiteoutLib with MPQ support, then turn the adapter on and link `sc2::sdk_whiteout`:

```sh
cmake -S WhiteoutLib -B wbuild -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=<prefix> -DWHITEOUT_ENABLE_MPQ=ON \
  -DWHITEOUT_ENABLE_CASC=OFF -DWHITEOUT_ENABLE_MODELS=OFF -DWHITEOUT_WEM_CONVERT=OFF -DWHITEOUT_ENABLE_TEXTURES=OFF -DWHITEOUT_TEXTURES_D4=OFF
cmake --build wbuild && cmake --install wbuild
cmake -S . -B build -DSC2_SDK_WITH_WHITEOUT=ON -DCMAKE_PREFIX_PATH=<prefix>
```

A project that already builds WhiteoutLib itself needs no installation: the adapter uses its target `whiteout_mpq`. Tested with WhiteoutLib 1.0.0, FernandoS27/WhiteoutLib@19201a76c17533f5b52da3e374eacfad38f8898d.

The test in `test/` writes small archives with WhiteoutLib and reads them back:

```sh
cmake -S adapters/whiteout/test -B build-whiteout -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=<prefix>
cmake --build build-whiteout && ctest --test-dir build-whiteout --output-on-failure
```

## Licence

This folder is under the [BSD 3-Clause licence](LICENSE) of WhiteoutLib, not under the MIT licence of the SDK: it was written with an AI tool against WhiteoutLib's headers, and WhiteoutLib's `LICENSE-AI.md` counts such code as a derivative work. A program that links it also contains WhiteoutLib and has to reproduce the same notice.
