# What is in the StarCraft II client executable

A map of the file of the 64-bit Windows client, build 96921: its sections, which part of the game the bytes belong to, which
libraries are built in, and what is still unknown. Sizes are decimal (MB, KB) and rounded.

![Three rows along the file: section, entropy class and owning subsystem. The tables below give the same figures.](img/binary-map.svg)

In the picture, the entropy and owner rows show for each narrow column whatever holds the most bytes there, so small pieces
do not appear. The tables are exact.

## Sections

<!-- binmap:begin sections -->
The file has 69,013,712 bytes.

| Section | Holds | Size | Share of file |
| --- | --- | ---: | ---: |
| - | File headers | 2.0 KB | <0.1% |
| .text | Program code | 44.7 MB | 64.8% |
| .rdata | Constants, class tables, text | 17.8 MB | 25.8% |
| .data | Writable variables (stored part) | 2.6 MB | 3.7% |
| .pdata | Exception handling tables | 2.6 MB | 3.8% |
| _RDATA | Constants of the compiler | 0.2 MB | 0.3% |
| .rsrc | Resources (icons, version record and similar) | 0.5 MB | 0.8% |
| .reloc | Relocation table | 0.6 MB | 0.8% |
| - | Digital signature | 10.4 KB | <0.1% |
| - | Whole file | 69.0 MB | 100.0% |
<!-- binmap:end sections -->

## Entropy

Entropy says how random the bytes are: zeros, ordinary text and tables, machine code, or near random as compressed data is.
Shares are of the section's size in the file.

<!-- binmap:begin entropy -->
| Section | all zero | mostly zero | text or tables | code | near random | not described |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| .text | - | - | - | 99.8% | - | 0.2% |
| .rdata | <0.1% | 0.9% | 56.2% | - | 0.1% | 42.8% |
| .data | 67.9% | 3.8% | 28.3% | - | - | <0.1% |
<!-- binmap:end entropy -->

## Subsystems

"Unknown" means that no evidence ties the bytes to a subsystem. A library counts for the subsystem that it serves, or as
unknown, so this table and the library table overlap. Writable variables count only with the part that the file stores.

<!-- binmap:begin subsystems -->
| Subsystem | Size | Share of file | Share of the program code |
| --- | ---: | ---: | ---: |
| Tables, headers and resources of the executable format | 7.8 MB | 11.4% | - |
| Online services (Battle.net) | 7.6 MB | 11.0% | 14.3% |
| User interface | 7.3 MB | 10.5% | 13.5% |
| Script engine (Galaxy) | 2.4 MB | 3.5% | 5.0% |
| Game simulation | 1.2 MB | 1.8% | 2.7% |
| Files, archives and content delivery | 1.2 MB | 1.7% | 2.4% |
| Fill between functions | 1.0 MB | 1.5% | 2.3% |
| Game data catalogs and settings | 0.6 MB | 0.9% | 1.3% |
| Compiler runtime | 0.5 MB | 0.8% | 0.9% |
| Engine core | 0.5 MB | 0.7% | 1.0% |
| Graphics | 0.5 MB | 0.7% | 1.0% |
| Terrain | 0.5 MB | 0.7% | 1.0% |
| Third-party code (where no subsystem claims it) | 0.4 MB | 0.6% | 0.8% |
| Data shared between subsystems | 0.2 MB | 0.3% | - |
| Input | 0.2 MB | 0.3% | 0.5% |
| Editor, launcher and external interfaces | 0.2 MB | 0.3% | 0.4% |
| Audio | 77.8 KB | 0.1% | 0.2% |
| Unknown | 29.0 MB | 42.0% | 52.5% |
| Not described | 7.7 MB | 11.2% | 0.2% |
| Whole file | 69.0 MB | 100.0% | 100.0% |
<!-- binmap:end subsystems -->

## Libraries built into the program

"Evidence" is what identifies a library:

- **embedded string:** text that the library carries, such as its own messages
- **build path:** a source path left in the program by the build
- **class names:** type names that the compiler stored
- **signature:** a constant table or number typical for the algorithm
- **neighbours:** its place between other identified parts

"Name" says whether the identification is certain. Every code size is an estimate, also where the name is certain: the edges
of a library are inferred from what lies next to it. A library that is not listed may still be present.

<!-- binmap:begin libraries -->
| Library | Origin | Evidence | Name | Likely code size |
| --- | --- | --- | --- | ---: |
| Scaleform GFx | third party | embedded string, class names | confirmed | 1.5 MB |
| Battle.net game service SDK | Blizzard | embedded string, build path, class names | confirmed | 1.1 MB |
| Scintilla text editor component | third party | embedded string, class names | confirmed | 0.8 MB |
| Blizzard telemetry SDK | Blizzard | embedded string, build path | confirmed | 0.6 MB |
| FMOD Ex | third party | embedded string, build path | confirmed | 0.6 MB |
| Protocol Buffers (Blizzard fork) | third party | embedded string, build path, class names, signature | confirmed | 0.4 MB |
| TACT content delivery client | Blizzard | embedded string, class names | confirmed | 0.4 MB |
| FreeType | third party | embedded string, signature | confirmed | 0.3 MB |
| Domino physics | Blizzard | embedded string, class names | confirmed | 0.3 MB |
| Microsoft C and C++ runtime | compiler | embedded string | confirmed | 0.3 MB |
| IJG libjpeg | third party | embedded string, signature | confirmed | 0.2 MB |
| libcurl | third party | embedded string | confirmed | 0.2 MB |
| Blizzard network and downloader | Blizzard | embedded string, class names | confirmed | 0.2 MB |
| Expat | third party | embedded string | confirmed | 95.1 KB |
| FaceFX | third party | embedded string, class names, signature | confirmed | 90.7 KB |
| libogg and libvorbis (game copy) | third party | signature | confirmed | 89.8 KB |
| Battle.net in-game browser client | Blizzard | embedded string, class names | confirmed | 78.1 KB |
| CivetWeb | third party | embedded string | confirmed | 73.5 KB |
| MPQ archive library | Blizzard | embedded string, signature | confirmed | 70.7 KB |
| libpng | third party | embedded string | confirmed | 66.3 KB |
| bzip2 | third party | embedded string, signature | confirmed | 52.0 KB |
| Blizzard serialisation runtime | Blizzard | embedded string, build path | confirmed | 49.9 KB |
| PCRE | third party | embedded string | confirmed | 45.2 KB |
| iLBC speech codec | third party | class names, signature | confirmed | 43.9 KB |
| Battle.net browser frame transport | Blizzard | embedded string, class names | confirmed | 43.4 KB |
| libtheora | third party | signature | confirmed | 41.2 KB |
| zlib (game copy) | third party | embedded string, signature | confirmed | 30.6 KB |
| In-game shop checkout | Blizzard | embedded string, class names | confirmed | 23.8 KB |
| TLS wrapper over Windows | Blizzard | embedded string, class names | confirmed | 18.5 KB |
| Blizzard core library | Blizzard | embedded string, build path | confirmed | 13.1 KB |
| zlib (inside FreeType) | third party | embedded string, signature | confirmed | 11.4 KB |
| libogg and libvorbis (FMOD copy) | third party | signature | confirmed | 11.1 KB |
| zlib (content delivery copy) | third party | embedded string, signature | confirmed | 10.4 KB |
| LZ4 | third party | embedded string, signature, neighbours | inferred | 7.4 KB |
| Snappy | third party | class names, signature | confirmed | 7.1 KB |
| bsdiff-style reader | third party | embedded string, signature, neighbours | inferred | 5.1 KB |
| NVIDIA NVAPI stub | third party | embedded string, signature | confirmed | 4.1 KB |
| WebSocket client | Blizzard | class names | confirmed | 3.7 KB |
| Blizzard standard library extensions | Blizzard | embedded string | confirmed | not located |
| Blizzard standard library replacement | Blizzard | embedded string | confirmed | not located |

The located ranges together: 8.6 MB, 12.5% of the file.

Loaded from separate files rather than built in: Direct3D helper libraries, ICU, the Direct3D shader compiler.
<!-- binmap:end libraries -->

## What is unknown

<!-- binmap:begin unknown -->
- Program code: 23.5 MB unknown, 52.5% of that section.
- Constants: 3.0 MB unknown, 17.0% of that section.
- Stored variables: 2.3 MB unknown, 90.8% of that section.
- Unexplained stretches over 64 KB in code (fill included): 11.1 MB together, the largest 0.5 MB.
- Unexplained stretches over 64 KB in constants: 1.0 MB together, the largest 0.3 MB.
- Unexplained stretches over 64 KB in variables: 48.3 MB together, the largest 8.4 MB.
- At start the program reserves a further 67.3 MB of zero-filled memory that the file does not store; most of the unexplained variable space is there.

**Likely library, which is not an ownership assignment:** of the unknown program code, counted here together with the fill that follows it, 15.3% lies inside the likely range of a listed library.
<!-- binmap:end unknown -->

## How the numbers were made

The program file was read, not run. Sections come from its own headers. Entropy was measured in blocks of 4 KB. A function
was given to a subsystem when something ties it there: its name from the analysis, a source path, a class it belongs to, or
the functions around it and calling it. Data follows the functions that use it. Most of these assignments are inferences,
not proofs, and some will be wrong; hidden-label tests of the method give high but not full precision, and only for places
near code that is already known. Libraries were identified from the evidence listed above.
