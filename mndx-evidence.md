# MNDX roots: historic test matrix

Evidence for [mndx-root.md](mndx-root.md) and [mar-database.md](mar-database.md): every MNDX root found, checked by an independent reader, and a sample by readers written from the specification and by the stock marisa-trie library.

## Availability

Sources: 115 build configurations from a local mirror of the public CDN and from the public CDN itself, and a scan of the mirror's data files for every BLTE blob that decodes to an MNDX root (integrity: the EKey equals the MD5 of the BLTE header, and the MD5 of the content is the CKey). Distinct roots: StarCraft II 176 (root header builds 38215–98745), Heroes of the Storm 207 (root header builds 39153–89754).

Not obtained: 7 build configurations whose root is held only inside CDN archives not present locally; no older root was found. On 2026-12-02 the public CDN served 356 of these roots by EKey and refused 23 (StarCraft II 22, Heroes of the Storm 1); a copy of each is linked in the table (original BLTE, named by EKey; a single private server that may not keep them indefinitely or at that address). The other 4 were fetched from the CDN on 2026-12-01 and are not in the mirror. Header versions 0 / 1 and other MAR configuration words do not occur, so they are covered by synthetic fixtures only (`scripts/mar_fixture_gen.py`).

Attribution: a build configuration names its product; a root found only by the scan is attributed to a game by the mirror directory, and its version comes from a build list entry with the same root key or, marked †, the same build number. Version source counts: build_id 177, root_key 124, config 71, none 11.

## Summary

| Check | Roots passing |
|---|---|
| Independent reader (WhiteoutLib): parse, MAR invariants, byte-exact MAR round trip, every package / file / full name looks up to its own id | 383 / 383 |
| Spec-only readers (`mar_stream.py`, `mar_index_check.py`, `mar_ref.py`: byte-exact stream, rank / select rebuild, the client's lookup on every key) | 94 / 94 run |
| Stock marisa-trie 1.4.2 loads every MAR, ids and restored keys agree for every key, byte round trip (`mar_marisa_check.py`) | 94 / 94 run |
| Stock marisa-trie default build from the key lists equals the stored MARs (differences only in unused padding bits) | 91 / 94 run |

The spec readers and marisa ran on every root named by a build configuration through 2026-12-01 and on a sample of the other roots spread over the build range, the oldest root of each game included; `–` in the table means not run.

Not equal to the stock build: Heroes of the Storm 88936, Heroes of the Storm 89566, Heroes of the Storm 89754. In each (rerun by hand: HotS 88936, 89566, 89754) only MAR2 differs: the built trie has the same length, and 10 bytes differ in the first two levels' label and link arrays, where the stored and built bytes are the same labels in a different order (a different order among siblings). Which builder rule causes it is not known. The stored tries still load in marisa-trie, and every key id and restored key agrees.

Header (version, format): (2, 2) × 383. MAR configuration words (MAR0, MAR1, MAR2): ('0x21001', '0x21001', '0x21005') × 383. Nested tries per MAR: (0, 0, 4) × 383 (MAR2 has 5 levels).

## Per root

| Game | Root build | Version | Records | Packages | Files (MAR1) | Full names (MAR2) | Independent reader | Spec readers | marisa | On CDN 2026-12-02 |
|---|---|---|---|---|---|---|---|---|---|---|
| StarCraft II | 38215 | 3.0.0.38215 | 280444 | 1389 | 95306 | 274589 | pass | pass | load + stock build | yes |
| StarCraft II | 38535 | 3.0.1.38535 | 280613 | 1391 | 95367 | 274758 | pass | – | – | yes |
| StarCraft II | 38624 | 3.0.2.38624 | 280613 | 1391 | 95367 | 274758 | pass | – | – | yes |
| StarCraft II | 38749 | 3.0.3.38749 | 281259 | 1391 | 95573 | 275404 | pass | – | – | yes |
| StarCraft II | 38996 | 3.0.4.38996 | 434039 | 1858 | 131711 | 425933 | pass | – | – | yes |
| StarCraft II | 39117 | 3.0.5.39117 | 434215 | 1858 | 131780 | 426109 | pass | – | – | yes |
| StarCraft II | 39576 | 3.1.0.39576 | 454161 | 1858 | 133656 | 446055 | pass | – | – | yes |
| StarCraft II | 39948 | 3.1.1.39948 | 454223 | 1858 | 133717 | 446117 | pass | – | – | yes |
| StarCraft II | 40384 | 3.1.2.40384 | 454218 | 1858 | 133715 | 446112 | pass | – | – | yes |
| StarCraft II | 40977 | 3.1.3.40977 | 454286 | 1858 | 133784 | 446180 | pass | – | – | yes |
| StarCraft II | 41128 | 3.1.3.41128 | 454286 | 1858 | 133784 | 446180 | pass | – | – | yes |
| StarCraft II | 41219 | 3.1.4.41219 | 454286 | 1858 | 133784 | 446180 | pass | – | – | yes |
| StarCraft II | 41743 | 3.2.0.41743 | 475414 | 1963 | 141392 | 466991 | pass | – | – | yes |
| StarCraft II | 41973 | 3.2.1.41973 | 475508 | 1974 | 141453 | 467085 | pass | – | – | yes |
| StarCraft II | 42253 | 3.2.2.42253 | 475508 | 1974 | 141453 | 467085 | pass | pass | load + stock build | yes |
| StarCraft II | 42932 | 3.3.0.42932 | 481283 | 2451 | 143177 | 472860 | pass | – | – | yes |
| StarCraft II | 43199 | 3.3.1.43199 | 481344 | 2451 | 143238 | 472921 | pass | – | – | yes |
| StarCraft II | 43478 | 3.3.2.43478 | 483972 | 2563 | 143535 | 475549 | pass | – | – | yes |
| StarCraft II | 44401 | 3.4.0.44401 | 484760 | 2633 | 144207 | 476337 | pass | – | – | yes |
| StarCraft II | 44983 | 3.5.0.44983 | 501493 | 2791 | 149935 | 492844 | pass | – | – | yes |
| StarCraft II | 45186 | 3.5.1.45186 | 501554 | 2791 | 149996 | 492905 | pass | – | – | yes |
| StarCraft II | 45364 | 3.5.2.45364 | 501558 | 2791 | 149999 | 492909 | pass | – | – | yes |
| StarCraft II | 45542 |  | 481527 | 2451 | 143421 | 473104 | pass | – | – | yes |
| StarCraft II | 45556 |  | 484155 | 2563 | 143718 | 475732 | pass | – | – | yes |
| StarCraft II | 45593 |  | 484882 | 2633 | 144329 | 476459 | pass | – | – | yes |
| StarCraft II | 45737 | 3.5.3.45737 | 501558 | 2791 | 149999 | 492909 | pass | – | – | yes |
| StarCraft II | 45944 |  | 501558 | 2791 | 149999 | 492909 | pass | – | – | yes |
| StarCraft II | 46154 | 3.6.0.46154 | 512092 | 2931 | 151470 | 503443 | pass | – | – | yes |
| StarCraft II | 47185 | 3.7.0.47185 | 519373 | 3113 | 152672 | 510724 | pass | pass | load + stock build | yes |
| StarCraft II | 47484 | 3.7.1.47484 | 519434 | 3113 | 152733 | 510785 | pass | – | – | yes |
| StarCraft II | 47932 |  | 519435 | 3113 | 152734 | 510786 | pass | – | – | yes |
| StarCraft II | 48258 | 3.8.0.48258 | 538451 | 3287 | 158089 | 529559 | pass | – | – | yes |
| StarCraft II | 48645 | 3.9.0.48645 | 548213 | 3329 | 159842 | 539321 | pass | – | – | yes |
| StarCraft II | 48960 | 3.9.1.48960 | 548379 | 3329 | 160008 | 539487 | pass | – | – | yes |
| StarCraft II | 49716 | 3.10.0.49716 | 554641 | 3469 | 160673 | 545749 | pass | – | – | yes |
| StarCraft II | 49957 | 3.10.1.49957 | 554419 | 3469 | 160801 | 545527 | pass | – | – | yes |
| StarCraft II | 51149 | 3.11.0.51149 | 555779 | 3595 | 161350 | 546887 | pass | – | – | yes |
| StarCraft II | 51702 | 3.12.0.51702 | 557744 | 3595 | 161847 | 548852 | pass | – | – | yes |
| StarCraft II | 52910 | 3.13.0.52910 | 567164 | 3749 | 164045 | 558272 | pass | – | – | yes |
| StarCraft II | 53644 | 3.14.0.53644 | 569384 | 3749 | 164524 | 560492 | pass | – | – | yes |
| StarCraft II | 54518 | 3.15.0.54518 | 573411 | 3749 | 164873 | 564519 | pass | – | – | yes |
| StarCraft II | 54724 | 3.15.1.54724 | 573542 | 3749 | 165004 | 564650 | pass | – | – | yes |
| StarCraft II | 55505 | 3.16.0.55505 | 576799 | 3861 | 166683 | 567907 | pass | pass | load + stock build | yes |
| StarCraft II | 55958 | 3.16.1.55958 | 576936 | 3861 | 166820 | 568044 | pass | – | – | yes |
| StarCraft II | 56787 | 3.17.0.56787 | 591690 | 3861 | 169889 | 582534 | pass | – | – | yes |
| StarCraft II | 57218 | 3.17.1.57218 | 591821 | 3861 | 170020 | 582665 | pass | – | – | yes |
| StarCraft II | 57490 |  | 591821 | 3861 | 170020 | 582665 | pass | – | – | yes |
| StarCraft II | 57507 | 3.18.0.57507 | 593656 | 3861 | 170194 | 584500 | pass | – | – | yes |
| StarCraft II | 58400 | 3.19.0.58400 | 593967 | 3833 | 170596 | 584811 | pass | – | – | yes |
| StarCraft II | 58600 | 3.19.1.58600 | 594098 | 3833 | 170727 | 584942 | pass | – | – | yes |
| StarCraft II | 59587 | 4.0.0.59587 | 607881 | 3831 | 172267 | 598725 | pass | – | – | yes |
| StarCraft II | 59729 | 4.0.1.59729 | 608012 | 3831 | 172398 | 598856 | pass | – | – | yes |
| StarCraft II | 59877 | 4.0.2.59877 | 608014 | 3831 | 172398 | 598858 | pass | – | – | yes |
| StarCraft II | 60259 |  | 608014 | 3831 | 172398 | 598858 | pass | – | – | yes |
| StarCraft II | 60321 | 4.1.1.60321 | 609074 | 3831 | 172924 | 599918 | pass | – | – | yes |
| StarCraft II | 60604 | 4.1.2.60604 | 609215 | 3831 | 173065 | 600059 | pass | – | – | yes |
| StarCraft II | 61021 | 4.1.3.61021 | 609215 | 3831 | 173065 | 600059 | pass | pass | load + stock build | yes |
| StarCraft II | 61545 | 4.1.4.61545 | 609216 | 3831 | 173066 | 600060 | pass | – | – | yes |
| StarCraft II | 62347 | 4.2.0.62347 | 609341 | 3831 | 173187 | 600185 | pass | – | – | yes |
| StarCraft II | 62848 | 4.2.1.62848 | 609590 | 3831 | 173438 | 600434 | pass | – | – | yes |
| StarCraft II | 63454 | 4.2.2.63454 | 609170 | 3831 | 173525 | 600014 | pass | – | – | yes |
| StarCraft II | 63785 | 4.2.3.63785 | 609301 | 3831 | 173656 | 600145 | pass | – | – | yes |
| StarCraft II | 64128 | 4.2.4.64128 | 609301 | 3831 | 173656 | 600145 | pass | – | – | yes |
| StarCraft II | 64469 | 4.3.0.64469 | 609935 | 3831 | 174277 | 600779 | pass | – | – | yes |
| StarCraft II | 65089 |  | 610066 | 3831 | 174408 | 600910 | pass | – | – | yes |
| StarCraft II | 65094 | 4.3.1.65094 | 610039 | 3831 | 174411 | 600883 | pass | – | – | yes |
| StarCraft II | 65384 | 4.3.2.65384 | 610213 | 3831 | 174552 | 601057 | pass | – | – | yes |
| StarCraft II | 65895 | 4.4.0.65895 | 614261 | 3831 | 175184 | 605105 | pass | – | – | yes |
| StarCraft II | 66668 | 4.4.1.66668 | 614620 | 3831 | 175494 | 605464 | pass | – | – | yes |
| StarCraft II | 67188 | 4.5.0.67188 | 616637 | 4013 | 177065 | 607481 | pass | – | – | yes |
| StarCraft II | 67344 | 4.5.1.67344 | 616769 | 4013 | 177197 | 607613 | pass | pass | load + stock build | yes |
| StarCraft II | 67797 |  | 616769 | 4013 | 177197 | 607613 | pass | – | – | yes |
| StarCraft II | 67926 | 4.6.0.67926 | 624738 | 4013 | 178790 | 615582 | pass | – | – | yes |
| StarCraft II | 68195 | 4.6.1.68195 | 624886 | 4013 | 178937 | 615730 | pass | – | – | yes |
| StarCraft II | 69232 | 4.6.2.69232 | 624926 | 4013 | 178977 | 615770 | pass | – | – | yes |
| StarCraft II | 70154 | 4.7.0.70154 | 630140 | 4181 | 180481 | 620984 | pass | – | – | yes |
| StarCraft II | 70326 | 4.7.1.70326 | 630354 | 4181 | 180694 | 621198 | pass | – | – | yes |
| StarCraft II | 71061 | 4.8.0.71061 | 631524 | 4209 | 181700 | 622368 | pass | – | – | yes |
| StarCraft II | 71523 | 4.8.1.71523 | 631711 | 4209 | 181887 | 622555 | pass | – | – | yes |
| StarCraft II | 71663 | 4.8.2.71663 | 631894 | 4209 | 182070 | 622738 | pass | – | – | yes |
| StarCraft II | 72282 | 4.8.3.72282 | 632462 | 4293 | 182436 | 623306 | pass | – | – | yes |
| StarCraft II | 73286 | 4.8.4.73286 | 632781 | 4293 | 182755 | 623625 | pass | – | – | yes |
| StarCraft II | 73559 | 4.8.5.73559 | 633094 | 4363 | 182898 | 623938 | pass | – | – | yes |
| StarCraft II | 73620 | 4.8.6.73620 | 633225 | 4363 | 183029 | 624069 | pass | – | – | yes |
| StarCraft II | 74071 | 4.9.0.74071 | 646531 | 4462 | 185196 | 637375 | pass | pass | load + stock build | yes |
| StarCraft II | 74456 | 4.9.1.74456 | 647014 | 4574 | 185358 | 637858 | pass | – | – | yes |
| StarCraft II | 74741 | 4.9.2.74741 | 647706 | 4574 | 186050 | 638550 | pass | – | – | yes |
| StarCraft II | 75025 | 4.9.3.75025 | 648029 | 4588 | 186191 | 638873 | pass | – | – | yes |
| StarCraft II | 75689 | 4.10.0.75689 | 649607 | 4658 | 187265 | 640451 | pass | – | – | yes |
| StarCraft II | 75800 | 4.10.1.75800 | 649738 | 4658 | 187396 | 640582 | pass | – | – | yes |
| StarCraft II | 76052 | 4.10.2.76052 | 650739 | 4742 | 188259 | 641583 | pass | pass | load + stock build | yes |
| StarCraft II | 76114 | 4.10.3.76114 | 650820 | 4714 | 188386 | 641664 | pass | – | – | yes |
| StarCraft II | 76811 | 4.10.4.76811 | 651341 | 4826 | 188564 | 642185 | pass | – | – | yes |
| StarCraft II | 77379 | 4.11.0.77379 | 658911 | 4854 | 190215 | 649755 | pass | – | – | yes |
| StarCraft II | 77474 | 4.11.1.77474 | 659042 | 4854 | 190346 | 649886 | pass | – | – | yes |
| StarCraft II | 77535 | 4.11.2.77535 | 659042 | 4854 | 190346 | 649886 | pass | – | – | yes |
| StarCraft II | 77661 | 4.11.3.77661 | 659449 | 4980 | 190543 | 650293 | pass | – | – | yes |
| StarCraft II | 78285 | 4.11.4.78285 | 660124 | 5190 | 190730 | 650968 | pass | – | – | yes |
| StarCraft II | 79998 | 4.12.0.79998 | 661436 | 5330 | 191811 | 652280 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/f6/51/f65134e840ae42d4473dc8292586d1f5) |
| StarCraft II | 80188 | 4.12.1.80188 | 661436 | 5330 | 191811 | 652280 | pass | pass | load + stock build | yes |
| StarCraft II | 80669 |  | 670653 | 5404 | 194939 | 661497 | pass | – | – | yes |
| StarCraft II | 80948 | 5.0.0.80948 | 671532 | 5558 | 195344 | 662375 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/41/03/4103eace3aa1ce0fb1f9072a68fe7b9c) |
| StarCraft II | 80949 | 5.0.0.80949 | 671529 | 5558 | 195341 | 662372 | pass | pass | load + stock build | yes |
| StarCraft II | 81009 | 5.0.1.81009 | 671676 | 5558 | 195488 | 662519 | pass | pass | load + stock build | yes |
| StarCraft II | 81102 | 5.0.2.81102 | 671816 | 5558 | 195619 | 662659 | pass | pass | load + stock build | yes |
| StarCraft II | 81433 | 5.0.3.81433 | 672317 | 5561 | 196082 | 663160 | pass | pass | load + stock build | yes |
| StarCraft II | 82457 | 5.0.4.82457 | 672452 | 5561 | 196217 | 663295 | pass | pass | load + stock build | yes |
| StarCraft II | 82893 | 5.0.5.82893 | 672583 | 5561 | 196348 | 663426 | pass | pass | load + stock build | yes |
| StarCraft II | 83830 | 5.0.6.83830 | 672717 | 5561 | 196482 | 663560 | pass | pass | load + stock build | yes |
| StarCraft II | 84643 | 5.0.7.84643 | 672851 | 5561 | 196616 | 663694 | pass | pass | load + stock build | yes |
| StarCraft II | 86383 | 5.0.8.86383 | 672982 | 5561 | 196747 | 663825 | pass | pass | load + stock build | yes |
| StarCraft II | 87485 | 5.0.9.87485 | 673116 | 5561 | 196881 | 663959 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/a1/34/a134be136944cf56281eb9dc36837618) |
| StarCraft II | 87702 | 5.0.9.87702 | 673113 | 5561 | 196878 | 663956 | pass | pass | load + stock build | yes |
| StarCraft II | 88500 | 5.0.10.88500 | 673246 | 5561 | 197011 | 664089 | pass | pass | load + stock build | yes |
| StarCraft II | 89165 | 5.0.10.89165 | 673377 | 5561 | 197142 | 664220 | pass | pass | load + stock build | yes |
| StarCraft II | 89391 | 5.0.11.89391 | 673511 | 5561 | 197276 | 664354 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/70/78/70789c3f33f4483485dc85e7a587a453) |
| StarCraft II | 89634 | 5.0.11.89634 | 673508 | 5561 | 197273 | 664351 | pass | pass | load + stock build | yes |
| StarCraft II | 89720 | 5.0.11.89720 | 673639 | 5561 | 197404 | 664482 | pass | pass | load + stock build | yes |
| StarCraft II | 90136 | 5.0.11.90136 | 673770 | 5561 | 197535 | 664613 | pass | pass | load + stock build | yes |
| StarCraft II | 90712 | 5.0.11.90712 | 673905 | 5561 | 197670 | 664748 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/b0/03/b0031fcaea5e2d31f0b65a754cf37212) |
| StarCraft II | 90779 | 5.0.11.90779 | 673902 | 5561 | 197667 | 664745 | pass | pass | load + stock build | yes |
| StarCraft II | 90870 | 5.0.11.90870 | 674033 | 5561 | 197798 | 664876 | pass | pass | load + stock build | yes |
| StarCraft II | 91046 | 5.0.12.91046 | 674167 | 5561 | 197932 | 665010 | pass | pass | load + stock build | yes (fetched 2026-12-01) |
| StarCraft II | 91115 | 5.0.12.91115 | 674164 | 5561 | 197929 | 665007 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/b5/4c/b54c3fc24b48052246899237ba360105) |
| StarCraft II | 91959 | 5.0.13.91959 | 674298 | 5561 | 198063 | 665141 | pass | pass | load + stock build | yes |
| StarCraft II | 92138 | 5.0.13.92138 | 674426 | 5561 | 198191 | 665269 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/f9/ae/f9aeae51d36511c83c4f539449437a66) |
| StarCraft II | 92174 | 5.0.13.92174 | 674557 | 5561 | 198322 | 665400 | pass | pass | load + stock build | yes |
| StarCraft II | 92440 | 5.0.13.92440 | 674688 | 5561 | 198453 | 665531 | pass | pass | load + stock build | yes |
| StarCraft II | 93053 | 5.0.14.93053 | 674429 | 5561 | 198194 | 665272 | pass | pass | load + stock build | yes |
| StarCraft II | 93139 | 5.0.14.93139 | 674560 | 5561 | 198325 | 665403 | pass | pass | load + stock build | yes |
| StarCraft II | 93272 | 5.0.14.93272 | 674557 | 5561 | 198322 | 665400 | pass | pass | load + stock build | yes |
| StarCraft II | 93333 | 5.0.14.93333 | 674688 | 5561 | 198453 | 665531 | pass | pass | load + stock build | yes |
| StarCraft II | 94137 | 5.0.14.94137 | 674819 | 5561 | 198584 | 665662 | pass | pass | load + stock build | yes |
| StarCraft II | 94342 | 5.0.15.94342 | 674822 | 5561 | 198587 | 665665 | pass | pass | load + stock build | yes |
| StarCraft II | 95033 | 5.0.15.95033 | 674817 | 5561 | 198582 | 665660 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/1f/b0/1fb0f8c79b9348895dcc45a50050912d) |
| StarCraft II | 95122 | 5.0.15.95122 | 674822 | 5561 | 198587 | 665665 | pass | pass | load + stock build | yes |
| StarCraft II | 95133 | 5.0.15.95133 | 674817 | 5561 | 198582 | 665660 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/02/7f/027f76bd6d84feadf4592bfc918336f1) |
| StarCraft II | 95143 | 5.0.15.95143 | 674948 | 5561 | 198713 | 665791 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/70/7f/707fb27abe78d8f8734830efd7a634a9) |
| StarCraft II | 95162 | 5.0.15.95162 | 674953 | 5561 | 198718 | 665796 | pass | pass | load + stock build | yes |
| StarCraft II | 95197 | 5.0.15.95197 | 674950 | 5561 | 198715 | 665793 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/9c/be/9cbe6376794f9ab4d6af513d64b3ca7a) |
| StarCraft II | 95198 | 5.0.15.95198 | 674948 | 5561 | 198713 | 665791 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/55/d4/55d4ddcb0477dd31b7738f59a9ce1a3f) |
| StarCraft II | 95248 | 5.0.15.95248 | 674950 | 5561 | 198715 | 665793 | pass | pass | load + stock build | yes |
| StarCraft II | 95256 | 5.0.15.95256 | 674948 | 5561 | 198713 | 665791 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/d5/1f/d51fc056407c36d3d9b527971e13f4c7) |
| StarCraft II | 95276 | 5.0.15.95276 | 675079 | 5561 | 198844 | 665922 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/e6/da/e6da7cada628e6405bcc4b4f7a63d0b3) |
| StarCraft II | 95299 | 5.0.15.95299 | 675081 | 5561 | 198846 | 665924 | pass | pass | load + stock build | yes |
| StarCraft II | 95323 | 5.0.15.95323 | 675079 | 5561 | 198844 | 665922 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/f5/d3/f5d3af71c68797df2bc83f34c28c7073) |
| StarCraft II | 95354 | 5.0.15.95354 | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/98/25/98257db088afe746ec90eb38625430d9) |
| StarCraft II | 95372 | 5.0.15.95372 | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/61/e0/61e0fe0f2451ee1ee9833f00c95e465c) |
| StarCraft II | 95385 | 5.0.15.95385 | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/be/6f/be6fcdca5fb4a6425f6cadf6d0f46956) |
| StarCraft II | 95398 | 5.0.15.95398 | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/86/de/86def2edabf82fc19112f681c0094ee7) |
| StarCraft II | 95405 | 5.0.15.95405 | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/68/8e/688e6e068d76eec6ad21d1131f7e6a78) |
| StarCraft II | 95435 | 5.0.15.95435 | 675215 | 5561 | 198975 | 666058 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/ee/29/ee29fe62ade7a790c8057ee8e0786f57) |
| StarCraft II | 95556 | 5.0.15.95556 | 675215 | 5561 | 198975 | 666058 | pass | pass | load + stock build | yes |
| StarCraft II | 95621 | 5.0.15.95621 | 675219 | 5561 | 198979 | 666062 | pass | pass | load + stock build | yes |
| StarCraft II | 95687 | 5.0.15.95687 | 675221 | 5561 | 198981 | 666064 | pass | pass | load + stock build | yes |
| StarCraft II | 95740 | 5.0.15.95740 | 675223 | 5561 | 198983 | 666066 | pass | pass | load + stock build | yes |
| StarCraft II | 95841 | 5.0.15.95841 | 675217 | 5561 | 198977 | 666060 | pass | pass | load + stock build | yes |
| StarCraft II | 96163 | 5.0.15.96163 | 675235 | 5561 | 198995 | 666078 | pass | pass | load + stock build | yes |
| StarCraft II | 96238 | 5.0.15.96238 | 675237 | 5561 | 199002 | 666080 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/sc2/data/58/a5/58a5f329978dcdcc2b148cb5d625c751) |
| StarCraft II | 96314 | 5.0.15.96314 | 675250 | 5561 | 199011 | 666093 | pass | pass | load + stock build | yes |
| StarCraft II | 96516 | 5.0.15.96516 | 675252 | 5561 | 199013 | 666095 | pass | pass | load + stock build | yes |
| StarCraft II | 96592 | 5.0.15.96592 | 675350 | 5561 | 199110 | 666193 | pass | pass | load + stock build | yes |
| StarCraft II | 96826 | 5.0.15.96826 | 675352 | 5561 | 199112 | 666195 | pass | pass | load + stock build | yes |
| StarCraft II | 96883 | 5.0.15.96883 | 675352 | 5561 | 199112 | 666195 | pass | pass | load + stock build | yes |
| StarCraft II | 96921 | 5.0.15.96921 | 675259 | 5561 | 199019 | 666102 | pass | pass | load + stock build | yes |
| StarCraft II | 97172 | 5.0.16.97172 | 675093 | 5561 | 198853 | 665936 | pass | pass | load + stock build | yes (fetched 2026-12-01) |
| StarCraft II | 97337 | 5.0.16.97337 | 675224 | 5561 | 198984 | 666067 | pass | pass | load + stock build | yes (fetched 2026-12-01) |
| StarCraft II | 97364 | 5.0.16.97364 | 675483 | 5561 | 199243 | 666326 | pass | pass | load + stock build | yes |
| StarCraft II | 97425 | 5.0.16.97425 | 675614 | 5561 | 199374 | 666457 | pass | pass | load + stock build | yes |
| StarCraft II | 97563 | 5.0.16.97563 | 675745 | 5561 | 199505 | 666588 | pass | pass | load + stock build | yes |
| StarCraft II | 97579 | 5.0.16.97579 | 675268 | 5561 | 199029 | 666111 | pass | pass | load + stock build | yes (fetched 2026-12-01) |
| StarCraft II | 98274 | 5.0.17.98274 | 675355 | 5561 | 199115 | 666198 | pass | pass | load + stock build | yes |
| StarCraft II | 98310 | 5.0.17.98310 | 675876 | 5561 | 199636 | 666719 | pass | pass | load + stock build | yes |
| StarCraft II | 98311 | 5.0.17.98311 | 675271 | 5561 | 199032 | 666114 | pass | pass | load + stock build | yes |
| StarCraft II | 98370 | 5.0.17.98370 | 675270 | 5561 | 199031 | 666113 | pass | pass | load + stock build | yes |
| StarCraft II | 98745 | 5.0.17.98745 | 676007 | 5561 | 199767 | 666850 | pass | pass | load + stock build | yes |
| Heroes of the Storm | 39153 | 15.0.39153 † | 452948 | 156 | 85339 | 452529 | pass | pass | load + stock build | yes |
| Heroes of the Storm | 39271 | 15.1.39271 † | 453009 | 158 | 85400 | 452590 | pass | – | – | yes |
| Heroes of the Storm | 39445 | 15.2.39445 † | 453136 | 158 | 85522 | 452717 | pass | – | – | yes |
| Heroes of the Storm | 39595 | 15.3.39595 † | 479762 | 186 | 89636 | 479343 | pass | – | – | yes |
| Heroes of the Storm | 39709 | 15.4.39709 † | 479823 | 186 | 89697 | 479404 | pass | – | – | yes |
| Heroes of the Storm | 39951 | 15.5.39951 † | 479885 | 186 | 89759 | 479466 | pass | – | – | yes |
| Heroes of the Storm | 39951 | 15.5.39951 † | 479885 | 186 | 89759 | 479466 | pass | – | – | yes |
| Heroes of the Storm | 39951 | 15.5.39951 † | 479885 | 186 | 89759 | 479466 | pass | – | – | yes |
| Heroes of the Storm | 40431 | 16.0.40431 † | 505238 | 200 | 93442 | 504817 | pass | – | – | yes |
| Heroes of the Storm | 40697 | 16.1.40697 † | 505299 | 200 | 93503 | 504878 | pass | – | – | yes |
| Heroes of the Storm | 40697 | 16.1.40697 † | 505299 | 200 | 93503 | 504878 | pass | – | – | yes |
| Heroes of the Storm | 41150 | 16.3.41150 † | 509712 | 214 | 94220 | 509291 | pass | – | – | yes |
| Heroes of the Storm | 41150 | 16.3.41150 † | 509712 | 214 | 94220 | 509291 | pass | – | – | yes |
| Heroes of the Storm | 41150 | 16.3.41150 † | 509712 | 214 | 94220 | 509291 | pass | – | – | yes |
| Heroes of the Storm | 41810 | 17.0.41810 † | 529572 | 200 | 97233 | 529151 | pass | – | – | yes |
| Heroes of the Storm | 42178 | 17.1.42178 † | 529633 | 200 | 97294 | 529212 | pass | – | – | yes |
| Heroes of the Storm | 42273 | 17.2.42273 † | 543147 | 214 | 99379 | 542726 | pass | – | – | yes |
| Heroes of the Storm | 42406 | 17.3.42406 † | 543208 | 214 | 99440 | 542787 | pass | – | – | yes |
| Heroes of the Storm | 42506 | 17.4.42506 † | 543269 | 214 | 99501 | 542848 | pass | – | – | yes |
| Heroes of the Storm | 42506 | 17.4.42506 † | 543269 | 214 | 99501 | 542848 | pass | – | – | yes |
| Heroes of the Storm | 42958 | 18.0.42958 † | 559649 | 228 | 102199 | 559232 | pass | – | – | yes |
| Heroes of the Storm | 42958 | 18.0.42958 † | 559649 | 228 | 102199 | 559232 | pass | – | – | yes |
| Heroes of the Storm | 43170 | 18.2.43170 † | 559710 | 228 | 102260 | 559293 | pass | – | – | yes |
| Heroes of the Storm | 43259 | 18.3.43259 † | 559771 | 228 | 102321 | 559354 | pass | – | – | yes |
| Heroes of the Storm | 43571 | 18.4.43571 † | 566450 | 256 | 103524 | 565908 | pass | – | – | yes |
| Heroes of the Storm | 43905 | 18.5.43905 † | 566511 | 256 | 103585 | 565969 | pass | – | – | yes |
| Heroes of the Storm | 43905 | 18.5.43905 † | 566511 | 256 | 103585 | 565969 | pass | – | – | yes |
| Heroes of the Storm | 44256 | 19.0.44256 † | 580443 | 242 | 105881 | 579901 | pass | – | – | yes |
| Heroes of the Storm | 44468 | 19.0.44468 † | 580504 | 242 | 105942 | 579962 | pass | – | – | yes |
| Heroes of the Storm | 44737 | 19.1.44737 † | 580565 | 242 | 106003 | 580023 | pass | – | – | yes |
| Heroes of the Storm | 44797 | 19.2.44797 † | 580626 | 242 | 106064 | 580084 | pass | – | – | yes |
| Heroes of the Storm | 44941 | 19.3.44941 † | 580687 | 242 | 106125 | 580145 | pass | – | – | yes |
| Heroes of the Storm | 45024 | 19.4.45024 † | 589209 | 256 | 107259 | 588667 | pass | – | – | yes |
| Heroes of the Storm | 45228 | 19.4.45228 † | 589270 | 256 | 107320 | 588728 | pass | – | – | yes |
| Heroes of the Storm | 45228 | 19.4.45228 † | 589270 | 256 | 107320 | 588728 | pass | – | – | yes |
| Heroes of the Storm | 46158 | 20.0.46158 † | 630286 | 270 | 115790 | 629744 | pass | – | – | yes |
| Heroes of the Storm | 46446 | 20.1.46446 † | 630347 | 270 | 115851 | 629805 | pass | – | – | yes |
| Heroes of the Storm | 46690 | 20.2.46690 † | 636501 | 255 | 117081 | 636164 | pass | – | – | yes |
| Heroes of the Storm | 46690 | 20.2.46690 † | 636501 | 255 | 117081 | 636164 | pass | – | – | yes |
| Heroes of the Storm | 46690 | 20.2.46690 † | 636501 | 255 | 117081 | 636164 | pass | – | – | yes |
| Heroes of the Storm | 46889 | 20.5.46889 † | 636548 | 255 | 117128 | 636211 | pass | – | – | yes |
| Heroes of the Storm | 46889 | 20.5.46889 † | 636548 | 255 | 117128 | 636211 | pass | – | – | yes |
| Heroes of the Storm | 47219 | 21.0.47219 † | 660967 | 353 | 121270 | 660636 | pass | – | – | yes |
| Heroes of the Storm | 47479 | 21.1.47479 † | 661014 | 353 | 121317 | 660683 | pass | – | – | yes |
| Heroes of the Storm | 47479 | 21.1.47479 † | 661028 | 353 | 121331 | 660697 | pass | – | – | yes |
| Heroes of the Storm | 48027 | 22.0.48027 † | 665612 | 427 | 122206 | 665183 | pass | – | – | yes |
| Heroes of the Storm | 48297 | 22.1.48297 † | 665668 | 427 | 122263 | 665239 | pass | – | – | yes |
| Heroes of the Storm | 48548 | 22.2.48548 † | 665729 | 427 | 122324 | 665300 | pass | – | – | yes |
| Heroes of the Storm | 48760 | 22.3.48760 † | 687232 | 426 | 126034 | 686803 | pass | – | – | yes |
| Heroes of the Storm | 49008 | 22.4.49008 † | 687360 | 426 | 126162 | 686931 | pass | – | – | yes |
| Heroes of the Storm | 49076 | 22.5.49076 † | 701663 | 440 | 127793 | 701234 | pass | pass | load + stock build | yes |
| Heroes of the Storm | 49278 | 22.6.49278 † | 701794 | 440 | 127924 | 701365 | pass | – | – | yes |
| Heroes of the Storm | 49278 | 22.6.49278 † | 701794 | 440 | 127924 | 701365 | pass | – | – | yes |
| Heroes of the Storm | 49747 | 23.0.49747 † | 722601 | 454 | 130564 | 722172 | pass | – | – | yes |
| Heroes of the Storm | 49907 | 23.1.49907 † | 722732 | 454 | 130695 | 722303 | pass | – | – | yes |
| Heroes of the Storm | 50286 | 23.2.50286 † | 722863 | 454 | 130826 | 722434 | pass | – | – | yes |
| Heroes of the Storm | 50441 | 23.3.50441 † | 733491 | 468 | 132244 | 733062 | pass | – | – | yes |
| Heroes of the Storm | 50441 | 23.3.50441 † | 733491 | 468 | 132244 | 733062 | pass | – | – | yes |
| Heroes of the Storm | 50950 | 23.5.50950 † | 733622 | 468 | 132375 | 733193 | pass | – | – | yes |
| Heroes of the Storm | 51375 | 24.1.51375 † | 736957 | 482 | 133476 | 736528 | pass | – | – | yes |
| Heroes of the Storm | 51609 | 24.1.51609 † | 737087 | 482 | 133606 | 736658 | pass | – | – | yes |
| Heroes of the Storm | 51779 | 24.1.51779 † | 737218 | 482 | 133737 | 736789 | pass | – | – | yes |
| Heroes of the Storm | 51923 | 24.2.51923 † | 737349 | 482 | 133868 | 736920 | pass | – | – | yes |
| Heroes of the Storm | 52008 | 24.3.52008 † | 737480 | 482 | 133999 | 737051 | pass | – | – | yes |
| Heroes of the Storm | 52124 | 24.4.52124 † | 746305 | 506 | 135298 | 745876 | pass | – | – | yes |
| Heroes of the Storm | 52351 | 24.5.52351 † | 746436 | 506 | 135429 | 746007 | pass | – | – | yes |
| Heroes of the Storm | 52647 | 24.6.52647 † | 746567 | 506 | 135560 | 746138 | pass | – | – | yes |
| Heroes of the Storm | 52860 | 2.25.0.52860 † | 828005 | 548 | 148013 | 827576 | pass | – | – | yes |
| Heroes of the Storm | 52986 | 2.25.1.52986 † | 828133 | 548 | 148141 | 827704 | pass | – | – | yes |
| Heroes of the Storm | 52986 | 2.25.1.52986 † | 828136 | 548 | 148144 | 827707 | pass | – | – | yes |
| Heroes of the Storm | 53275 | 2.25.3.53275 † | 828267 | 548 | 148275 | 827838 | pass | – | – | yes |
| Heroes of the Storm | 53548 | 2.25.4.53548 † | 855845 | 562 | 151523 | 855416 | pass | – | – | yes |
| Heroes of the Storm | 53965 | 2.25.5.53965 † | 855974 | 562 | 151652 | 855545 | pass | – | – | yes |
| Heroes of the Storm | 54339 | 2.26.0.54339 † | 848378 | 662 | 152555 | 847949 | pass | – | – | yes |
| Heroes of the Storm | 54968 | 2.26.1.54968 † | 848509 | 662 | 152686 | 848080 | pass | – | – | yes |
| Heroes of the Storm | 55010 | 2.26.2.55010 † | 848640 | 662 | 152817 | 848211 | pass | – | – | yes |
| Heroes of the Storm | 55288 | 2.26.3.55288 † | 863604 | 676 | 155272 | 863175 | pass | – | – | yes |
| Heroes of the Storm | 55844 | 2.26.4.55844 † | 863736 | 676 | 155404 | 863307 | pass | – | – | yes |
| Heroes of the Storm | 56175 | 2.27.0.56175 † | 886935 | 701 | 158426 | 886502 | pass | – | – | yes |
| Heroes of the Storm | 56361 | 2.27.1.56361 † | 887066 | 701 | 158557 | 886633 | pass | – | – | yes |
| Heroes of the Storm | 56705 | 2.27.2.56705 † | 887197 | 701 | 158688 | 886764 | pass | – | – | yes |
| Heroes of the Storm | 57062 | 2.27.3.57062 † | 923170 | 715 | 163084 | 922737 | pass | – | – | yes |
| Heroes of the Storm | 57286 | 2.27.4.57286 † | 923301 | 715 | 163215 | 922868 | pass | – | – | yes |
| Heroes of the Storm | 57589 | 2.27.5.57589 † | 923432 | 715 | 163346 | 922999 | pass | – | – | yes |
| Heroes of the Storm | 57797 | 2.28.0.57797 † | 946029 | 1091 | 167832 | 945594 | pass | – | – | yes |
| Heroes of the Storm | 58209 | 2.28.1.58209 † | 946160 | 1091 | 167963 | 945725 | pass | – | – | yes |
| Heroes of the Storm | 58482 | 2.28.2.58482 † | 946291 | 1091 | 168094 | 945856 | pass | – | – | yes |
| Heroes of the Storm | 58623 | 2.28.3.58623 † | 958795 | 1105 | 170682 | 958360 | pass | – | – | yes |
| Heroes of the Storm | 58795 | 2.28.4.58795 † | 958926 | 1105 | 170813 | 958491 | pass | – | – | yes |
| Heroes of the Storm | 59239 | 2.28.5.59239 † | 959057 | 1105 | 170944 | 958622 | pass | – | – | yes |
| Heroes of the Storm | 59657 | 2.29.0.59657 † | 978697 | 1179 | 175134 | 978262 | pass | – | – | yes |
| Heroes of the Storm | 59799 | 2.29.1.59799 † | 978829 | 1179 | 175266 | 978394 | pass | – | – | yes |
| Heroes of the Storm | 59988 | 2.29.2.59988 | 978962 | 1179 | 175407 | 978527 | pass | – | – | yes |
| Heroes of the Storm | 60399 | 2.29.3.60399 † | 992588 | 1207 | 178018 | 992151 | pass | – | – | yes |
| Heroes of the Storm | 60522 | 2.29.4.60522 † | 992540 | 1207 | 177970 | 992103 | pass | – | – | yes |
| Heroes of the Storm | 60632 | 2.29.5.60632 † | 992671 | 1207 | 178101 | 992234 | pass | – | – | yes |
| Heroes of the Storm | 60821 | 2.29.6.60821 | 992802 | 1207 | 178232 | 992365 | pass | – | – | yes |
| Heroes of the Storm | 61129 | 2.29.7.61129 † | 1019772 | 1232 | 182162 | 1019335 | pass | – | – | yes |
| Heroes of the Storm | 61361 | 2.29.8.61361 † | 1019927 | 1232 | 182317 | 1019490 | pass | – | – | yes |
| Heroes of the Storm | 61552 | 2.29.9.61552 † | 1020061 | 1232 | 182448 | 1019624 | pass | – | – | yes |
| Heroes of the Storm | 61952 | 2.30.0.61952 † | 1029346 | 1260 | 183341 | 1028903 | pass | – | – | yes |
| Heroes of the Storm | 62119 | 2.30.1.62119 † | 1029477 | 1260 | 183472 | 1029034 | pass | pass | load + stock build | yes |
| Heroes of the Storm | 62212 | 2.30.2.62212 | 1029608 | 1260 | 183603 | 1029165 | pass | – | – | yes |
| Heroes of the Storm | 62424 | 2.30.3.62424 | 1029739 | 1260 | 183734 | 1029296 | pass | – | – | yes |
| Heroes of the Storm | 62833 | 2.30.4.62833 † | 1033932 | 1263 | 184711 | 1033489 | pass | – | – | yes |
| Heroes of the Storm | 63070 | 2.30.5.63070 | 1034053 | 1263 | 184832 | 1033610 | pass | – | – | yes |
| Heroes of the Storm | 63402 | 2.30.6.63402 | 1034195 | 1263 | 184974 | 1033752 | pass | – | – | yes |
| Heroes of the Storm | 63507 | 2.31.0.63507 † | 1045239 | 1321 | 187146 | 1044796 | pass | – | – | yes |
| Heroes of the Storm | 63635 | 2.31.1.63635 | 1045370 | 1321 | 187277 | 1044927 | pass | – | – | yes |
| Heroes of the Storm | 64100 | 2.31.2.64100 † | 1045511 | 1321 | 187418 | 1045068 | pass | – | – | yes |
| Heroes of the Storm | 64129 | 2.31.3.64129 † | 1045642 | 1321 | 187549 | 1045199 | pass | – | – | yes |
| Heroes of the Storm | 64455 | 2.32.0.64455 | 1069911 | 1335 | 190443 | 1069468 | pass | – | – | yes |
| Heroes of the Storm | 64657 | 2.32.1.64657 | 1070042 | 1335 | 190574 | 1069599 | pass | – | – | yes |
| Heroes of the Storm | 64863 | 2.32.2.64863 † | 1070194 | 1335 | 190726 | 1069751 | pass | – | – | yes |
| Heroes of the Storm | 65006 | 2.32.3.65006 † | 1070325 | 1335 | 190857 | 1069882 | pass | – | – | yes |
| Heroes of the Storm | 65285 | 2.33.0.65285 † | 1074018 | 1335 | 192332 | 1073575 | pass | – | – | yes |
| Heroes of the Storm | 65617 | 2.33.1.65617 | 1074155 | 1335 | 192469 | 1073712 | pass | – | – | yes |
| Heroes of the Storm | 65751 | 2.34.0.65751 † | 1110812 | 1377 | 198147 | 1110369 | pass | – | – | yes |
| Heroes of the Storm | 65846 | 2.34.1.65846 | 1110946 | 1377 | 198278 | 1110503 | pass | – | – | yes |
| Heroes of the Storm | 65943 | 2.34.2.65943 | 1111093 | 1377 | 198425 | 1110650 | pass | – | – | yes |
| Heroes of the Storm | 66182 | 2.34.3.66182 | 1111224 | 1377 | 198556 | 1110781 | pass | – | – | yes |
| Heroes of the Storm | 66488 | 2.35.0.66488 † | 1123131 | 1377 | 200546 | 1122688 | pass | – | – | yes |
| Heroes of the Storm | 66810 | 2.35.1.66810 † | 1123262 | 1377 | 200677 | 1122819 | pass | – | – | yes |
| Heroes of the Storm | 66946 | 2.35.2.66946 † | 1123393 | 1377 | 200808 | 1122950 | pass | – | – | yes |
| Heroes of the Storm | 67143 | 2.36.0.67143 | 1143842 | 1391 | 203509 | 1143399 | pass | – | – | yes |
| Heroes of the Storm | 67462 | 2.36.1.67462 | 1143973 | 1391 | 203640 | 1143530 | pass | – | – | yes |
| Heroes of the Storm | 67621 | 2.36.2.67621 | 1144104 | 1391 | 203771 | 1143661 | pass | – | – | yes |
| Heroes of the Storm | 67985 | 2.37.0.67985 | 1162072 | 1402 | 205992 | 1161629 | pass | – | – | yes |
| Heroes of the Storm | 68509 | 2.37.1.68509 † | 1162201 | 1402 | 206121 | 1161758 | pass | – | – | yes |
| Heroes of the Storm | 68740 | 2.38.0.68740 † | 1172258 | 1402 | 208103 | 1171815 | pass | – | – | yes |
| Heroes of the Storm | 68778 | 2.38.1.68778 † | 1172389 | 1402 | 208234 | 1171946 | pass | – | – | yes |
| Heroes of the Storm | 69185 | 2.38.2.69185 † | 1172520 | 1402 | 208365 | 1172077 | pass | – | – | yes |
| Heroes of the Storm | 69264 | 2.38.3.69264 † | 1172651 | 1402 | 208496 | 1172208 | pass | – | – | yes |
| Heroes of the Storm | 69350 | 2.39.0.69350 † | 1190193 | 1416 | 211001 | 1189750 | pass | – | – | yes |
| Heroes of the Storm | 69790 | 2.39.1.69790 † | 1190325 | 1416 | 211133 | 1189882 | pass | – | – | yes |
| Heroes of the Storm | 69823 | 2.39.2.69823 | 1190455 | 1416 | 211263 | 1190012 | pass | – | – | yes |
| Heroes of the Storm | 70200 | 2.40.0.70200 | 1205469 | 1430 | 213552 | 1205028 | pass | – | – | yes |
| Heroes of the Storm | 70616 | 2.40.1.70616 | 1205605 | 1430 | 213682 | 1205164 | pass | – | – | yes |
| Heroes of the Storm | 70920 | 2.41.0.70920 † | 1221146 | 1430 | 216213 | 1220705 | pass | – | – | yes |
| Heroes of the Storm | 71040 | 2.41.1.71040 † | 1221276 | 1430 | 216343 | 1220835 | pass | – | – | yes |
| Heroes of the Storm | 71138 | 2.41.2.71138 † | 1221406 | 1430 | 216473 | 1220965 | pass | – | – | yes |
| Heroes of the Storm | 71449 | 2.42.0.71449 † | 1236881 | 1444 | 218269 | 1236440 | pass | – | – | yes |
| Heroes of the Storm | 71652 | 2.42.1.71652 † | 1237011 | 1444 | 218399 | 1236570 | pass | – | – | yes |
| Heroes of the Storm | 71931 | 2.42.2.71931 † | 1235316 | 1444 | 216704 | 1234875 | pass | – | – | yes |
| Heroes of the Storm | 72191 | 2.43.0.72191 † | 1239894 | 1444 | 217685 | 1239451 | pass | – | – | yes |
| Heroes of the Storm | 72307 | 2.43.1.72307 † | 1240025 | 1444 | 217816 | 1239582 | pass | – | – | yes |
| Heroes of the Storm | 72481 | 2.43.2.72481 † | 1240155 | 1444 | 217946 | 1239712 | pass | – | – | yes |
| Heroes of the Storm | 72649 | 2.43.3.72649 † | 1240285 | 1444 | 218076 | 1239842 | pass | – | – | yes |
| Heroes of the Storm | 73016 | 2.44.0.73016 † | 1079201 | 1444 | 205534 | 1078758 | pass | – | – | yes |
| Heroes of the Storm | 73493 | 2.44.1.73493 | 1079331 | 1444 | 205664 | 1078888 | pass | – | – | yes |
| Heroes of the Storm | 73662 | 2.45.0.73662 | 1093138 | 1458 | 209479 | 1092695 | pass | – | – | yes |
| Heroes of the Storm | 74238 | 2.45.1.74238 | 1093268 | 1458 | 209609 | 1092825 | pass | – | – | yes |
| Heroes of the Storm | 74739 | 2.46.0.74739 † | 1102619 | 1458 | 211282 | 1102176 | pass | pass | load + stock build | yes |
| Heroes of the Storm | 75132 | 2.46.1.75132 | 1102751 | 1458 | 211414 | 1102308 | pass | – | – | yes |
| Heroes of the Storm | 75589 | 2.47.0.75589 † | 1109509 | 1472 | 212660 | 1109066 | pass | – | – | yes |
| Heroes of the Storm | 75792 | 2.47.1.75792 † | 1109639 | 1472 | 212790 | 1109196 | pass | – | – | yes |
| Heroes of the Storm | 76003 | 2.47.2.76003 † | 1109769 | 1472 | 212920 | 1109326 | pass | – | – | yes |
| Heroes of the Storm | 76124 | 2.47.3.76124 | 1109899 | 1472 | 213050 | 1109456 | pass | – | – | yes |
| Heroes of the Storm | 76268 | 2.48.0.76268 † | 1110649 | 1472 | 213774 | 1110206 | pass | – | – | yes |
| Heroes of the Storm | 76389 | 2.48.0.76389 † | 1110778 | 1472 | 213903 | 1110335 | pass | – | – | yes |
| Heroes of the Storm | 76437 | 2.48.1.76437 † | 1110907 | 1472 | 214032 | 1110464 | pass | – | – | yes |
| Heroes of the Storm | 76517 | 2.48.1.76517 † | 1111036 | 1472 | 214161 | 1110593 | pass | – | – | yes |
| Heroes of the Storm | 76781 | 2.48.2.76781 † | 1111202 | 1472 | 214324 | 1110759 | pass | – | – | yes |
| Heroes of the Storm | 76893 | 2.48.2.76893 † | 1111335 | 1472 | 214457 | 1110892 | pass | – | – | yes |
| Heroes of the Storm | 77205 | 2.48.3.77205 † | 1111464 | 1472 | 214586 | 1111021 | pass | – | – | yes |
| Heroes of the Storm | 77406 | 2.48.4.77406 † | 1111593 | 1472 | 214715 | 1111150 | pass | – | – | yes |
| Heroes of the Storm | 77525 | 2.49.0.77525 † | 1127180 | 1486 | 217256 | 1126737 | pass | – | – | yes |
| Heroes of the Storm | 77548 | 2.49.0.77548 † | 1127309 | 1486 | 217385 | 1126866 | pass | – | – | yes |
| Heroes of the Storm | 77692 | 2.49.1.77692 † | 1127443 | 1486 | 217518 | 1127000 | pass | – | – | yes |
| Heroes of the Storm | 77981 | 2.49.2.77981 † | 1127572 | 1486 | 217647 | 1127129 | pass | – | – | yes |
| Heroes of the Storm | 78256 | 2.49.3.78256 † | 1127701 | 1486 | 217776 | 1127258 | pass | – | – | yes |
| Heroes of the Storm | 78679 | 2.49.4.78679 † | 1127830 | 1486 | 217905 | 1127387 | pass | – | – | yes |
| Heroes of the Storm | 78725 | 2.49.4.78725 † | 1127959 | 1486 | 218034 | 1127516 | pass | – | – | yes |
| Heroes of the Storm | 79033 | 2.50.0.79033 † | 1133991 | 1486 | 219359 | 1133548 | pass | – | – | yes |
| Heroes of the Storm | 79155 | 2.50.0.79155 † | 1134243 | 1486 | 219509 | 1133800 | pass | – | – | yes |
| Heroes of the Storm | 79515 | 2.50.1.79515 † | 1134385 | 1486 | 219650 | 1133942 | pass | – | – | yes |
| Heroes of the Storm | 79999 | 2.50.2.79999 † | 1134514 | 1486 | 219779 | 1134071 | pass | – | – | yes |
| Heroes of the Storm | 80046 | 2.50.2.80046 † | 1134643 | 1486 | 219908 | 1134200 | pass | – | – | yes |
| Heroes of the Storm | 80333 | 2.51.0.80333 † | 1142032 | 1514 | 221724 | 1141589 | pass | – | – | yes |
| Heroes of the Storm | 80702 | 2.51.1.80702 † | 1142134 | 1500 | 221851 | 1141691 | pass | – | – | yes |
| Heroes of the Storm | 81376 | 2.51.2.81376 † | 1142268 | 1500 | 221985 | 1141825 | pass | – | – | yes |
| Heroes of the Storm | 81700 | 2.52.0.81700 † | 1143021 | 1514 | 222606 | 1142578 | pass | – | – | yes |
| Heroes of the Storm | 82169 | 2.52.1.82169 † | 1143137 | 1514 | 222722 | 1142694 | pass | – | – | yes |
| Heroes of the Storm | 82624 | 2.52.2.82624 † | 1143266 | 1514 | 222851 | 1142823 | pass | – | – | yes |
| Heroes of the Storm | 83004 | 2.53.0.83004 | 1148979 | 1514 | 223761 | 1148536 | pass | pass | load + stock build | yes |
| Heroes of the Storm | 83086 | 2.53.0.83086 † | 1149152 | 1514 | 223934 | 1148709 | pass | – | – | yes |
| Heroes of the Storm | 83632 | 2.53.1.83632 † | 1149281 | 1514 | 224063 | 1148838 | pass | – | – | yes |
| Heroes of the Storm | 83716 | 2.53.1.83716 † | 1149410 | 1514 | 224192 | 1148967 | pass | – | – | yes |
| Heroes of the Storm | 84200 | 2.53.2.84200 † | 1149542 | 1514 | 224324 | 1149099 | pass | – | – | yes |
| Heroes of the Storm | 84249 | 2.53.2.84249 † | 1149671 | 1514 | 224453 | 1149228 | pass | – | – | yes |
| Heroes of the Storm | 85027 | 2.54.0.85027 † | 1198147 | 1514 | 227903 | 1197704 | pass | – | – | yes |
| Heroes of the Storm | 85267 |  | 1198276 | 1514 | 228032 | 1197833 | pass | – | – | yes |
| Heroes of the Storm | 85311 | 2.54.2.85311 † | 1198405 | 1514 | 228161 | 1197962 | pass | – | – | yes |
| Heroes of the Storm | 85551 | 2.54.2.85551 † | 1198534 | 1514 | 228290 | 1198091 | pass | – | – | yes |
| Heroes of the Storm | 85576 | 2.54.2.85576 † | 1198663 | 1514 | 228419 | 1198220 | pass | – | – | yes |
| Heroes of the Storm | 85894 | 2.54.3.85894 † | 1198796 | 1514 | 228552 | 1198353 | pass | – | – | yes |
| Heroes of the Storm | 86223 | 2.54.4.86223 † | 1198925 | 1514 | 228681 | 1198482 | pass | – | – | yes |
| Heroes of the Storm | 86813 | 2.55.0.86813 | 1199386 | 1514 | 229116 | 1198943 | pass | pass | load + stock build | no; [copy](https://dist.sc2arcade.com/projects/whiteoutlib@mndx/hots/data/1d/c1/1dc1c0ac8601ed51d7b2962fd705bda9) |
| Heroes of the Storm | 86938 | 2.55.0.86938 † | 1199360 | 1514 | 229090 | 1198917 | pass | – | – | yes |
| Heroes of the Storm | 87306 | 2.55.1.87306 † | 1199489 | 1514 | 229219 | 1199046 | pass | – | – | yes |
| Heroes of the Storm | 87774 | 2.55.2.87774 † | 1199619 | 1514 | 229348 | 1199175 | pass | – | – | yes |
| Heroes of the Storm | 87990 | 2.55.2.87990 † | 1199749 | 1514 | 229478 | 1199305 | pass | – | – | yes |
| Heroes of the Storm | 88122 | 2.55.2.88122 † | 1199879 | 1514 | 229607 | 1199435 | pass | – | – | yes |
| Heroes of the Storm | 88481 | 2.55.3.88481 † | 1200008 | 1514 | 229736 | 1199564 | pass | – | – | yes |
| Heroes of the Storm | 88936 | 2.55.3.88936 † | 1200138 | 1514 | 229866 | 1199694 | pass | pass | load | yes |
| Heroes of the Storm | 89566 | 2.55.3.89566 | 1200267 | 1514 | 229995 | 1199823 | pass | pass | load | yes |
| Heroes of the Storm | 89754 | 2.55.3.89754 | 1200396 | 1514 | 230124 | 1199952 | pass | pass | load | yes |

† version matched by build number only. Rows are distinct roots (by CKey); several products or versions can share one root.
