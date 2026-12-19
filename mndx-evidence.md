# MNDX roots: historic test matrix

Evidence for [mndx-root.md](mndx-root.md) and [mar-database.md](mar-database.md): every MNDX root found, checked by an independent reader, and a sample by readers written from the specification and by the stock marisa-trie library.

## Availability

Sources: 115 build configurations from a local mirror of the public CDN and from the public CDN itself, and a scan of the mirror's data files for every BLTE blob that decodes to an MNDX root (integrity: these roots carry a chunk table, so the EKey equals the MD5 of the BLTE header, and the MD5 of the content is the CKey). Distinct roots: StarCraft II 181 (root header builds 38215–98745), Heroes of the Storm 207 (root header builds 39153–89754).

Not obtained: 2 build configurations whose root is neither in the mirror nor served loose by the public CDN, and is listed in no archive index of the build's CDN configuration nor of any later one whose index the CDN still serves (checked 2026-12-19); no older root was found. On 2026-12-02 the public CDN served 356 of these roots by EKey and refused 23 (StarCraft II 22, Heroes of the Storm 1); a copy of each is linked in the table (original BLTE, named by EKey; a single private server that may not keep them indefinitely or at that address). The other 9 were fetched from the CDN (4 on 2026-12-01, 5 on 2026-12-19) and were not in the mirror when fetched. Header versions 0 / 1 and other MAR configuration words do not occur, so they are covered by synthetic fixtures only (`scripts/mar_fixture_gen.py`).

Builds with no known root: 4 StarCraft II builds appear in the build lists, but no root for them was found (lost files are refused by the CDN and absent from the mirror; checked 2026-12-19):

| Product | Build | Version | Build configuration | Root CKey | Why no root |
|---|---|---|---|---|---|
| – | 36698 | 2.5.4.36698 | – | `f4a71b263174dfa28d9a81a2b6f7742c` | root CKey known; no root with that CKey found, and the build's encoding table (CKey to EKey) is lost |
| s2b | 37164 | 2.5.5.37164 | `74579aa0b833cd8b4c8d8c3c49b1cea8` | `37a213d642b68e3c6db3c60fe076b94f` | root CKey known; no root with that CKey found, and the build config and encoding table are lost |
| s2 | 37535 | – | `85058f0373673f9a115273ac96a3827a` | – | build config lost, so the root key is unknown |
| s2 | 60196 | 4.1.0.60196 | `51c8509c6a05eba34ecda05e766c63a5` | `1b8acab0c663d5510941a9871b3e9fbe` | root CKey known; no root with that CKey found, and the build config and encoding table are lost |

Copies: every copy link shares one base, `https://dist.sc2arcade.com/projects/whiteoutlib@mndx/`, laid out as on the CDN (`{sc2,hots}/{data,config}/xx/yy/<key>`) with a `SHA256SUMS` file. They are provided only so the checks on this page can be reproduced; they are Blizzard's files, not part of this repository and not covered by its licence, and may be withdrawn or moved without notice. Each file can be verified without trusting the host: these roots carry a chunk table, so the EKey is the MD5 of the BLTE header (a tableless blob would instead be keyed by the MD5 of the whole encoded blob), and the MD5 of the decoded content is the CKey (both are in the table below). Fetch note: the host serves the text `config/`
files gzip-encoded to clients that send `Accept-Encoding: gzip` — use `curl --compressed` (or omit `Accept-Encoding`) so the
saved bytes match `SHA256SUMS`; the `data/` BLTE blobs are served uncompressed and are unaffected.

Attribution: a build configuration names its product; a root found only by the scan is attributed to a game by the mirror directory, and its version comes from a build list entry with the same root key or, marked †, the same build number. Version source counts: build_id 177, root_key 128, config 72, none 11.

## Summary

| Check | Roots passing |
|---|---|
| Independent reader (WhiteoutLib): parse, MAR invariants, byte-exact MAR round trip, every package / file / full name looks up to its own id | 388 / 388 |
| Spec-only readers (`mar_stream.py`, `mar_index_check.py`, `mar_ref.py`: byte-exact stream, rank / select rebuild, the client's lookup on every key) | 99 / 99 run |
| Stock marisa-trie 1.4.2 loads every MAR, ids and restored keys agree for every key, byte round trip (`mar_marisa_check.py`) | 99 / 99 run |
| Stock marisa-trie default build from the key lists equals the stored MARs (differences only in unused padding bits) | 96 / 99 run |

The spec readers and marisa ran on every root named by a build configuration through 2026-12-01 and on a sample of the other roots spread over the build range, the oldest root of each game included; `–` in the table means not run.

Not equal to the stock build: Heroes of the Storm 88936, Heroes of the Storm 89566, Heroes of the Storm 89754. In each (rerun by hand: HotS 88936, 89566, 89754) only MAR2 differs: the built trie has the same length, and 10 bytes differ in the first two levels' label and link arrays, where the stored and built bytes are the same labels in a different order (a different order among siblings). Which builder rule causes it is not known. The stored tries still load in marisa-trie, and every key id and restored key agrees.

Header (version, format): (2, 2) × 388. MAR configuration words (MAR0, MAR1, MAR2): ('0x21001', '0x21001', '0x21005') × 388. Nested tries per MAR: (0, 0, 4) × 388 (MAR2 has 5 levels).

## Per root

| Game | Root build | Version | CKey | EKey | Records | Packages | Files (MAR1) | Full names (MAR2) | Independent reader | Spec readers | marisa | On CDN 2026-12-02 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| StarCraft II | 38215 | 3.0.0.38215 | `4a573d3b894e57d56e3f96a77e29eb80` | `f0eb2ae119ef11a04c6d60343565eb1e` | 280444 | 1389 | 95306 | 274589 | pass | pass | load + stock build | yes |
| StarCraft II | 38535 | 3.0.1.38535 | `632e47b627a2fc1093d3f24770b61747` | `332112a29439ff5ab996da799e602f2d` | 280613 | 1391 | 95367 | 274758 | pass | – | – | yes |
| StarCraft II | 38624 | 3.0.2.38624 | `d3bcf24e9b9fd8945e9fb1d8b7fef8dc` | `77d15ad094441afb0887a76c3acf9b22` | 280613 | 1391 | 95367 | 274758 | pass | – | – | yes |
| StarCraft II | 38749 | 3.0.3.38749 | `22a28bab4fd0e5db41fcdc4604abe9df` | `de22b252a658e8582343cf371d79f4f5` | 281259 | 1391 | 95573 | 275404 | pass | – | – | yes |
| StarCraft II | 38996 | 3.0.4.38996 | `9422d112b4946e3b4a35ffddc7d56d72` | `0b29741fe446ad98ba96e7c82982271c` | 434039 | 1858 | 131711 | 425933 | pass | – | – | yes |
| StarCraft II | 39117 | 3.0.5.39117 | `cc6f74ddf159456284cfc1053343b6b4` | `1f6c661d7b6043164da10994617639fd` | 434215 | 1858 | 131780 | 426109 | pass | – | – | yes |
| StarCraft II | 39576 | 3.1.0.39576 | `02e9a9c724f2ec0c0b11552d1e3b1171` | `cfde9df21e1cf5f62556ba7486a58d00` | 454161 | 1858 | 133656 | 446055 | pass | – | – | yes |
| StarCraft II | 39948 | 3.1.1.39948 | `5bed01d7c9610bd0684b775d5bde4f75` | `1b193a38dd9c244f62c75687217cfb71` | 454223 | 1858 | 133717 | 446117 | pass | – | – | yes |
| StarCraft II | 40384 | 3.1.2.40384 | `d992d194378ad153e80bf8b385eb3f21` | `e564e96334ddb6afbdbb749cc8247d75` | 454218 | 1858 | 133715 | 446112 | pass | – | – | yes |
| StarCraft II | 40977 | 3.1.3.40977 | `ce0605e7768b3188c096453412b0e2b0` | `cd71001188bccde66cbdeec83e20f660` | 454286 | 1858 | 133784 | 446180 | pass | – | – | yes |
| StarCraft II | 41128 | 3.1.3.41128 | `d21a2711cfc6db458142b50c77d66c74` | `b912fa1bd536c20e87ed011593142982` | 454286 | 1858 | 133784 | 446180 | pass | – | – | yes |
| StarCraft II | 41219 | 3.1.4.41219 | `9c4d93dfd8879405cf9e2b6ad1f4338f` | `bce5531882f110a21378908eb733cca9` | 454286 | 1858 | 133784 | 446180 | pass | – | – | yes |
| StarCraft II | 41743 | 3.2.0.41743 | `23b3ec1ee80d927a73af96c81cbe1688` | `7ffb4b9e481ee1989ab7c3abc72d4e98` | 475414 | 1963 | 141392 | 466991 | pass | – | – | yes |
| StarCraft II | 41973 | 3.2.1.41973 | `a0770425390b1347d8bf5ca5b1b36d38` | `46d805bc4f36b7e132ada8bf944fc579` | 475508 | 1974 | 141453 | 467085 | pass | – | – | yes |
| StarCraft II | 42253 | 3.2.2.42253 | `e120b5a488875df1e08ebdf3adf2a2ef` | `2c1c16b8b47f676260299baebc6bde2e` | 475508 | 1974 | 141453 | 467085 | pass | pass | load + stock build | yes |
| StarCraft II | 42932 | 3.3.0.42932 | `0245a232fe35fc30b20ab7594b18b03c` | `4e75afb64b370ca4103d8873db5eee3a` | 481283 | 2451 | 143177 | 472860 | pass | – | – | yes |
| StarCraft II | 43199 | 3.3.1.43199 | `82cf3ec08d70805aea84290887d93ef0` | `a5335a1f6c8a3a196b583560314c9ace` | 481344 | 2451 | 143238 | 472921 | pass | – | – | yes |
| StarCraft II | 43478 | 3.3.2.43478 | `5e8cfdfbebf1108698b04211cb9c62b5` | `c5a3e5e7442142cd8e7bfcbe95bc8d37` | 483972 | 2563 | 143535 | 475549 | pass | – | – | yes |
| StarCraft II | 44401 | 3.4.0.44401 | `39ccb481951b6d8fbc31893e00e9c6c7` | `f2f3930414cc09b086b264788c930534` | 484760 | 2633 | 144207 | 476337 | pass | – | – | yes |
| StarCraft II | 44983 | 3.5.0.44983 | `1dc215df845aa859b5b2475500a46c63` | `dc544e9de4456860b934d0e5176dd1fb` | 501493 | 2791 | 149935 | 492844 | pass | – | – | yes |
| StarCraft II | 45186 | 3.5.1.45186 | `e9dbc50a95da5dc7e4a4be3aae8ab7a4` | `87df2df2e7bf79d84d1a7fa0c7d4c05c` | 501554 | 2791 | 149996 | 492905 | pass | – | – | yes |
| StarCraft II | 45364 | 3.5.2.45364 | `47ff3be363e41686852b229b4226b0bb` | `c174ef2e05346c991b5495c543f1bcd1` | 501558 | 2791 | 149999 | 492909 | pass | – | – | yes |
| StarCraft II | 45542 |  | `f6713d66e7a4c2835fc6c07e5f2eb455` | `6255a5226d5dec3f1cbac760261b4f6f` | 481527 | 2451 | 143421 | 473104 | pass | – | – | yes |
| StarCraft II | 45556 |  | `3212a49b131760eec1b5fad202725d87` | `1d69632590f891180ffd4a9ca128d37b` | 484155 | 2563 | 143718 | 475732 | pass | – | – | yes |
| StarCraft II | 45593 |  | `7a407b1083d57dc8c579f59f032603cf` | `2074719f4ddff096bfef893f3a024dd2` | 484882 | 2633 | 144329 | 476459 | pass | – | – | yes |
| StarCraft II | 45737 | 3.5.3.45737 | `46a6438e3ce571202772e9283418339a` | `46a5350ef7e32d14dbbcb62f02763f93` | 501558 | 2791 | 149999 | 492909 | pass | – | – | yes |
| StarCraft II | 45944 |  | `4916d386c8c79aead647916e25f282ca` | `27a5fda1094adacdbe962d57a70a0425` | 501558 | 2791 | 149999 | 492909 | pass | – | – | yes |
| StarCraft II | 46154 | 3.6.0.46154 | `e1dcdd300c02010cc6dae02e2034bcb4` | `4fc2e2ebbdf317dbb3dd5031d4d25dbb` | 512092 | 2931 | 151470 | 503443 | pass | – | – | yes |
| StarCraft II | 47185 | 3.7.0.47185 | `f2ee425bbd30a721c7ac6e2fa3f87f20` | `15a6cd4d40f58418c910f4456034ff05` | 519373 | 3113 | 152672 | 510724 | pass | pass | load + stock build | yes |
| StarCraft II | 47484 | 3.7.1.47484 | `ff9a886ac3eea54630a7f67cc528f925` | `21c0de998a70f3db4f0afe108c9f646b` | 519434 | 3113 | 152733 | 510785 | pass | – | – | yes |
| StarCraft II | 47932 |  | `95cfa31172c061407e05766494f11c8b` | `2387d9a72de013896fd1ad447119cc8e` | 519435 | 3113 | 152734 | 510786 | pass | – | – | yes |
| StarCraft II | 48258 | 3.8.0.48258 | `8e1a2bb8fb336b27ec0470d0f45f4a5c` | `c5a1abe0bbe38a08d30daba129f63fc8` | 538451 | 3287 | 158089 | 529559 | pass | – | – | yes |
| StarCraft II | 48645 | 3.9.0.48645 | `6ca9d63075d3de577b23ccde1a8464dc` | `0baafab2c6454f35995aa6dee030f60b` | 548213 | 3329 | 159842 | 539321 | pass | – | – | yes |
| StarCraft II | 48960 | 3.9.1.48960 | `9e6f1ba2b1090cab2e1521194080721d` | `0fd815426d86a624f0663e654a29a2e6` | 548379 | 3329 | 160008 | 539487 | pass | – | – | yes |
| StarCraft II | 49716 | 3.10.0.49716 | `21ea2d0a97a19ee5a1759571cfc91284` | `c224e5b21b81e8094406e73ce8e3ba8d` | 554641 | 3469 | 160673 | 545749 | pass | – | – | yes |
| StarCraft II | 49957 | 3.10.1.49957 | `77a80d17030f8cbe08d581ed8fab23e4` | `930f5d4c13433f32b36f81dfc52139b5` | 554419 | 3469 | 160801 | 545527 | pass | – | – | yes |
| StarCraft II | 51149 | 3.11.0.51149 | `2ae19af383bb8d3ddb857ad372b8e128` | `bd4b6c558e6e1de47a50221dd3f5ff1c` | 555779 | 3595 | 161350 | 546887 | pass | – | – | yes |
| StarCraft II | 51702 | 3.12.0.51702 | `c610d0d7a40ced89b46ce5030a017095` | `14806ba43dc46584e1d8a455ddf92851` | 557744 | 3595 | 161847 | 548852 | pass | – | – | yes |
| StarCraft II | 52910 | 3.13.0.52910 | `8d9fef2e1cf7c6c9cbe4fbca830dde1c` | `496fa24732de7e02f123f2a3640c43f6` | 567164 | 3749 | 164045 | 558272 | pass | – | – | yes |
| StarCraft II | 53644 | 3.14.0.53644 | `ca275c4d6e213ed30f80baccdfedb1f5` | `5f95259f63ff62b9dc19b50addfd2fdb` | 569384 | 3749 | 164524 | 560492 | pass | – | – | yes |
| StarCraft II | 54518 | 3.15.0.54518 | `bbf619ccdcc80905350f34c2af0ab4f6` | `3deb9be71beceed39de7432f5bd0c0a3` | 573411 | 3749 | 164873 | 564519 | pass | – | – | yes |
| StarCraft II | 54724 | 3.15.1.54724 | `6eb25e687f8637457538f4b005950a5e` | `ec784f10b2ebb2cb4b9b759db9f7adfe` | 573542 | 3749 | 165004 | 564650 | pass | – | – | yes |
| StarCraft II | 55505 | 3.16.0.55505 | `60718a7ca50d0df42987a30cf87bcb80` | `aceed73ac6016a974c73b39bb8e97348` | 576799 | 3861 | 166683 | 567907 | pass | pass | load + stock build | yes |
| StarCraft II | 55958 | 3.16.1.55958 | `5bd7c31b44525dab46e64c4602a81dc2` | `ec440aac45a19b8b84261647aef4e16b` | 576936 | 3861 | 166820 | 568044 | pass | – | – | yes |
| StarCraft II | 56787 | 3.17.0.56787 | `dfd1f6607f2cf19cb4e1c996b2563d9b` | `ce04598e7ad0d26706f88f81a597c04c` | 591690 | 3861 | 169889 | 582534 | pass | – | – | yes |
| StarCraft II | 57218 | 3.17.1.57218 | `3f2fced08798d83b873b5543befa6c4b` | `9e3cfa0d25ae01030678ae16f48037a3` | 591821 | 3861 | 170020 | 582665 | pass | – | – | yes |
| StarCraft II | 57490 |  | `c690fc543082d35ea0aaa876b8362bea` | `5a2f741f88c0d6f0c312e0b93a740bda` | 591821 | 3861 | 170020 | 582665 | pass | – | – | yes |
| StarCraft II | 57507 | 3.18.0.57507 | `1659ef34997da3470ff84a14431e3a86` | `758998aaa606357665c8d9832c81e5f9` | 593656 | 3861 | 170194 | 584500 | pass | – | – | yes |
| StarCraft II | 58400 | 3.19.0.58400 | `2b06aee58017a7df2a3d452d733f1019` | `edcb7f648acb5f528ddbd40d594fa414` | 593967 | 3833 | 170596 | 584811 | pass | – | – | yes |
| StarCraft II | 58600 | 3.19.1.58600 | `d9b568472880cc4719d1b698c0d86984` | `acd12782ab53d5aff01e2d08af20c196` | 594098 | 3833 | 170727 | 584942 | pass | – | – | yes |
| StarCraft II | 59587 | 4.0.0.59587 | `9b4fd995c61664831192b7da46f8c1a1` | `b48bd24fa83549672d1f131453c432a0` | 607881 | 3831 | 172267 | 598725 | pass | – | – | yes |
| StarCraft II | 59729 | 4.0.1.59729 | `a972b05619ca22e1fbd73b7eb8a72338` | `d3fde002553abe25d1bf3b1104a73082` | 608012 | 3831 | 172398 | 598856 | pass | – | – | yes |
| StarCraft II | 59877 | 4.0.2.59877 | `b43d9ee00a363dafad46914e3e4af362` | `1e8236634425c6dd9e2089650acca331` | 608014 | 3831 | 172398 | 598858 | pass | – | – | yes |
| StarCraft II | 60259 |  | `3f6968bf62ea0c2f07b8fd49bc20bc9e` | `3aa925b7c66ab9da980c0e970aa8e1aa` | 608014 | 3831 | 172398 | 598858 | pass | – | – | yes |
| StarCraft II | 60321 | 4.1.1.60321 | `5c021d8a549f4a776ee9e9c1748ffbbc` | `d86c86362c118bd4270680a9b621f2a5` | 609074 | 3831 | 172924 | 599918 | pass | – | – | yes |
| StarCraft II | 60604 | 4.1.2.60604 | `33d9fe28909573253b7fc352ce7aea40` | `407323f29c0368571575cbd08d5d7ff3` | 609215 | 3831 | 173065 | 600059 | pass | – | – | yes |
| StarCraft II | 61021 | 4.1.3.61021 | `f486693e00b2cd305b39e0ab254623eb` | `cce35caad4ece021d05c7bb3de42ba07` | 609215 | 3831 | 173065 | 600059 | pass | pass | load + stock build | yes |
| StarCraft II | 61545 | 4.1.4.61545 | `2e2a3f6e0bafe5ac659c4d39f13a938c` | `f8829fadfb2daf62376af2136a42ccd7` | 609216 | 3831 | 173066 | 600060 | pass | – | – | yes |
| StarCraft II | 62347 | 4.2.0.62347 | `c0c0e9d37fcdbc437ce386c6be2d1f93` | `55f930b9743a18f96d873e00869249e7` | 609341 | 3831 | 173187 | 600185 | pass | – | – | yes |
| StarCraft II | 62848 | 4.2.1.62848 | `29bbac5aff364b6101b661db468e3a37` | `54c66be42c64de93e4b9ea5655bda353` | 609590 | 3831 | 173438 | 600434 | pass | – | – | yes |
| StarCraft II | 63454 | 4.2.2.63454 | `3cb54c86777e78557c984ab1cf3494a0` | `9759fc583d0f23358382c91535689920` | 609170 | 3831 | 173525 | 600014 | pass | – | – | yes |
| StarCraft II | 63785 | 4.2.3.63785 | `5e3a8b21e41b987e05ee4917aad68c69` | `ce0b8566edfa00468d46442cb57ddabc` | 609301 | 3831 | 173656 | 600145 | pass | – | – | yes |
| StarCraft II | 64128 | 4.2.4.64128 | `7c51bc7b0841eacd3535e6fa6ff2116b` | `448e7cf2a774f254882644a7a8790255` | 609301 | 3831 | 173656 | 600145 | pass | – | – | yes |
| StarCraft II | 64469 | 4.3.0.64469 | `c92b3e9683d5a59e08fc011f4be167ff` | `4233aec4647ef968786e61658abe9e06` | 609935 | 3831 | 174277 | 600779 | pass | – | – | yes |
| StarCraft II | 65089 |  | `c8ed5024aadb933293c41e129f579807` | `b4751268a6d49aae3fb784b19cc2bdbc` | 610066 | 3831 | 174408 | 600910 | pass | – | – | yes |
| StarCraft II | 65094 | 4.3.1.65094 | `e5a21037aa7a25c03ac441515f4e0644` | `4cbc9a74f12b7b68ec67d1c82e3d2f9d` | 610039 | 3831 | 174411 | 600883 | pass | – | – | yes |
| StarCraft II | 65384 | 4.3.2.65384 | `b6d73c85dfb70f5d01deabb2517bf11c` | `4691942864401508314cea4cbb9db6f1` | 610213 | 3831 | 174552 | 601057 | pass | – | – | yes |
| StarCraft II | 65895 | 4.4.0.65895 | `bf41339c22ae2edebeeadc8c75028f7d` | `d606779111356bfac32c86bf132baf28` | 614261 | 3831 | 175184 | 605105 | pass | – | – | yes |
| StarCraft II | 66668 | 4.4.1.66668 | `c094081d274a39219061182dbfd7840f` | `f7a1bc7e3aa6d89ac0a4d895b45c600c` | 614620 | 3831 | 175494 | 605464 | pass | – | – | yes |
| StarCraft II | 67188 | 4.5.0.67188 | `2acf84a7ecbb536f51fc3f734ec3019f` | `d13297d33ee569693999776eee8824ea` | 616637 | 4013 | 177065 | 607481 | pass | – | – | yes |
| StarCraft II | 67344 | 4.5.1.67344 | `6d239173b8712461e6a7c644a5539369` | `52cad4d1bd31d43526c1277d8d6847d1` | 616769 | 4013 | 177197 | 607613 | pass | pass | load + stock build | yes |
| StarCraft II | 67797 |  | `2e193c36c94406997b3feab91d92b921` | `81de35fed415d04f76628e4691a12580` | 616769 | 4013 | 177197 | 607613 | pass | – | – | yes |
| StarCraft II | 67926 | 4.6.0.67926 | `7de59231cbf06f1ece9a25a27964d4ae` | `9c5af6a0c00e2a0a38698dfcbc926142` | 624738 | 4013 | 178790 | 615582 | pass | – | – | yes |
| StarCraft II | 68195 | 4.6.1.68195 | `bea99b4a8e7b41e62adc06d194801bab` | `3e4d22a53a84b6c6e7ecf46423203182` | 624886 | 4013 | 178937 | 615730 | pass | – | – | yes |
| StarCraft II | 69232 | 4.6.2.69232 | `b3e14058f1083913b80c20993ac965db` | `99881be9e6a591b3c2ce9585f597573f` | 624926 | 4013 | 178977 | 615770 | pass | – | – | yes |
| StarCraft II | 70154 | 4.7.0.70154 | `8e216e34bc61abde16a59a672acb0f3b` | `4c936609ee1a8995725c67c827aff3fb` | 630140 | 4181 | 180481 | 620984 | pass | – | – | yes |
| StarCraft II | 70326 | 4.7.1.70326 | `94596a85191583ad2ebfae28c5d532db` | `b1c6bdaef950698476fd55f0cabea2f6` | 630354 | 4181 | 180694 | 621198 | pass | – | – | yes |
| StarCraft II | 71061 | 4.8.0.71061 | `760581629fc458a1937a05ed8388725b` | `e0447318db13013c043f3714d14636dd` | 631524 | 4209 | 181700 | 622368 | pass | – | – | yes |
| StarCraft II | 71523 | 4.8.1.71523 | `fcaf3f050b7c0cc7adcf551b61b9b91e` | `76a3ab9eca4641bc62f265a305cd47d1` | 631711 | 4209 | 181887 | 622555 | pass | – | – | yes |
| StarCraft II | 71663 | 4.8.2.71663 | `fe90c92716fc6f8f04b74268ec369fa5` | `8f6ed17199fbeaccdc355188dcf451c6` | 631894 | 4209 | 182070 | 622738 | pass | – | – | yes |
| StarCraft II | 72282 | 4.8.3.72282 | `0f14399bbd0ba528355ff4a8211f845b` | `ecfe524c60b884afdd59249cf7b13980` | 632462 | 4293 | 182436 | 623306 | pass | – | – | yes |
| StarCraft II | 73286 | 4.8.4.73286 | `cd040c0675fd986ed37a4ca3c88c8eb5` | `87ab7c2dca4abcbce351ac90241cb000` | 632781 | 4293 | 182755 | 623625 | pass | – | – | yes |
| StarCraft II | 73559 | 4.8.5.73559 | `b2465e73aed597c74d0844112d582595` | `e0dde977b4015a74b9ba7781d6822829` | 633094 | 4363 | 182898 | 623938 | pass | – | – | yes |
| StarCraft II | 73620 | 4.8.6.73620 | `aa18fead6573c79ef707df44abf1be61` | `ce51d9461d2a009f52fe6d9af5e5a14f` | 633225 | 4363 | 183029 | 624069 | pass | – | – | yes |
| StarCraft II | 74071 | 4.9.0.74071 | `70c74a2dca8a0d8e7ae8647cac68acca` | `b8d594a8f22976abd74285ac1aafdbfb` | 646531 | 4462 | 185196 | 637375 | pass | pass | load + stock build | yes |
| StarCraft II | 74456 | 4.9.1.74456 | `218cb2271d4e2fa083470d30b1a05f02` | `6dbddd4a2dd45f107e44ed3a26d1d41d` | 647014 | 4574 | 185358 | 637858 | pass | – | – | yes |
| StarCraft II | 74741 | 4.9.2.74741 | `614480ef79264b5bd084e57f912172ff` | `5af01ebfbf249f2f78343db390a1e906` | 647706 | 4574 | 186050 | 638550 | pass | – | – | yes |
| StarCraft II | 75025 | 4.9.3.75025 | `c305368c63621480462f8f516fb64374` | `f3c15824a2c697acbc1d585c69621591` | 648029 | 4588 | 186191 | 638873 | pass | – | – | yes |
| StarCraft II | 75689 | 4.10.0.75689 | `b89b5d6fa7cbf6452e721311bfbc6cb2` | `25b6ea326fbe70a967b9c0b0e5f103cb` | 649607 | 4658 | 187265 | 640451 | pass | – | – | yes |
| StarCraft II | 75800 | 4.10.1.75800 | `ddfff9ec4a171459a4f371c6cc189554` | `18ab2e9cd47751fde6a0dc2de4fac5dd` | 649738 | 4658 | 187396 | 640582 | pass | – | – | yes |
| StarCraft II | 76052 | 4.10.2.76052 | `d0f1a68aa88ba90369a84cd1439aa1c3` | `6695c64bb89b3dca6e56e1f7d81d54a9` | 650739 | 4742 | 188259 | 641583 | pass | pass | load + stock build | yes |
| StarCraft II | 76114 | 4.10.3.76114 | `cdb276d311f707c29ba664b7754a7293` | `c538af112f0a46184ab4dd023a4d1131` | 650820 | 4714 | 188386 | 641664 | pass | – | – | yes |
| StarCraft II | 76811 | 4.10.4.76811 | `ff9fa4eacec5f06deb27bd297d73ed67` | `fd2f6115d451d247ea432058bab7a4ae` | 651341 | 4826 | 188564 | 642185 | pass | – | – | yes |
| StarCraft II | 77379 | 4.11.0.77379 | `70e774e722a58287ef37d487605cd384` | `23fb963ce19bcbe16835a346da37d64c` | 658911 | 4854 | 190215 | 649755 | pass | – | – | yes |
| StarCraft II | 77474 | 4.11.1.77474 | `f92d1127a291722120ac816f09b2e583` | `4e5f95c153baa80dbe487ecea40183b9` | 659042 | 4854 | 190346 | 649886 | pass | – | – | yes |
| StarCraft II | 77535 | 4.11.2.77535 | `fc43e0897fcc93e4632ac57cbc5a2137` | `4d8041322a70f55e32dd95d8ecb662c9` | 659042 | 4854 | 190346 | 649886 | pass | – | – | yes |
| StarCraft II | 77661 | 4.11.3.77661 | `a15b8e4247434b020086354f39856c51` | `df4527a1ab2b127751a9664628880c30` | 659449 | 4980 | 190543 | 650293 | pass | – | – | yes |
| StarCraft II | 78285 | 4.11.4.78285 | `69493afab5c7b45ddb2f3442fd60f0cf` | `9b71de78b0f64a2159f1ba212a488e75` | 660124 | 5190 | 190730 | 650968 | pass | – | – | yes |
| StarCraft II | 79998 | 4.12.0.79998 | `b47567dee5dc23373bff57194538dfd3` | `f65134e840ae42d4473dc8292586d1f5` | 661436 | 5330 | 191811 | 652280 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/f6/51/f65134e840ae42d4473dc8292586d1f5) |
| StarCraft II | 80188 | 4.12.1.80188 | `44ded5aed024d23177c742fc227c615a` | `7e7531b39e57e764b7426470e81ce601` | 661436 | 5330 | 191811 | 652280 | pass | pass | load + stock build | yes |
| StarCraft II | 80669 |  | `0f01a6e9826a84c8bbdca7900116ab1c` | `1868f1b0c250b8047384ac25e7e38de0` | 670653 | 5404 | 194939 | 661497 | pass | – | – | yes |
| StarCraft II | 80948 | 5.0.0.80948 | `632c353bd3ad5432a3862260762a0d36` | `4103eace3aa1ce0fb1f9072a68fe7b9c` | 671532 | 5558 | 195344 | 662375 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/41/03/4103eace3aa1ce0fb1f9072a68fe7b9c) |
| StarCraft II | 80949 | 5.0.0.80949 | `9ae39c332883b8bf6aa190286183ed72` | `e4e9d2894e1e04205a616e89b64c3bc1` | 671529 | 5558 | 195341 | 662372 | pass | pass | load + stock build | yes |
| StarCraft II | 81009 | 5.0.1.81009 | `0d28678bc32e7f67a238f19cd3e0a2ce` | `3835e60f6e5dc346c6a7d993d70ab67b` | 671676 | 5558 | 195488 | 662519 | pass | pass | load + stock build | yes |
| StarCraft II | 81102 | 5.0.2.81102 | `dc0a1182fb4abbe8e29e3ec13cf46f68` | `17904577873ed3714a9dc176cc369c34` | 671816 | 5558 | 195619 | 662659 | pass | pass | load + stock build | yes |
| StarCraft II | 81433 | 5.0.3.81433 | `5fd8d4b6b52723b44862df29f232cf31` | `8c095ba7ef19fd7aa6c370d606d8d00d` | 672317 | 5561 | 196082 | 663160 | pass | pass | load + stock build | yes |
| StarCraft II | 82457 | 5.0.4.82457 | `d2707e265785612d12b381af6ed9dbf4` | `5d6a99ead7c70ffea1bef12a3380af9a` | 672452 | 5561 | 196217 | 663295 | pass | pass | load + stock build | yes |
| StarCraft II | 82893 | 5.0.5.82893 | `d795328c01b8a711947cc62aa9750445` | `8c72e29525937d3455e9d5b22cf1c661` | 672583 | 5561 | 196348 | 663426 | pass | pass | load + stock build | yes |
| StarCraft II | 83830 | 5.0.6.83830 | `b4745d6a4f982a3143c183d8acb6c3e3` | `cc8216a7ecbd3b32f38dec44fe416669` | 672717 | 5561 | 196482 | 663560 | pass | pass | load + stock build | yes |
| StarCraft II | 84643 | 5.0.7.84643 | `a389d1f7df9dd792fbe980533b7119ff` | `48c8a39faaded44877753e614e4ac5a5` | 672851 | 5561 | 196616 | 663694 | pass | pass | load + stock build | yes |
| StarCraft II | 86383 | 5.0.8.86383 | `22eac562cd0c6a31fb2c2c21e3aa3680` | `0636e9fa09747fd50f76e5f6389ba600` | 672982 | 5561 | 196747 | 663825 | pass | pass | load + stock build | yes |
| StarCraft II | 87485 | 5.0.9.87485 | `4f0de418ab67e2baab31215db64ad06b` | `a134be136944cf56281eb9dc36837618` | 673116 | 5561 | 196881 | 663959 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/a1/34/a134be136944cf56281eb9dc36837618) |
| StarCraft II | 87702 | 5.0.9.87702 | `f799e093428d419fd634cce9b925218c` | `744bce362c6e4d727c540b80e0af47e5` | 673113 | 5561 | 196878 | 663956 | pass | pass | load + stock build | yes |
| StarCraft II | 88500 | 5.0.10.88500 | `f38043a301b034a78ad13f558257dcf8` | `f3084b5dad59c54f4ee86de0468b20f3` | 673246 | 5561 | 197011 | 664089 | pass | pass | load + stock build | yes |
| StarCraft II | 89165 | 5.0.10.89165 | `36a9f8c9aecf5c1d6ca261b3cd0dba2d` | `d260a5d1175a653aaded1326825143bd` | 673377 | 5561 | 197142 | 664220 | pass | pass | load + stock build | yes |
| StarCraft II | 89391 | 5.0.11.89391 | `088cbb9c8f09132ca3d22ffaa99f0fcc` | `70789c3f33f4483485dc85e7a587a453` | 673511 | 5561 | 197276 | 664354 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/70/78/70789c3f33f4483485dc85e7a587a453) |
| StarCraft II | 89634 | 5.0.11.89634 | `c41060678e791e5a1c682838a9028ef7` | `5c3070aaba794056da9d605f4ef6d3cd` | 673508 | 5561 | 197273 | 664351 | pass | pass | load + stock build | yes |
| StarCraft II | 89720 | 5.0.11.89720 | `d371d4d7d1e6c131b24a09fc0e758547` | `555a49d66a51de62a04c1c1165f5551f` | 673639 | 5561 | 197404 | 664482 | pass | pass | load + stock build | yes |
| StarCraft II | 90136 | 5.0.11.90136 | `207f9dd45d02c9e6d19f868e0239e72d` | `7de712e3344750bcb334978398522e47` | 673770 | 5561 | 197535 | 664613 | pass | pass | load + stock build | yes |
| StarCraft II | 90712 | 5.0.11.90712 | `caf8804243a1ed81eaa34721e443105d` | `b0031fcaea5e2d31f0b65a754cf37212` | 673905 | 5561 | 197670 | 664748 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/b0/03/b0031fcaea5e2d31f0b65a754cf37212) |
| StarCraft II | 90779 | 5.0.11.90779 | `fcdf8a3e4006492586d611747af1e5e9` | `5328315017a92c9e6aecf324898b878d` | 673902 | 5561 | 197667 | 664745 | pass | pass | load + stock build | yes |
| StarCraft II | 90870 | 5.0.11.90870 | `a3fc7b99b9f515326107f490d0e0aa7c` | `366819038f094b451ea35c94e88973bb` | 674033 | 5561 | 197798 | 664876 | pass | pass | load + stock build | yes |
| StarCraft II | 91046 | 5.0.12.91046 | `2807941f267f3d7496b225d7c8f668a6` | `d58b334bb040e3d130773c7d649160cc` | 674167 | 5561 | 197932 | 665010 | pass | pass | load + stock build | yes (fetched 2026-12-01) |
| StarCraft II | 91115 | 5.0.12.91115 | `7857a76754feb47c823d18993c476bf0` | `b54c3fc24b48052246899237ba360105` | 674164 | 5561 | 197929 | 665007 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/b5/4c/b54c3fc24b48052246899237ba360105) |
| StarCraft II | 91959 | 5.0.13.91959 | `b8e54dd272a66e1cf3185cf657d9dc06` | `288bda49b69445ca4a03b9bdac57b11c` | 674298 | 5561 | 198063 | 665141 | pass | pass | load + stock build | yes |
| StarCraft II | 92028 | 5.0.13.92028 | `2b7746a6706f919775ef1badfc95ea1c` | `88870241368af6a8a771b4763c302069` | 674295 | 5561 | 198060 | 665138 | pass | pass | load + stock build | yes (fetched 2026-12-19) |
| StarCraft II | 92138 | 5.0.13.92138 | `d6b5bb5033a820b05c39cc615ae6f77b` | `f9aeae51d36511c83c4f539449437a66` | 674426 | 5561 | 198191 | 665269 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/f9/ae/f9aeae51d36511c83c4f539449437a66) |
| StarCraft II | 92174 | 5.0.13.92174 | `d44e66924a56b2d4bc94786d8a7eb5b8` | `7d36f644557e56d098f81dedfe16c4bb` | 674557 | 5561 | 198322 | 665400 | pass | pass | load + stock build | yes |
| StarCraft II | 92440 | 5.0.13.92440 | `79f6d78e27ed069d2d84fb14288b88b9` | `95807b4c1539aeb7f6c987485dc585ff` | 674688 | 5561 | 198453 | 665531 | pass | pass | load + stock build | yes |
| StarCraft II | 93053 | 5.0.14.93053 | `78576eed52e6e7b91bff201c1d8717a8` | `86b19f0aafbd7f4b6c9851a93f030f2a` | 674429 | 5561 | 198194 | 665272 | pass | pass | load + stock build | yes |
| StarCraft II | 93139 | 5.0.14.93139 | `7e6d257995794ce5f74cfc65c3eadb49` | `8fc2ff04af16c347a5862e8558aaa603` | 674560 | 5561 | 198325 | 665403 | pass | pass | load + stock build | yes |
| StarCraft II | 93272 | 5.0.14.93272 | `52920a9d89c7f63235945d10f3c73c64` | `f953726621916e0dd2d7578715f63d53` | 674557 | 5561 | 198322 | 665400 | pass | pass | load + stock build | yes |
| StarCraft II | 93333 | 5.0.14.93333 | `446907060311fb1cc29eb31e547bb9fd` | `e8dca12fd2324abaeccea3c0fab6d941` | 674688 | 5561 | 198453 | 665531 | pass | pass | load + stock build | yes |
| StarCraft II | 94137 | 5.0.14.94137 | `519ee8d06e384469c652dd58fc6016ac` | `8a49edce24969db23c90dea157be03c3` | 674819 | 5561 | 198584 | 665662 | pass | pass | load + stock build | yes |
| StarCraft II | 94342 | 5.0.15.94342 | `8938c0bade7104d8c95254b04ed69fd6` | `9707e92bbd7ff1c34d7e7d60b5c143d0` | 674822 | 5561 | 198587 | 665665 | pass | pass | load + stock build | yes |
| StarCraft II | 95033 | 5.0.15.95033 | `e31c038f397791ce75b67f1c17cb3ac5` | `1fb0f8c79b9348895dcc45a50050912d` | 674817 | 5561 | 198582 | 665660 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/1f/b0/1fb0f8c79b9348895dcc45a50050912d) |
| StarCraft II | 95122 | 5.0.15.95122 | `1656495877d72a71114472990f913707` | `e1f86850c184eb064b6fb53f9ff184b1` | 674822 | 5561 | 198587 | 665665 | pass | pass | load + stock build | yes |
| StarCraft II | 95133 | 5.0.15.95133 | `9172189cda6f00ebac017a5413732f89` | `027f76bd6d84feadf4592bfc918336f1` | 674817 | 5561 | 198582 | 665660 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/02/7f/027f76bd6d84feadf4592bfc918336f1) |
| StarCraft II | 95143 | 5.0.15.95143 | `75f7ed3a37cf92af803a3d347049ad8e` | `707fb27abe78d8f8734830efd7a634a9` | 674948 | 5561 | 198713 | 665791 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/70/7f/707fb27abe78d8f8734830efd7a634a9) |
| StarCraft II | 95162 | 5.0.15.95162 | `2df04cc152ab9e72e0b41b238a26fcce` | `75337bb5118674a7e064e246df9c5f1e` | 674953 | 5561 | 198718 | 665796 | pass | pass | load + stock build | yes |
| StarCraft II | 95197 | 5.0.15.95197 | `5c245a39e42941e1064db38dbff7f593` | `9cbe6376794f9ab4d6af513d64b3ca7a` | 674950 | 5561 | 198715 | 665793 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/9c/be/9cbe6376794f9ab4d6af513d64b3ca7a) |
| StarCraft II | 95198 | 5.0.15.95198 | `c4212c0d0bc9cc35d09fe5cfb17c9a73` | `55d4ddcb0477dd31b7738f59a9ce1a3f` | 674948 | 5561 | 198713 | 665791 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/55/d4/55d4ddcb0477dd31b7738f59a9ce1a3f) |
| StarCraft II | 95248 | 5.0.15.95248 | `d3bb9f619ada87f2943384daf437ea32` | `a2e46d3b1a8c2b4d5ceedae052908813` | 674950 | 5561 | 198715 | 665793 | pass | pass | load + stock build | yes |
| StarCraft II | 95256 | 5.0.15.95256 | `837d94246949691e419a4b442ef284ee` | `d51fc056407c36d3d9b527971e13f4c7` | 674948 | 5561 | 198713 | 665791 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/d5/1f/d51fc056407c36d3d9b527971e13f4c7) |
| StarCraft II | 95276 | 5.0.15.95276 | `3bbcd18727e5cf11f2b0463df805f79e` | `e6da7cada628e6405bcc4b4f7a63d0b3` | 675079 | 5561 | 198844 | 665922 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/e6/da/e6da7cada628e6405bcc4b4f7a63d0b3) |
| StarCraft II | 95299 | 5.0.15.95299 | `ef9bba0959bd280845a38efede6e4d27` | `e99ca4c4b670c77b0b20077321ceeb72` | 675081 | 5561 | 198846 | 665924 | pass | pass | load + stock build | yes |
| StarCraft II | 95323 | 5.0.15.95323 | `bb74f5a465c45c243469c34c14514055` | `f5d3af71c68797df2bc83f34c28c7073` | 675079 | 5561 | 198844 | 665922 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/f5/d3/f5d3af71c68797df2bc83f34c28c7073) |
| StarCraft II | 95354 | 5.0.15.95354 | `1ae16d5ddcd839ed37b7078e564342c4` | `98257db088afe746ec90eb38625430d9` | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/98/25/98257db088afe746ec90eb38625430d9) |
| StarCraft II | 95372 | 5.0.15.95372 | `2f47a3000614bb40f4dcc08013bfd5f5` | `61e0fe0f2451ee1ee9833f00c95e465c` | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/61/e0/61e0fe0f2451ee1ee9833f00c95e465c) |
| StarCraft II | 95385 | 5.0.15.95385 | `6557618c11da7d401c097ed9c9c67987` | `be6fcdca5fb4a6425f6cadf6d0f46956` | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/be/6f/be6fcdca5fb4a6425f6cadf6d0f46956) |
| StarCraft II | 95398 | 5.0.15.95398 | `68539d5e18060735a11cb6b8103dd63d` | `86def2edabf82fc19112f681c0094ee7` | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/86/de/86def2edabf82fc19112f681c0094ee7) |
| StarCraft II | 95405 | 5.0.15.95405 | `416373938fffb422ed87403149c16bb2` | `688e6e068d76eec6ad21d1131f7e6a78` | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/68/8e/688e6e068d76eec6ad21d1131f7e6a78) |
| StarCraft II | 95435 | 5.0.15.95435 | `efe0bcbac4a46c7f712ca5b9e363c0e4` | `ee29fe62ade7a790c8057ee8e0786f57` | 675215 | 5561 | 198975 | 666058 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/ee/29/ee29fe62ade7a790c8057ee8e0786f57) |
| StarCraft II | 95556 | 5.0.15.95556 | `4c43e1083d8442af6dd0bd76144b62a7` | `62bbe40f5dbaf90b1cc29db526fa4c19` | 675215 | 5561 | 198975 | 666058 | pass | pass | load + stock build | yes |
| StarCraft II | 95621 | 5.0.15.95621 | `b6495f6ec0b9c48627381a1338d7dcc8` | `96ccb80d8f161623b187da921cb6fb47` | 675219 | 5561 | 198979 | 666062 | pass | pass | load + stock build | yes |
| StarCraft II | 95687 | 5.0.15.95687 | `3321495c7d34a19c4ae826db07caec95` | `5e4dc64efa703c3cf0ddcd9a9d7ec59f` | 675221 | 5561 | 198981 | 666064 | pass | pass | load + stock build | yes |
| StarCraft II | 95740 | 5.0.15.95740 | `2965679cca1793eeaf969589e29db327` | `d45ed87c9e506ae12b12a5280c44f694` | 675223 | 5561 | 198983 | 666066 | pass | pass | load + stock build | yes |
| StarCraft II | 95841 | 5.0.15.95841 | `536442325aec578b31b2482f733396d5` | `af72a333de410ef396222aa3dede6bfc` | 675217 | 5561 | 198977 | 666060 | pass | pass | load + stock build | yes |
| StarCraft II | 96163 | 5.0.15.96163 | `77c990ef126d964ac326dafa457dac3e` | `c8aea37f9b63fe7d95c82defe90ee39c` | 675235 | 5561 | 198995 | 666078 | pass | pass | load + stock build | yes |
| StarCraft II | 96238 | 5.0.15.96238 | `4ec3e50812e9dbff244b403857c0f343` | `58a5f329978dcdcc2b148cb5d625c751` | 675237 | 5561 | 199002 | 666080 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/58/a5/58a5f329978dcdcc2b148cb5d625c751) |
| StarCraft II | 96242 | 5.0.15.96242 | `5e87172fcf3c11407207c1cf3faed7cb` | `03b2f30d07c20eeb807f6fbe0d36bca7` | 675237 | 5561 | 199002 | 666080 | pass | pass | load + stock build | yes (fetched 2026-12-19) |
| StarCraft II | 96314 | 5.0.15.96314 | `74445ffc50a6c3933594d6be0769d2f7` | `5b786b13402ec24476d0c8882318096d` | 675250 | 5561 | 199011 | 666093 | pass | pass | load + stock build | yes |
| StarCraft II | 96516 | 5.0.15.96516 | `b5a551ed8b1a137fffcc2ba50ec63173` | `8dec48806940d82eaa6a0be0c11dc4a1` | 675252 | 5561 | 199013 | 666095 | pass | pass | load + stock build | yes |
| StarCraft II | 96592 | 5.0.15.96592 | `ac2e912ba9feb25765fc69b171e1a58f` | `281907c64d4bedce95d26fb839385832` | 675350 | 5561 | 199110 | 666193 | pass | pass | load + stock build | yes |
| StarCraft II | 96826 | 5.0.15.96826 | `5d10117d04366221cd4c22f8054bab62` | `52c4cc5cccacf097b504325110276f2e` | 675352 | 5561 | 199112 | 666195 | pass | pass | load + stock build | yes |
| StarCraft II | 96883 | 5.0.15.96883 | `b49da51995ba9767f4c624034c211342` | `44f8466edaa310060870176b41787e40` | 675352 | 5561 | 199112 | 666195 | pass | pass | load + stock build | yes |
| StarCraft II | 96921 | 5.0.15.96921 | `c83ecff50a077219461434cf97bb5497` | `945f3ea330646fb85f2555f5c9c0bb78` | 675259 | 5561 | 199019 | 666102 | pass | pass | load + stock build | yes |
| StarCraft II | 96999 | 5.0.15.96999 | `23b8c46c24575b941b6bcc81763c11ee` | `4c0e786d0e3175c97f3804a174a4c47b` | 675262 | 5561 | 199023 | 666105 | pass | pass | load + stock build | yes (fetched 2026-12-19) |
| StarCraft II | 97172 | 5.0.16.97172 | `43d3e6abdc0ea96c86170e8ef828e204` | `83586c22aa6a2ed26aefbf5044163818` | 675093 | 5561 | 198853 | 665936 | pass | pass | load + stock build | yes (fetched 2026-12-01) |
| StarCraft II | 97337 | 5.0.16.97337 | `17ddc00ffb6141c21bc3ad259f5d70e9` | `fb74adea7267b7b7bc171ffd51a03acb` | 675224 | 5561 | 198984 | 666067 | pass | pass | load + stock build | yes (fetched 2026-12-01) |
| StarCraft II | 97364 | 5.0.16.97364 | `9305dcf6e5680ffebd8b679ef05c947f` | `9710267f5abeca76cd695bda95935fec` | 675483 | 5561 | 199243 | 666326 | pass | pass | load + stock build | yes |
| StarCraft II | 97377 | 5.0.16.97377 | `63f7f03b5c81b65e34dfa7f9d61b136a` | `f765763dbe6cc690fe241ceeab9d1256` | 675264 | 5561 | 199025 | 666107 | pass | pass | load + stock build | yes (fetched 2026-12-19) |
| StarCraft II | 97425 | 5.0.16.97425 | `0f8662fb3166f81670574d8e620e4340` | `19fb43ea1f8760dd53d9077f014f3324` | 675614 | 5561 | 199374 | 666457 | pass | pass | load + stock build | yes |
| StarCraft II | 97426 | 5.0.16.97426 | `c3de662d9ca80bb03970fddc112b5723` | `d20b2248a337484c4926c5939158fa7e` | 675266 | 5561 | 199027 | 666109 | pass | pass | load + stock build | yes (fetched 2026-12-19) |
| StarCraft II | 97563 | 5.0.16.97563 | `f364d7c8bb1a0444abc9bee547b3fbb3` | `c61c93fc71312a72d57668d9cf8050e5` | 675745 | 5561 | 199505 | 666588 | pass | pass | load + stock build | yes |
| StarCraft II | 97579 | 5.0.16.97579 | `ca45995a39d1bc3967b2ab29fa1c0a73` | `e5912dd1fff1df8b663154df647ee4d7` | 675268 | 5561 | 199029 | 666111 | pass | pass | load + stock build | yes (fetched 2026-12-01) |
| StarCraft II | 98274 | 5.0.17.98274 | `68290e964bfa93ef04cbc6a1124171ad` | `0077cea80714ee767238ef49f481f545` | 675355 | 5561 | 199115 | 666198 | pass | pass | load + stock build | yes |
| StarCraft II | 98310 | 5.0.17.98310 | `9c1f3d3d30ca252e33fc67ca05cbe1ea` | `077151392b342c07d8312e823c66b5f2` | 675876 | 5561 | 199636 | 666719 | pass | pass | load + stock build | yes |
| StarCraft II | 98311 | 5.0.17.98311 | `9e56f2e06ac09898fe75ada387f5e795` | `f815e524e2b7a4e795a8a753b9cc45c3` | 675271 | 5561 | 199032 | 666114 | pass | pass | load + stock build | yes |
| StarCraft II | 98370 | 5.0.17.98370 | `84197ed58a0329fa79cc9426e07e5fb3` | `e226f17335ae105aba89da6579fbb349` | 675270 | 5561 | 199031 | 666113 | pass | pass | load + stock build | yes |
| StarCraft II | 98745 | 5.0.17.98745 | `7360f2797c4a59583c27507dfccc48c6` | `768509d71dda56e8b9315fb7e559975f` | 676007 | 5561 | 199767 | 666850 | pass | pass | load + stock build | yes |
| Heroes of the Storm | 39153 | 15.0.39153 † | `76e546f6f1b4c2b5a2606c08384208ae` | `182f8df982fcff02536b4af5cb3bb81a` | 452948 | 156 | 85339 | 452529 | pass | pass | load + stock build | yes |
| Heroes of the Storm | 39271 | 15.1.39271 † | `4f84dd09b2bb96d1d85a3557bf84bd0c` | `511d82ce95bdc88df62c71102eb80be7` | 453009 | 158 | 85400 | 452590 | pass | – | – | yes |
| Heroes of the Storm | 39445 | 15.2.39445 † | `b3959e128489be464b4ef50eb6259480` | `6e37d426fc4f73f5d6dc087b9aa63688` | 453136 | 158 | 85522 | 452717 | pass | – | – | yes |
| Heroes of the Storm | 39595 | 15.3.39595 † | `1a6c127ae6740fa5b0ef57080b7ede34` | `4d4de6bde6873a4f1f093dc9710ade4d` | 479762 | 186 | 89636 | 479343 | pass | – | – | yes |
| Heroes of the Storm | 39709 | 15.4.39709 † | `39f73b095febb83e9323ab5f341cf58b` | `acd9d5fcbad348cf926e66371c042030` | 479823 | 186 | 89697 | 479404 | pass | – | – | yes |
| Heroes of the Storm | 39951 | 15.5.39951 † | `2b6e97f1a9c02893bc3e56e1c903eae4` | `273e4ea2756bcb50860c9cfffea80a25` | 479885 | 186 | 89759 | 479466 | pass | – | – | yes |
| Heroes of the Storm | 39951 | 15.5.39951 † | `b3ebafa30cc206a353bdbdaff80446a4` | `74af9cce80183dded726d5bea540fd79` | 479885 | 186 | 89759 | 479466 | pass | – | – | yes |
| Heroes of the Storm | 39951 | 15.5.39951 † | `eeb9a8a4632a857d6f2308eecd61f872` | `90658cbe509bdd8f56cd7e76373ea561` | 479885 | 186 | 89759 | 479466 | pass | – | – | yes |
| Heroes of the Storm | 40431 | 16.0.40431 † | `e441c0fbd5fc92a70420d544ddd4ab23` | `0918bdad9729992079fcf97ab58511da` | 505238 | 200 | 93442 | 504817 | pass | – | – | yes |
| Heroes of the Storm | 40697 | 16.1.40697 † | `226ece52b5e57b0e32c33499584f713b` | `3da84d9b76cda0e3f79255c6fee1c24b` | 505299 | 200 | 93503 | 504878 | pass | – | – | yes |
| Heroes of the Storm | 40697 | 16.1.40697 † | `444c4a37fa5fb7a6cbb4a48dabb8105f` | `ba93a6ae6cd2b0d58cc84e1b12ae5bdf` | 505299 | 200 | 93503 | 504878 | pass | – | – | yes |
| Heroes of the Storm | 41150 | 16.3.41150 † | `49eeec9c661942b79a16ca2367ae37d4` | `38e52244aeea5ec351e198abfaecae3e` | 509712 | 214 | 94220 | 509291 | pass | – | – | yes |
| Heroes of the Storm | 41150 | 16.3.41150 † | `527526fba771f772e21317803c734be1` | `b6b1042b9c7eec17a50c7c04932c2b98` | 509712 | 214 | 94220 | 509291 | pass | – | – | yes |
| Heroes of the Storm | 41150 | 16.3.41150 † | `c60842063487d2a2fc7ebe646e651302` | `8ec7bcd953ce857ea639a868d4fb1e1c` | 509712 | 214 | 94220 | 509291 | pass | – | – | yes |
| Heroes of the Storm | 41810 | 17.0.41810 † | `83d43a8647bb5ca5caa6f2f09064da55` | `608cdbca697995c325916cdf0fa07716` | 529572 | 200 | 97233 | 529151 | pass | – | – | yes |
| Heroes of the Storm | 42178 | 17.1.42178 † | `918dc94f4342572ee8ff9d23edc6f320` | `a03838120f3763099aa64f1f2d1cc776` | 529633 | 200 | 97294 | 529212 | pass | – | – | yes |
| Heroes of the Storm | 42273 | 17.2.42273 † | `b3c988a973c18c5acfc9b56a519729d1` | `488fac54e383b59fb76eda3412b8e8f7` | 543147 | 214 | 99379 | 542726 | pass | – | – | yes |
| Heroes of the Storm | 42406 | 17.3.42406 † | `7fd8ab647e951ff415b4b2eb7f425d90` | `24e7edd731165018b9f9b4aab991ae4e` | 543208 | 214 | 99440 | 542787 | pass | – | – | yes |
| Heroes of the Storm | 42506 | 17.4.42506 † | `1d3824d3385a4b8b4564520f52395363` | `c126f41c10361ec7cfa2262ae1008c96` | 543269 | 214 | 99501 | 542848 | pass | – | – | yes |
| Heroes of the Storm | 42506 | 17.4.42506 † | `95ec0b703c67306e83c1c7284687153f` | `b0b3f38770f91a45ed44a4dbd5be752d` | 543269 | 214 | 99501 | 542848 | pass | – | – | yes |
| Heroes of the Storm | 42958 | 18.0.42958 † | `18fb0a2e80402dcb8e355e324dac7f1d` | `c6c3f2d8c83cc91956ab97d8340490d8` | 559649 | 228 | 102199 | 559232 | pass | – | – | yes |
| Heroes of the Storm | 42958 | 18.0.42958 † | `c0e57ce68376a902ce1d8d9294604a72` | `5d0ffb3bf33caa9ea93107380e46f405` | 559649 | 228 | 102199 | 559232 | pass | – | – | yes |
| Heroes of the Storm | 43170 | 18.2.43170 † | `31f0db4a6ab94e504f905624d139e9c7` | `60a4c2500848b218377ba28623ca4495` | 559710 | 228 | 102260 | 559293 | pass | – | – | yes |
| Heroes of the Storm | 43259 | 18.3.43259 † | `f844e884bd39d561bf6842461ca8c013` | `c47abf1b29edfe554c71b9f6afcbf576` | 559771 | 228 | 102321 | 559354 | pass | – | – | yes |
| Heroes of the Storm | 43571 | 18.4.43571 † | `c03c481dcf6cdd60428f2aa66b3e87c4` | `a3dacbd40f60e3253acd1a9d89795585` | 566450 | 256 | 103524 | 565908 | pass | – | – | yes |
| Heroes of the Storm | 43905 | 18.5.43905 † | `4fe25387a782849ea9102784ad74bd25` | `6f3d470953735c8df751da0456954b15` | 566511 | 256 | 103585 | 565969 | pass | – | – | yes |
| Heroes of the Storm | 43905 | 18.5.43905 † | `b5de73b8ece2b358978a30dd587fb8b3` | `89522662c3f0ce6d4ce60b5725aeb83d` | 566511 | 256 | 103585 | 565969 | pass | – | – | yes |
| Heroes of the Storm | 44256 | 19.0.44256 † | `22b8113c688e1a79d8b816f49fb155c3` | `7b71aa115c961d2e93f8ed74f1fc7b33` | 580443 | 242 | 105881 | 579901 | pass | – | – | yes |
| Heroes of the Storm | 44468 | 19.0.44468 † | `f922286b5f0402273fb5838f3a88a09b` | `c668c8702e1f15f04fe281b456b9466f` | 580504 | 242 | 105942 | 579962 | pass | – | – | yes |
| Heroes of the Storm | 44737 | 19.1.44737 † | `18fb60a233c20d66a4425a0227a77316` | `fba4c3a0d04eebb11007182c8ee9f36c` | 580565 | 242 | 106003 | 580023 | pass | – | – | yes |
| Heroes of the Storm | 44797 | 19.2.44797 † | `f5acfa9c2ab806a268af4bdea836179b` | `b74edf9f78ea329733112cc2bd744009` | 580626 | 242 | 106064 | 580084 | pass | – | – | yes |
| Heroes of the Storm | 44941 | 19.3.44941 † | `272ba35757fe916eeefdfb8781b19da6` | `dfde9f5a87ad853218338b80c68dd541` | 580687 | 242 | 106125 | 580145 | pass | – | – | yes |
| Heroes of the Storm | 45024 | 19.4.45024 † | `87b3ef645c54141405f5159fae5fce45` | `c48eb10162ed469bc4b3c0b6c62842ad` | 589209 | 256 | 107259 | 588667 | pass | – | – | yes |
| Heroes of the Storm | 45228 | 19.4.45228 † | `48dd0080fd6da320180c68ac7a521a19` | `661b3a7651f77c4096a1626627dfa94b` | 589270 | 256 | 107320 | 588728 | pass | – | – | yes |
| Heroes of the Storm | 45228 | 19.4.45228 † | `8058e482e95d56be1b51802940051e7e` | `71f65e2ed6903c768378207a666763ea` | 589270 | 256 | 107320 | 588728 | pass | – | – | yes |
| Heroes of the Storm | 46158 | 20.0.46158 † | `7521260af13cef105d06a1b1f9d1ac38` | `35e23317ed621e14fcf2cb202fdc74d8` | 630286 | 270 | 115790 | 629744 | pass | – | – | yes |
| Heroes of the Storm | 46446 | 20.1.46446 † | `17256e312b110c597299fc8c1f668dfe` | `f6a266f20855a59ee1cbcb1973a273bc` | 630347 | 270 | 115851 | 629805 | pass | – | – | yes |
| Heroes of the Storm | 46690 | 20.2.46690 † | `694ffcf6922ea35349435b7c56b2f6b3` | `17959557c4d4b396fed7f3d03c77dc68` | 636501 | 255 | 117081 | 636164 | pass | – | – | yes |
| Heroes of the Storm | 46690 | 20.2.46690 † | `dcc444f1bfe711b7dcbc0991f230fa4a` | `d76d6093e2aafb0b1c0c8067d7a5d503` | 636501 | 255 | 117081 | 636164 | pass | – | – | yes |
| Heroes of the Storm | 46690 | 20.2.46690 † | `def84f8a5fbc134a96953738a730f88f` | `dac2756cf2bba324d9eae1f059603cbb` | 636501 | 255 | 117081 | 636164 | pass | – | – | yes |
| Heroes of the Storm | 46889 | 20.5.46889 † | `3b4cd2768d4211fa9b23c6473fd12480` | `dc5031964ab580293021f7c555174b31` | 636548 | 255 | 117128 | 636211 | pass | – | – | yes |
| Heroes of the Storm | 46889 | 20.5.46889 † | `eeeb20633bb9b64a124abf24566f2547` | `1307985554d38feb541f8c5a90a9213d` | 636548 | 255 | 117128 | 636211 | pass | – | – | yes |
| Heroes of the Storm | 47219 | 21.0.47219 † | `f949ce6cbf97bed5b5ce053ad864550f` | `6dd6470f631eea31db5f33fe958c6571` | 660967 | 353 | 121270 | 660636 | pass | – | – | yes |
| Heroes of the Storm | 47479 | 21.1.47479 † | `37b9767da8c59e9b7e4ef65b55dd159b` | `63b278a9ae24965db010df2b0bf6f249` | 661014 | 353 | 121317 | 660683 | pass | – | – | yes |
| Heroes of the Storm | 47479 | 21.1.47479 † | `defc6defc2c77a7769ff484fe2f85bdb` | `b0501d22a91ccdadbf586dc03cb18c47` | 661028 | 353 | 121331 | 660697 | pass | – | – | yes |
| Heroes of the Storm | 48027 | 22.0.48027 † | `5af84137c582ce2ad016c4466dc09906` | `b65d0ee72b72a1dbd58990ce9eaa9d2e` | 665612 | 427 | 122206 | 665183 | pass | – | – | yes |
| Heroes of the Storm | 48297 | 22.1.48297 † | `bb70a5e40e0d32318bb3a14a0ad32321` | `f01dd1da5277f16677c27f533d3f6335` | 665668 | 427 | 122263 | 665239 | pass | – | – | yes |
| Heroes of the Storm | 48548 | 22.2.48548 † | `ceecd4ba00a34b0a52bb101ddb2af926` | `c9334c1e07eb3419c332f6d83a7d7863` | 665729 | 427 | 122324 | 665300 | pass | – | – | yes |
| Heroes of the Storm | 48760 | 22.3.48760 † | `c2ffdf7497043281d5dbfc099a5750b1` | `69c419841381b0aa98b9df4fd8c469e7` | 687232 | 426 | 126034 | 686803 | pass | – | – | yes |
| Heroes of the Storm | 49008 | 22.4.49008 † | `498a6138c3453c42f64d94cb3c8d6987` | `891c5b74f52847ab23bfa9ab7bfc3c30` | 687360 | 426 | 126162 | 686931 | pass | – | – | yes |
| Heroes of the Storm | 49076 | 22.5.49076 † | `a95dac696a7eaa27d64a16ab5bfe4864` | `aaf1f54a4d21c7052fbb99fb667a6cc0` | 701663 | 440 | 127793 | 701234 | pass | pass | load + stock build | yes |
| Heroes of the Storm | 49278 | 22.6.49278 † | `a7677bb55e3dc07eb516851bede14691` | `9469b80e41d478685297366de92fcf5c` | 701794 | 440 | 127924 | 701365 | pass | – | – | yes |
| Heroes of the Storm | 49278 | 22.6.49278 † | `c7a095d5d09523d9b5a7aaf7ad6c80f7` | `4641c8cf073f7a2b8de8d35ef0a45336` | 701794 | 440 | 127924 | 701365 | pass | – | – | yes |
| Heroes of the Storm | 49747 | 23.0.49747 † | `a8f16f0871c3f4ab93d95ed4785289b3` | `d1abb6e91e9adb2d9a153261d75e6866` | 722601 | 454 | 130564 | 722172 | pass | – | – | yes |
| Heroes of the Storm | 49907 | 23.1.49907 † | `3741f1e73dba89b8298afa34853cd29f` | `80ba03b192cff749dc1019e5bc0ba091` | 722732 | 454 | 130695 | 722303 | pass | – | – | yes |
| Heroes of the Storm | 50286 | 23.2.50286 † | `f8ba5f5b59fdbfa267eb9df30fa64e95` | `e271cf545d3cf7fce4ceb278e8fa592b` | 722863 | 454 | 130826 | 722434 | pass | – | – | yes |
| Heroes of the Storm | 50441 | 23.3.50441 † | `bae7a3c0c2951ff88551284ee5fa70b5` | `d483fb8c2e06f4f5486b38ce512955bb` | 733491 | 468 | 132244 | 733062 | pass | – | – | yes |
| Heroes of the Storm | 50441 | 23.3.50441 † | `eb19b7e966fb0895bfe9a1367d8f5bae` | `7aecc9520c165620c80e2c32989533c5` | 733491 | 468 | 132244 | 733062 | pass | – | – | yes |
| Heroes of the Storm | 50950 | 23.5.50950 † | `fa531026ff665fb1aa6cb9f34cfd0e9c` | `fa42232bdcf49b795d14099b7e776217` | 733622 | 468 | 132375 | 733193 | pass | – | – | yes |
| Heroes of the Storm | 51375 | 24.1.51375 † | `b037aeada5d0fbb80f13ffdcaae56fb4` | `66dc1849ccccda61853db18d6aa9a826` | 736957 | 482 | 133476 | 736528 | pass | – | – | yes |
| Heroes of the Storm | 51609 | 24.1.51609 † | `ac0857e2cf004ac32b26d5cfa6f49280` | `eba54001be2434ea407781ecb3a87031` | 737087 | 482 | 133606 | 736658 | pass | – | – | yes |
| Heroes of the Storm | 51779 | 24.1.51779 † | `5ca55d7b06a1a412a8f0b9c4fdb72e40` | `246771fa41763f6fc4141412f30281f7` | 737218 | 482 | 133737 | 736789 | pass | – | – | yes |
| Heroes of the Storm | 51923 | 24.2.51923 † | `43e0e77181b5ad19337a0ef693afef9d` | `a49961f18cb4b4e5a13d734935e8b2fd` | 737349 | 482 | 133868 | 736920 | pass | – | – | yes |
| Heroes of the Storm | 52008 | 24.3.52008 † | `566ce180fc2bf98bfd3af30a6ab86275` | `67ac6d8e47ea91ef76f26200dadaa68f` | 737480 | 482 | 133999 | 737051 | pass | – | – | yes |
| Heroes of the Storm | 52124 | 24.4.52124 † | `83f844fda1196e2a689476a5a6a5e9ee` | `6a391f35e08121b70c4d3f880796f60e` | 746305 | 506 | 135298 | 745876 | pass | – | – | yes |
| Heroes of the Storm | 52351 | 24.5.52351 † | `cc315d726ec60415ce0838449d8b9c80` | `bf740c576b8c195ad90835f65e9ec5d9` | 746436 | 506 | 135429 | 746007 | pass | – | – | yes |
| Heroes of the Storm | 52647 | 24.6.52647 † | `a2960775c6bcb5835b39a8e1049b7dd6` | `443522065b4b54981322a891316fe146` | 746567 | 506 | 135560 | 746138 | pass | – | – | yes |
| Heroes of the Storm | 52860 | 2.25.0.52860 † | `1c6d305cd4571d1751ad5cd0119659b1` | `4049a361b8a6934276d031f451da8acd` | 828005 | 548 | 148013 | 827576 | pass | – | – | yes |
| Heroes of the Storm | 52986 | 2.25.1.52986 † | `1f01b047d0f62fa816c83655a2520d32` | `8fbe9183000d79686e21e4f75f7bef0b` | 828133 | 548 | 148141 | 827704 | pass | – | – | yes |
| Heroes of the Storm | 52986 | 2.25.1.52986 † | `20f1cc42a055be4b78761e7e857d31ec` | `bf3fc1215bedbac9deb699c8e7b71d44` | 828136 | 548 | 148144 | 827707 | pass | – | – | yes |
| Heroes of the Storm | 53275 | 2.25.3.53275 † | `467dcac3a244e28100d6ec898312473b` | `92bff34c578aa50e7d0726cb7b47659d` | 828267 | 548 | 148275 | 827838 | pass | – | – | yes |
| Heroes of the Storm | 53548 | 2.25.4.53548 † | `7cc9431c36382ca2e0de249b01285694` | `4c88fae2a3df37a435c4260afabe0167` | 855845 | 562 | 151523 | 855416 | pass | – | – | yes |
| Heroes of the Storm | 53965 | 2.25.5.53965 † | `b3038b02178a008a104a2b128a296765` | `8f76b75d4dd701159a1c70ec0da69706` | 855974 | 562 | 151652 | 855545 | pass | – | – | yes |
| Heroes of the Storm | 54339 | 2.26.0.54339 † | `10ccfadc192123f1f76def992aea8c02` | `2f227a26bfbe2a13cee937fe7acce999` | 848378 | 662 | 152555 | 847949 | pass | – | – | yes |
| Heroes of the Storm | 54968 | 2.26.1.54968 † | `61a592302f82fcfcc5e4464566eb7974` | `c9d076bf96d04b5b2cb98cfcc6fb2df4` | 848509 | 662 | 152686 | 848080 | pass | – | – | yes |
| Heroes of the Storm | 55010 | 2.26.2.55010 † | `16b449391fae90a8c2c7afaca5aff57a` | `3c568386902dbe146fe7f5e54e2b8d3f` | 848640 | 662 | 152817 | 848211 | pass | – | – | yes |
| Heroes of the Storm | 55288 | 2.26.3.55288 † | `5133617ceb7423757ed7efccce5c70f7` | `5cfd25ec8f1ba304f9d0fbdc07e885a4` | 863604 | 676 | 155272 | 863175 | pass | – | – | yes |
| Heroes of the Storm | 55844 | 2.26.4.55844 † | `24716496b6c995668d72da7ce61370e7` | `80ea3269d316e8f11cd65080ac5e7b14` | 863736 | 676 | 155404 | 863307 | pass | – | – | yes |
| Heroes of the Storm | 56175 | 2.27.0.56175 † | `0e886871b9193583a3d4520ef4f5726f` | `f7b97c66efa9b7256ae3feb25f3135b9` | 886935 | 701 | 158426 | 886502 | pass | – | – | yes |
| Heroes of the Storm | 56361 | 2.27.1.56361 † | `c632d096e98c428719c9d02d4e68b07b` | `1eff06724df1a1a0cba59d655cec5b4c` | 887066 | 701 | 158557 | 886633 | pass | – | – | yes |
| Heroes of the Storm | 56705 | 2.27.2.56705 † | `1e0c5c5e5ba6644b8a54da86dfa68cd2` | `b6e9f6cd58fabeb1404f100a1b704e9e` | 887197 | 701 | 158688 | 886764 | pass | – | – | yes |
| Heroes of the Storm | 57062 | 2.27.3.57062 † | `d3ca74f94a8f405bf66e48c08eda89be` | `6b8743dfcacb77505330fa0c71fd2744` | 923170 | 715 | 163084 | 922737 | pass | – | – | yes |
| Heroes of the Storm | 57286 | 2.27.4.57286 † | `1a6426f8dc42cfd904ba8dc41c1f71ae` | `65c902ad2912a8c7fb646cc8dc4dafdb` | 923301 | 715 | 163215 | 922868 | pass | – | – | yes |
| Heroes of the Storm | 57589 | 2.27.5.57589 † | `55fb4a4c9992f1ec3b06ceb72e624be9` | `6b0be697727ed7b843e9966642d25ba4` | 923432 | 715 | 163346 | 922999 | pass | – | – | yes |
| Heroes of the Storm | 57797 | 2.28.0.57797 † | `aafe240d838c72ecce9a5ea46c435728` | `bf20a4c7cfa75aa7f52f91cde1c0ce58` | 946029 | 1091 | 167832 | 945594 | pass | – | – | yes |
| Heroes of the Storm | 58209 | 2.28.1.58209 † | `fd9bd09a45e19b7c21917f9a696241fc` | `93eaa49b50aad8f5a40bdfe9d8fd329f` | 946160 | 1091 | 167963 | 945725 | pass | – | – | yes |
| Heroes of the Storm | 58482 | 2.28.2.58482 † | `8eff103b146a52799b93fa9cd6268a61` | `09a3d982df5e60a11deae76991094810` | 946291 | 1091 | 168094 | 945856 | pass | – | – | yes |
| Heroes of the Storm | 58623 | 2.28.3.58623 † | `e8345e3a3d01dbd3ae304c5bdb58d42d` | `fca5ac53580f6b7005281d28f4464917` | 958795 | 1105 | 170682 | 958360 | pass | – | – | yes |
| Heroes of the Storm | 58795 | 2.28.4.58795 † | `80ca65c6e548c72fa223e563421c9a79` | `d4bb9013603939f438ad4856851d3994` | 958926 | 1105 | 170813 | 958491 | pass | – | – | yes |
| Heroes of the Storm | 59239 | 2.28.5.59239 † | `c6f5040c170c7ff555658d9dd43b4636` | `4530aff780196ca1a01b3d34e2475c51` | 959057 | 1105 | 170944 | 958622 | pass | – | – | yes |
| Heroes of the Storm | 59657 | 2.29.0.59657 † | `7732e51f309cb4c9be01c1e19be9b8f9` | `d962678fadeb6d7ccbc99ea1c371d5e7` | 978697 | 1179 | 175134 | 978262 | pass | – | – | yes |
| Heroes of the Storm | 59799 | 2.29.1.59799 † | `c2aa27cac66df31f416bc1e86f47665b` | `48436a5379e324f1c2e03397a112684e` | 978829 | 1179 | 175266 | 978394 | pass | – | – | yes |
| Heroes of the Storm | 59988 | 2.29.2.59988 | `24b2be4947467234cd52232f2724e738` | `b4acfde984f108a9e4109ea3471c492f` | 978962 | 1179 | 175407 | 978527 | pass | – | – | yes |
| Heroes of the Storm | 60399 | 2.29.3.60399 † | `0d1b003fcd89ae4a4aa15132cddf86d6` | `4c3a12b11155ac6b1927241a0feca225` | 992588 | 1207 | 178018 | 992151 | pass | – | – | yes |
| Heroes of the Storm | 60522 | 2.29.4.60522 † | `4b2ed451129f237ea74d1bb709f8f161` | `1dbb3e34790297cdf83f266104e89ea9` | 992540 | 1207 | 177970 | 992103 | pass | – | – | yes |
| Heroes of the Storm | 60632 | 2.29.5.60632 † | `beb2220996342fcf464e89cbabc11256` | `25dd377a2a08ab8a6e225756c9a72df6` | 992671 | 1207 | 178101 | 992234 | pass | – | – | yes |
| Heroes of the Storm | 60821 | 2.29.6.60821 | `7ee48bbdc3d7ae2eed711a995235aadd` | `9a9042c5b2575dc6c6f669df7474703f` | 992802 | 1207 | 178232 | 992365 | pass | – | – | yes |
| Heroes of the Storm | 61129 | 2.29.7.61129 † | `e1d34908de848b5c099804f5c4eebee0` | `0086ebeeec83fc43b2684601751821aa` | 1019772 | 1232 | 182162 | 1019335 | pass | – | – | yes |
| Heroes of the Storm | 61361 | 2.29.8.61361 † | `c4419b88b5a7f18eacb4e5041f6e87cd` | `0f887d8233187a98f1179759450c4aa0` | 1019927 | 1232 | 182317 | 1019490 | pass | – | – | yes |
| Heroes of the Storm | 61552 | 2.29.9.61552 † | `2d16c16c2392f19d7a49e12e6d8369fa` | `88efdb6dbeb5aa8b85af77a2b3ca4923` | 1020061 | 1232 | 182448 | 1019624 | pass | – | – | yes |
| Heroes of the Storm | 61952 | 2.30.0.61952 † | `ede683b6aeb0b7f7a52269e335f9c7a9` | `c92867a1d2e73b183f7e365442acbe5f` | 1029346 | 1260 | 183341 | 1028903 | pass | – | – | yes |
| Heroes of the Storm | 62119 | 2.30.1.62119 † | `0ad6df2e785b085ba2f3a786c285b0ee` | `bbbe0642a94d0cc079a262b5ef9de030` | 1029477 | 1260 | 183472 | 1029034 | pass | pass | load + stock build | yes |
| Heroes of the Storm | 62212 | 2.30.2.62212 | `e0ed8b0b7d9b394c82477315619843c4` | `c33359fa81e0905350ff3cb8905c588f` | 1029608 | 1260 | 183603 | 1029165 | pass | – | – | yes |
| Heroes of the Storm | 62424 | 2.30.3.62424 | `51c8a007a81029ac3f74c6c138c0ef36` | `5caf6a5157e2d7656ec4f93efabe53d4` | 1029739 | 1260 | 183734 | 1029296 | pass | – | – | yes |
| Heroes of the Storm | 62833 | 2.30.4.62833 † | `e42cae94fed8188ee79629660c617cec` | `7a6e9b68191ca8095fd6bcd0994c4370` | 1033932 | 1263 | 184711 | 1033489 | pass | – | – | yes |
| Heroes of the Storm | 63070 | 2.30.5.63070 | `1599ace90ea4fd518d275f4a15a73e4e` | `f140178e901284e1020782d2e871867d` | 1034053 | 1263 | 184832 | 1033610 | pass | – | – | yes |
| Heroes of the Storm | 63402 | 2.30.6.63402 | `68670e9f37349325e0ecefd436f79c63` | `c2438a9fadf41c4c4cd4d39558b71e42` | 1034195 | 1263 | 184974 | 1033752 | pass | – | – | yes |
| Heroes of the Storm | 63507 | 2.31.0.63507 † | `6aa7bb00c711b656599ce0959b66cd3b` | `de228bf835a3e10509c158f4a3761194` | 1045239 | 1321 | 187146 | 1044796 | pass | – | – | yes |
| Heroes of the Storm | 63635 | 2.31.1.63635 | `db66d01995475deb6745f3b7bd733b35` | `96f0d3589f89939a0db497ec8f3ab9a3` | 1045370 | 1321 | 187277 | 1044927 | pass | – | – | yes |
| Heroes of the Storm | 64100 | 2.31.2.64100 † | `7747eb3ccc6be615735c62c232cd5032` | `b734f06b305317f9e97c9cc65f9d5bae` | 1045511 | 1321 | 187418 | 1045068 | pass | – | – | yes |
| Heroes of the Storm | 64129 | 2.31.3.64129 † | `93fd69c20d0dea40aafa93783ae0fa5b` | `4e9d9aee2104b3f2776d060b2060c09a` | 1045642 | 1321 | 187549 | 1045199 | pass | – | – | yes |
| Heroes of the Storm | 64455 | 2.32.0.64455 | `5cc6883b8699a20cd28244d364b8c226` | `e0084d34223b13036f428fdc2c11c7fd` | 1069911 | 1335 | 190443 | 1069468 | pass | – | – | yes |
| Heroes of the Storm | 64657 | 2.32.1.64657 | `b5c82f95c979b5eac83f468253cdbca5` | `5a1140a7624ace3d7546ee5d67402eed` | 1070042 | 1335 | 190574 | 1069599 | pass | – | – | yes |
| Heroes of the Storm | 64863 | 2.32.2.64863 † | `50983bd9bc20a78e99032ce3f653c2c4` | `eca05b1a3639426353617fd285939d1a` | 1070194 | 1335 | 190726 | 1069751 | pass | – | – | yes |
| Heroes of the Storm | 65006 | 2.32.3.65006 † | `68842a60efef988cf37610a8105336c8` | `6cb9ac8f998cb57d78ce69bf2c9b947e` | 1070325 | 1335 | 190857 | 1069882 | pass | – | – | yes |
| Heroes of the Storm | 65285 | 2.33.0.65285 † | `faa2c978dac15e6905a5cb2722eac9c4` | `879a398d82b7f278a512ae156c5f951b` | 1074018 | 1335 | 192332 | 1073575 | pass | – | – | yes |
| Heroes of the Storm | 65617 | 2.33.1.65617 | `7a149663f443a852497e70a06ca366b7` | `ce2c1443808b63fb0a6d385886d6fdae` | 1074155 | 1335 | 192469 | 1073712 | pass | – | – | yes |
| Heroes of the Storm | 65751 | 2.34.0.65751 † | `e413c76d62cb0cde1110e25e950fd7c2` | `1b8deec7c5d0360a45781ddf2b1aee0e` | 1110812 | 1377 | 198147 | 1110369 | pass | – | – | yes |
| Heroes of the Storm | 65846 | 2.34.1.65846 | `603b12b7fce3f58e2a079bdd18013cfe` | `8853d2208793fa8a8b0c200364bcc1a7` | 1110946 | 1377 | 198278 | 1110503 | pass | – | – | yes |
| Heroes of the Storm | 65943 | 2.34.2.65943 | `bf270344713096bc9d1c43176031d91a` | `6e325677502086869d9461bdad5b993e` | 1111093 | 1377 | 198425 | 1110650 | pass | – | – | yes |
| Heroes of the Storm | 66182 | 2.34.3.66182 | `d4ae466bc3b5bbe660819f4d2b08b411` | `6256c4f53c0076babdce237c3f5b7186` | 1111224 | 1377 | 198556 | 1110781 | pass | – | – | yes |
| Heroes of the Storm | 66488 | 2.35.0.66488 † | `95289a8ff263c92fd87586eef423b486` | `30a8b08a3d05a6ee0ed14fe1666a569c` | 1123131 | 1377 | 200546 | 1122688 | pass | – | – | yes |
| Heroes of the Storm | 66810 | 2.35.1.66810 † | `7bdaaef43bade36703ea82a12b751ee0` | `64bfc76859e7074d83568984e03116de` | 1123262 | 1377 | 200677 | 1122819 | pass | – | – | yes |
| Heroes of the Storm | 66946 | 2.35.2.66946 † | `b5bbef4ea81204abc62199fabddb4ad7` | `0a08b436b9174793ff68673e86de8b00` | 1123393 | 1377 | 200808 | 1122950 | pass | – | – | yes |
| Heroes of the Storm | 67143 | 2.36.0.67143 | `bf57cd100fde037afbbf352238490fa2` | `a5e08239a1ecef1b586f53477082231c` | 1143842 | 1391 | 203509 | 1143399 | pass | – | – | yes |
| Heroes of the Storm | 67462 | 2.36.1.67462 | `92a9ac8e39064f2d5a4d59d1ad4c7ff8` | `4dbefa603f12fa5e8943efdf5db419f6` | 1143973 | 1391 | 203640 | 1143530 | pass | – | – | yes |
| Heroes of the Storm | 67621 | 2.36.2.67621 | `76e9821d04a0cb0f4fc9430dad97edaa` | `4c8ccd047cf915da24dbfe9ad7ceab04` | 1144104 | 1391 | 203771 | 1143661 | pass | – | – | yes |
| Heroes of the Storm | 67985 | 2.37.0.67985 | `8d4a8e9130226e6641cda33eb43ceac0` | `ba216686dfc2574c79be455006700f29` | 1162072 | 1402 | 205992 | 1161629 | pass | – | – | yes |
| Heroes of the Storm | 68509 | 2.37.1.68509 † | `c1220aa4add3506193819283e75d1122` | `5d54a983df3eb5a9e3f91083c72e9ea0` | 1162201 | 1402 | 206121 | 1161758 | pass | – | – | yes |
| Heroes of the Storm | 68740 | 2.38.0.68740 † | `8e17d7ee6f55f92fc5163a7e3c88f2a0` | `aef0b6e7c0bcae9d49dd3f9587a9aadc` | 1172258 | 1402 | 208103 | 1171815 | pass | – | – | yes |
| Heroes of the Storm | 68778 | 2.38.1.68778 † | `00f79143d570851ac8d2d1e1e3dea2b9` | `4c856d88ce983814bc442d160edeb466` | 1172389 | 1402 | 208234 | 1171946 | pass | – | – | yes |
| Heroes of the Storm | 69185 | 2.38.2.69185 † | `e75cfc08c531bd8bef653bddeb1f224a` | `3e5dd81b4011147b2282d8ea9e287faf` | 1172520 | 1402 | 208365 | 1172077 | pass | – | – | yes |
| Heroes of the Storm | 69264 | 2.38.3.69264 † | `e9272205dd2bba523c9b38423985c54f` | `8275adfef8e849219095b686c3c40636` | 1172651 | 1402 | 208496 | 1172208 | pass | – | – | yes |
| Heroes of the Storm | 69350 | 2.39.0.69350 † | `61c9d96a2bb17ce9cc7b2f013e68a6a0` | `757bd28417758ff6e3b9823c3440acb8` | 1190193 | 1416 | 211001 | 1189750 | pass | – | – | yes |
| Heroes of the Storm | 69790 | 2.39.1.69790 † | `f9cba8fbbca230650ae975b6f7a52651` | `9e2f0b6d147628783368bd0d437526be` | 1190325 | 1416 | 211133 | 1189882 | pass | – | – | yes |
| Heroes of the Storm | 69823 | 2.39.2.69823 | `60c402f1287c282ad50db99ebb8631b7` | `8d05b88ba4f3ea6df4b61a620fb66b8e` | 1190455 | 1416 | 211263 | 1190012 | pass | – | – | yes |
| Heroes of the Storm | 70200 | 2.40.0.70200 | `90717d4ea1702e2fdf88ba74fd7d5b50` | `85c3dc26e282a9dcd379d7fd46caac44` | 1205469 | 1430 | 213552 | 1205028 | pass | – | – | yes |
| Heroes of the Storm | 70616 | 2.40.1.70616 | `ce1ba32f508da0dccae63eea093b6ae4` | `7e1b575ebbfb8d810081df452ad82e46` | 1205605 | 1430 | 213682 | 1205164 | pass | – | – | yes |
| Heroes of the Storm | 70920 | 2.41.0.70920 † | `0d1bffa86d9c2abaa51ccd853bbc1b15` | `2ef2db263d41f11828da983b131839b6` | 1221146 | 1430 | 216213 | 1220705 | pass | – | – | yes |
| Heroes of the Storm | 71040 | 2.41.1.71040 † | `864dc243699c31adb96f103a10f51895` | `3c48061037c4fb2c61958ccb8ad96dd8` | 1221276 | 1430 | 216343 | 1220835 | pass | – | – | yes |
| Heroes of the Storm | 71138 | 2.41.2.71138 † | `c27f09957f174466804f2b1a1c95b1bb` | `e1c654b141d5a4ba5dc8be166a6dd2f9` | 1221406 | 1430 | 216473 | 1220965 | pass | – | – | yes |
| Heroes of the Storm | 71449 | 2.42.0.71449 † | `31e8e7c49eccc3f45f5b72fdc04e62e2` | `6d567e868543f0a0f47917f0900a123d` | 1236881 | 1444 | 218269 | 1236440 | pass | – | – | yes |
| Heroes of the Storm | 71652 | 2.42.1.71652 † | `0467366a478320b7fda37bb1fbaf0094` | `6787d3c125044a5797402c464aecdcd8` | 1237011 | 1444 | 218399 | 1236570 | pass | – | – | yes |
| Heroes of the Storm | 71931 | 2.42.2.71931 † | `2a41165ed5a2a222b5eb15108d1d64bf` | `a772b60e798b0ed9d31860a237562350` | 1235316 | 1444 | 216704 | 1234875 | pass | – | – | yes |
| Heroes of the Storm | 72191 | 2.43.0.72191 † | `42a85765e1caa2e6847af70d1ed90280` | `5ab83c4ba929ee83c292307ae7b413bb` | 1239894 | 1444 | 217685 | 1239451 | pass | – | – | yes |
| Heroes of the Storm | 72307 | 2.43.1.72307 † | `25da4d602efcc5b2a1fd1103a8147d50` | `f5ed01a9f41fe0bc9699d5a624d10509` | 1240025 | 1444 | 217816 | 1239582 | pass | – | – | yes |
| Heroes of the Storm | 72481 | 2.43.2.72481 † | `72f713ab3b0ae87275d8134ffd603ea3` | `a711000b018fbc4457c3a9b5c3b8ab90` | 1240155 | 1444 | 217946 | 1239712 | pass | – | – | yes |
| Heroes of the Storm | 72649 | 2.43.3.72649 † | `af1f613ee8f946d481347ebaebf24c17` | `01ff1afcd7a9b942e4f0b0f8cf242914` | 1240285 | 1444 | 218076 | 1239842 | pass | – | – | yes |
| Heroes of the Storm | 73016 | 2.44.0.73016 † | `ec1723445957a1b1773381e28360d429` | `6477854dd7af9fd51978b02a8610671c` | 1079201 | 1444 | 205534 | 1078758 | pass | – | – | yes |
| Heroes of the Storm | 73493 | 2.44.1.73493 | `f0b42a94b87b899ccb1ea25f3314b4a6` | `29942cf2ead324d57afa32a79a452b34` | 1079331 | 1444 | 205664 | 1078888 | pass | – | – | yes |
| Heroes of the Storm | 73662 | 2.45.0.73662 | `ca53592f7f92051e15bd0d26fb5f0ea1` | `1a44892b39c36e41b01334f604420154` | 1093138 | 1458 | 209479 | 1092695 | pass | – | – | yes |
| Heroes of the Storm | 74238 | 2.45.1.74238 | `78fa5e270a5e03512fd1cf0f7b19b9be` | `247a6a9d7f4f2d924b202c691cdf00b2` | 1093268 | 1458 | 209609 | 1092825 | pass | – | – | yes |
| Heroes of the Storm | 74739 | 2.46.0.74739 † | `ec31f28d4fedaa168e2fdc6c5605147b` | `d6e2ebf8f1bf4ce6f0a1ef62f84210bc` | 1102619 | 1458 | 211282 | 1102176 | pass | pass | load + stock build | yes |
| Heroes of the Storm | 75132 | 2.46.1.75132 | `049fc5bd55fe0f681792efdb96b3e503` | `8fad28658bca254680113da5bf5ca612` | 1102751 | 1458 | 211414 | 1102308 | pass | – | – | yes |
| Heroes of the Storm | 75589 | 2.47.0.75589 † | `f3c74afe7edba0d2bf180311fde7aaa0` | `5974f4c200a3339bc2fe6596427565bb` | 1109509 | 1472 | 212660 | 1109066 | pass | – | – | yes |
| Heroes of the Storm | 75792 | 2.47.1.75792 † | `9384e9bf3a16098414cc3a439ae9dea0` | `cab5999f527fc7c2a89a7d58dd980ead` | 1109639 | 1472 | 212790 | 1109196 | pass | – | – | yes |
| Heroes of the Storm | 76003 | 2.47.2.76003 † | `e9e3859c293e97c0b6a51a58f1b8164b` | `258cb2aa2b496b344b255c2aa2587e34` | 1109769 | 1472 | 212920 | 1109326 | pass | – | – | yes |
| Heroes of the Storm | 76124 | 2.47.3.76124 | `01b7184d3e47abd26e9378fea7fab781` | `24fe14a81e74e7e4bdcded56f5919329` | 1109899 | 1472 | 213050 | 1109456 | pass | – | – | yes |
| Heroes of the Storm | 76268 | 2.48.0.76268 † | `d0ffad8ae030ee45ad07416312bcf67a` | `58b945d09b372aad174969cae6715702` | 1110649 | 1472 | 213774 | 1110206 | pass | – | – | yes |
| Heroes of the Storm | 76389 | 2.48.0.76389 † | `ed677d14d3a5a33ad6a3e48a82263a65` | `334ecf89fc95971c02214e853e95de67` | 1110778 | 1472 | 213903 | 1110335 | pass | – | – | yes |
| Heroes of the Storm | 76437 | 2.48.1.76437 † | `387d3fe1b0bff78bbf536f0c36211773` | `565ada13e2cf6e8b42f519d71b6d8482` | 1110907 | 1472 | 214032 | 1110464 | pass | – | – | yes |
| Heroes of the Storm | 76517 | 2.48.1.76517 † | `2120a2abd11575650813df952cc3dc2a` | `27694086af6bb22aade0d7dc8434ac0f` | 1111036 | 1472 | 214161 | 1110593 | pass | – | – | yes |
| Heroes of the Storm | 76781 | 2.48.2.76781 † | `593ec45bb1d6fa102a5866faaf7939c6` | `0bc1d1a460d6f5e2c1dfdf49a330c352` | 1111202 | 1472 | 214324 | 1110759 | pass | – | – | yes |
| Heroes of the Storm | 76893 | 2.48.2.76893 † | `4b55fd3252eb7a7f4ecc71cff77fd608` | `355fe63c4f3da968306783f8c278dab1` | 1111335 | 1472 | 214457 | 1110892 | pass | – | – | yes |
| Heroes of the Storm | 77205 | 2.48.3.77205 † | `586d7ed42a851ba57e4795ee104913e6` | `0663336b1744470739ffdbb34db84ce3` | 1111464 | 1472 | 214586 | 1111021 | pass | – | – | yes |
| Heroes of the Storm | 77406 | 2.48.4.77406 † | `c9b4f9bcb0da4fd02fe82f885c6a59f2` | `0a5e61a2b14b2349c2704979ae912287` | 1111593 | 1472 | 214715 | 1111150 | pass | – | – | yes |
| Heroes of the Storm | 77525 | 2.49.0.77525 † | `1083f867a7581b6ba55d8546c054fe47` | `a09a410ceb161c2d3d31041152cbfd99` | 1127180 | 1486 | 217256 | 1126737 | pass | – | – | yes |
| Heroes of the Storm | 77548 | 2.49.0.77548 † | `edadfc6b64bda6d0fa0e145eef4cdbe6` | `9aab06b7f7ab4be41215fc7758133196` | 1127309 | 1486 | 217385 | 1126866 | pass | – | – | yes |
| Heroes of the Storm | 77692 | 2.49.1.77692 † | `894aadafa4b36e176cd13fe490eb5b1e` | `3754b19843ce5a2862f0a8dddfc30e5f` | 1127443 | 1486 | 217518 | 1127000 | pass | – | – | yes |
| Heroes of the Storm | 77981 | 2.49.2.77981 † | `5f229ff3f1367340fc03df050f7b526b` | `c2d204d71dfefdbcfa83c8229adbaf54` | 1127572 | 1486 | 217647 | 1127129 | pass | – | – | yes |
| Heroes of the Storm | 78256 | 2.49.3.78256 † | `e72dd6af45fb81c46f72240786fd56e7` | `856649cac229e7da0170682e0e14ce0a` | 1127701 | 1486 | 217776 | 1127258 | pass | – | – | yes |
| Heroes of the Storm | 78679 | 2.49.4.78679 † | `66b983b39d45d3d768b3f98eb7dc4c35` | `bfa0dca625d619bcab02681f15249873` | 1127830 | 1486 | 217905 | 1127387 | pass | – | – | yes |
| Heroes of the Storm | 78725 | 2.49.4.78725 † | `8866871ea111cbc5302267f493d5ebd6` | `e1ae892f52faca1ceb3fb26fc7b65fa6` | 1127959 | 1486 | 218034 | 1127516 | pass | – | – | yes |
| Heroes of the Storm | 79033 | 2.50.0.79033 † | `239b1f65c6fc12dc7b64a3e48b3aefdd` | `bf9cab6cbffdad4aa97b73cb4e9e144b` | 1133991 | 1486 | 219359 | 1133548 | pass | – | – | yes |
| Heroes of the Storm | 79155 | 2.50.0.79155 † | `2e8bc2b9340f72bc964fdc51a798e13f` | `94b6ea542ce1a8277739056624ed797f` | 1134243 | 1486 | 219509 | 1133800 | pass | – | – | yes |
| Heroes of the Storm | 79515 | 2.50.1.79515 † | `6ccbc436795fbbba1af188f63a76e69e` | `41627beeba374e55c63436a801b2d0ad` | 1134385 | 1486 | 219650 | 1133942 | pass | – | – | yes |
| Heroes of the Storm | 79999 | 2.50.2.79999 † | `08daed19fcd038024e508466d56d352c` | `2a8850e97bb268083778396df3568868` | 1134514 | 1486 | 219779 | 1134071 | pass | – | – | yes |
| Heroes of the Storm | 80046 | 2.50.2.80046 † | `f78c4e187eac894de87e8974dccbe72b` | `8ef3704861e3f9f9a12502612d70fbe8` | 1134643 | 1486 | 219908 | 1134200 | pass | – | – | yes |
| Heroes of the Storm | 80333 | 2.51.0.80333 † | `f43e5ab1c09aa01dea86d1b805cf4e0d` | `810bfe4b86963e20c672854e6e26f2e9` | 1142032 | 1514 | 221724 | 1141589 | pass | – | – | yes |
| Heroes of the Storm | 80702 | 2.51.1.80702 † | `e7fc24c298c95354a34eb1aeff29acb1` | `ed0cd216d524e2c986de0d8fcd40e5ef` | 1142134 | 1500 | 221851 | 1141691 | pass | – | – | yes |
| Heroes of the Storm | 81376 | 2.51.2.81376 † | `0f0e80d5e318d76973b48b29eeb09345` | `e38f5dfe0230fcecf0052e30e981e784` | 1142268 | 1500 | 221985 | 1141825 | pass | – | – | yes |
| Heroes of the Storm | 81700 | 2.52.0.81700 † | `472112368409b9f1c52f1b3c0820bb33` | `3034b4c3869d9ccb5967fcefa603319d` | 1143021 | 1514 | 222606 | 1142578 | pass | – | – | yes |
| Heroes of the Storm | 82169 | 2.52.1.82169 † | `51c4e7f802b393175368662e10161e9c` | `bac7e95215a9b1ef483aa65347cf9799` | 1143137 | 1514 | 222722 | 1142694 | pass | – | – | yes |
| Heroes of the Storm | 82624 | 2.52.2.82624 † | `28f502c1142f51dad6167029d92fc184` | `28e4ed4fb46bbf4e7eebde9dd113a93d` | 1143266 | 1514 | 222851 | 1142823 | pass | – | – | yes |
| Heroes of the Storm | 83004 | 2.53.0.83004 | `d49424bafd8e2f0a9d1e892fa34583a7` | `dce33a68ebb11c716c7a1e8668f591e1` | 1148979 | 1514 | 223761 | 1148536 | pass | pass | load + stock build | yes |
| Heroes of the Storm | 83086 | 2.53.0.83086 † | `885e45a015060889ae4d5fde72c64de6` | `fbff7a2a16addfc5a5e6605911d07866` | 1149152 | 1514 | 223934 | 1148709 | pass | – | – | yes |
| Heroes of the Storm | 83632 | 2.53.1.83632 † | `09e520ac82f556f398d2bdd0e6fa2329` | `aaedce872e1008682bc94b530714e48a` | 1149281 | 1514 | 224063 | 1148838 | pass | – | – | yes |
| Heroes of the Storm | 83716 | 2.53.1.83716 † | `1b2a59c0596f69c43613e161c6871a52` | `a082aa602a055163f8b266aacbfed87e` | 1149410 | 1514 | 224192 | 1148967 | pass | – | – | yes |
| Heroes of the Storm | 84200 | 2.53.2.84200 † | `69d49f70546395b219cc4af99f347622` | `c4e8dcf50e3b956bfc12c3d918ba6933` | 1149542 | 1514 | 224324 | 1149099 | pass | – | – | yes |
| Heroes of the Storm | 84249 | 2.53.2.84249 † | `b8ccc06988dfbdff65542c31bd92d985` | `c739b9df4ca13ce9cb7a5986082e6f08` | 1149671 | 1514 | 224453 | 1149228 | pass | – | – | yes |
| Heroes of the Storm | 85027 | 2.54.0.85027 † | `105ad376bb0628b043e00d19e3c72cd3` | `f609b91e807b71b449b4b7f2537f1ab5` | 1198147 | 1514 | 227903 | 1197704 | pass | – | – | yes |
| Heroes of the Storm | 85267 |  | `61366a2c15d47036ef4f7ce7745f5e11` | `6b5d92c5c41840764d3b8c18b64f97b5` | 1198276 | 1514 | 228032 | 1197833 | pass | – | – | yes |
| Heroes of the Storm | 85311 | 2.54.2.85311 † | `3b7890ab4f656ce1ec8b5ad2f0700f5e` | `8261e35c1691ad591b1c5230633fc0e4` | 1198405 | 1514 | 228161 | 1197962 | pass | – | – | yes |
| Heroes of the Storm | 85551 | 2.54.2.85551 † | `21501a93ea00ab8e9a24d228165905f2` | `0d792b256d69d2367fa2a92ad1be1c32` | 1198534 | 1514 | 228290 | 1198091 | pass | – | – | yes |
| Heroes of the Storm | 85576 | 2.54.2.85576 † | `1f952fd6d2e75a881124def39404cc7f` | `c5d316c482915e7c55ba52e3d9d4c6e6` | 1198663 | 1514 | 228419 | 1198220 | pass | – | – | yes |
| Heroes of the Storm | 85894 | 2.54.3.85894 † | `f4b04ce4d019d27754270e727ecc2ef7` | `334d7a99e387d263f9f3d840ec212d52` | 1198796 | 1514 | 228552 | 1198353 | pass | – | – | yes |
| Heroes of the Storm | 86223 | 2.54.4.86223 † | `18a3fb1a3b9e43f33de9aa3ae868c489` | `950b68daacb4ab8a9869c00e1c0f12de` | 1198925 | 1514 | 228681 | 1198482 | pass | – | – | yes |
| Heroes of the Storm | 86813 | 2.55.0.86813 | `ffc19d12370b868fc48e1792a424be3c` | `1dc1c0ac8601ed51d7b2962fd705bda9` | 1199386 | 1514 | 229116 | 1198943 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/hots/data/1d/c1/1dc1c0ac8601ed51d7b2962fd705bda9) |
| Heroes of the Storm | 86938 | 2.55.0.86938 † | `b133e551749071ae0e53b324d889b9e2` | `a3ca7ea11de45317bbd1548b6371ab40` | 1199360 | 1514 | 229090 | 1198917 | pass | – | – | yes |
| Heroes of the Storm | 87306 | 2.55.1.87306 † | `44081a96415c250925e6c3de2cc6d81f` | `ea26cb162be975cf56196c9813ad154e` | 1199489 | 1514 | 229219 | 1199046 | pass | – | – | yes |
| Heroes of the Storm | 87774 | 2.55.2.87774 † | `11b545f4a1ccdc160214f6ddd80cf42c` | `fe8616e8069b4bf1c22246197295cf8f` | 1199619 | 1514 | 229348 | 1199175 | pass | – | – | yes |
| Heroes of the Storm | 87990 | 2.55.2.87990 † | `130784318f6bfb294f7ab097377b4425` | `db0d4f30712e7e725d4e3aaeec6df359` | 1199749 | 1514 | 229478 | 1199305 | pass | – | – | yes |
| Heroes of the Storm | 88122 | 2.55.2.88122 † | `cec450bbb25b132e96d183cecd48d4b0` | `5b7ac1e1e5319806f543e6c62a1a81b0` | 1199879 | 1514 | 229607 | 1199435 | pass | – | – | yes |
| Heroes of the Storm | 88481 | 2.55.3.88481 † | `5666be043afcb2d761c6c2cb931d5d2a` | `0f49d33711ad9dcf8e296725cc78aa8d` | 1200008 | 1514 | 229736 | 1199564 | pass | – | – | yes |
| Heroes of the Storm | 88936 | 2.55.3.88936 † | `049f5ef507faaf9228d49b7c72634468` | `c9ec691634da54b9d41d913bb245df47` | 1200138 | 1514 | 229866 | 1199694 | pass | pass | load | yes |
| Heroes of the Storm | 89566 | 2.55.3.89566 | `6991cecf95c1917af07b52c9a063d64c` | `3ccfe04945599417f3de95cb0750c8fb` | 1200267 | 1514 | 229995 | 1199823 | pass | pass | load | yes |
| Heroes of the Storm | 89754 | 2.55.3.89754 | `1a62d034e54b9bb56b6bf51bf7d567ac` | `3f9708a329df4125cf720b726da9dfe6` | 1200396 | 1514 | 230124 | 1199952 | pass | pass | load | yes |

† version matched by build number only. Rows are distinct roots (by CKey); several products or versions can share one root.
