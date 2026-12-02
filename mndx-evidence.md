# MNDX roots: historic test matrix

Evidence for [mndx-root.md](mndx-root.md) and [mar-database.md](mar-database.md): every MNDX root that could still be obtained, checked by two independent readers and by the stock marisa-trie library.

## Availability

Build configurations examined: 115 from a local CDN mirror plus the public CDN. Roots obtained: 81 build configurations (81 distinct product / build pairs tested below). Not obtainable: 27 configurations whose encoding table is no longer served (s2 4.5.1.67344–4.11.4.78285 (26), s2 5.0.11.90779), 7 whose root is held only in archives not present locally, every SC2 build configuration before 4.5 and almost all Heroes of the Storm configurations (no longer on the CDN). Older layouts (header version 0 / 1, other configuration words) are therefore covered by synthetic fixtures only (`scripts/mar_fixture_gen.py`).

## Summary

| Check | Roots passing |
|---|---|
| Independent reader: parse, MAR invariants, byte-exact MAR round trip, every package / file / full name looks up to its own id | 81 / 81 |
| Spec-only readers (`mar_stream.py`, `mar_index_check.py`, `mar_ref.py`: byte-exact stream, rank / select rebuild, the client's lookup on every key) | 81 / 81 run |
| Stock marisa-trie 1.4.2 loads every MAR, ids and restored keys agree for every key, byte round trip (`mar_marisa_check.py`) | 81 / 81 run |
| Stock marisa-trie default build from the key lists equals the stored MARs (differences only in unused padding bits) | 79 / 81 run |

Not equal to the stock build: hero 89566, hero 89754. In both only MAR2 differs: the built trie has the same length, and 10 bytes differ in the first two levels' label and link arrays, where the stored and built bytes are the same labels in a different order (a different order among siblings). Which builder rule causes it is not known. The stored tries still load in marisa-trie, and every key id and restored key agrees.

Products and build ranges: hero 83004–89754 (3), herot 86813–86813 (1), s2 76052–98745 (38), s2c 95033–98370 (25), s2t 80948–98274 (14).
Header (version, format): (2, 2) × 81. MAR configuration words (MAR0, MAR1, MAR2): ('0x21001', '0x21001', '0x21005') × 81; MAR2 always has 4 nested tries (5 levels).

## Per build

| Product | Build | Version | Records | Packages | Files (MAR1) | Full names (MAR2) | Independent reader | Spec readers | marisa |
|---|---|---|---|---|---|---|---|---|---|
| hero | 83004 | 2.53.0.83004 | 1148979 | 1514 | 223761 | 1148536 | pass | pass | load + stock build |
| hero | 89566 | 2.55.3.89566 | 1200267 | 1514 | 229995 | 1199823 | pass | pass | load |
| hero | 89754 | 2.55.3.89754 | 1200396 | 1514 | 230124 | 1199952 | pass | pass | load |
| herot | 86813 | 2.55.0.86813 | 1199386 | 1514 | 229116 | 1198943 | pass | pass | load + stock build |
| s2 | 76052 | 4.10.2.76052 | 650739 | 4742 | 188259 | 641583 | pass | pass | load + stock build |
| s2 | 79998 | 4.12.0.79998 | 661436 | 5330 | 191811 | 652280 | pass | pass | load + stock build |
| s2 | 80188 | 4.12.1.80188 | 661436 | 5330 | 191811 | 652280 | pass | pass | load + stock build |
| s2 | 80949 | 5.0.0.80949 | 671529 | 5558 | 195341 | 662372 | pass | pass | load + stock build |
| s2 | 81009 | 5.0.1.81009 | 671676 | 5558 | 195488 | 662519 | pass | pass | load + stock build |
| s2 | 81102 | 5.0.2.81102 | 671816 | 5558 | 195619 | 662659 | pass | pass | load + stock build |
| s2 | 81433 | 5.0.3.81433 | 672317 | 5561 | 196082 | 663160 | pass | pass | load + stock build |
| s2 | 82457 | 5.0.4.82457 | 672452 | 5561 | 196217 | 663295 | pass | pass | load + stock build |
| s2 | 82893 | 5.0.5.82893 | 672583 | 5561 | 196348 | 663426 | pass | pass | load + stock build |
| s2 | 83830 | 5.0.6.83830 | 672717 | 5561 | 196482 | 663560 | pass | pass | load + stock build |
| s2 | 84643 | 5.0.7.84643 | 672851 | 5561 | 196616 | 663694 | pass | pass | load + stock build |
| s2 | 86383 | 5.0.8.86383 | 672982 | 5561 | 196747 | 663825 | pass | pass | load + stock build |
| s2 | 87702 | 5.0.9.87702 | 673113 | 5561 | 196878 | 663956 | pass | pass | load + stock build |
| s2 | 88500 | 5.0.10.88500 | 673246 | 5561 | 197011 | 664089 | pass | pass | load + stock build |
| s2 | 89165 | 5.0.10.89165 | 673377 | 5561 | 197142 | 664220 | pass | pass | load + stock build |
| s2 | 89634 | 5.0.11.89634 | 673508 | 5561 | 197273 | 664351 | pass | pass | load + stock build |
| s2 | 89720 | 5.0.11.89720 | 673639 | 5561 | 197404 | 664482 | pass | pass | load + stock build |
| s2 | 90136 | 5.0.11.90136 | 673770 | 5561 | 197535 | 664613 | pass | pass | load + stock build |
| s2 | 90870 | 5.0.11.90870 | 674033 | 5561 | 197798 | 664876 | pass | pass | load + stock build |
| s2 | 91115 | 5.0.12.91115 | 674164 | 5561 | 197929 | 665007 | pass | pass | load + stock build |
| s2 | 92138 | 5.0.13.92138 | 674426 | 5561 | 198191 | 665269 | pass | pass | load + stock build |
| s2 | 92174 | 5.0.13.92174 | 674557 | 5561 | 198322 | 665400 | pass | pass | load + stock build |
| s2 | 92440 | 5.0.13.92440 | 674688 | 5561 | 198453 | 665531 | pass | pass | load + stock build |
| s2 | 93272 | 5.0.14.93272 | 674557 | 5561 | 198322 | 665400 | pass | pass | load + stock build |
| s2 | 93333 | 5.0.14.93333 | 674688 | 5561 | 198453 | 665531 | pass | pass | load + stock build |
| s2 | 94137 | 5.0.14.94137 | 674819 | 5561 | 198584 | 665662 | pass | pass | load + stock build |
| s2 | 95197 | 5.0.15.95197 | 674950 | 5561 | 198715 | 665793 | pass | pass | load + stock build |
| s2 | 95248 | 5.0.15.95248 | 674950 | 5561 | 198715 | 665793 | pass | pass | load + stock build |
| s2 | 95299 | 5.0.15.95299 | 675081 | 5561 | 198846 | 665924 | pass | pass | load + stock build |
| s2 | 95841 |  | 675217 | 5561 | 198977 | 666060 | pass | pass | load + stock build |
| s2 | 96592 |  | 675350 | 5561 | 199110 | 666193 | pass | pass | load + stock build |
| s2 | 96826 |  | 675352 | 5561 | 199112 | 666195 | pass | pass | load + stock build |
| s2 | 96883 |  | 675352 | 5561 | 199112 | 666195 | pass | pass | load + stock build |
| s2 | 97364 |  | 675483 | 5561 | 199243 | 666326 | pass | pass | load + stock build |
| s2 | 97425 |  | 675614 | 5561 | 199374 | 666457 | pass | pass | load + stock build |
| s2 | 97563 |  | 675745 | 5561 | 199505 | 666588 | pass | pass | load + stock build |
| s2 | 98310 |  | 675876 | 5561 | 199636 | 666719 | pass | pass | load + stock build |
| s2 | 98745 |  | 676007 | 5561 | 199767 | 666850 | pass | pass | load + stock build |
| s2c | 95033 |  | 674817 | 5561 | 198582 | 665660 | pass | pass | load + stock build |
| s2c | 95133 |  | 674817 | 5561 | 198582 | 665660 | pass | pass | load + stock build |
| s2c | 95143 |  | 674948 | 5561 | 198713 | 665791 | pass | pass | load + stock build |
| s2c | 95198 |  | 674948 | 5561 | 198713 | 665791 | pass | pass | load + stock build |
| s2c | 95256 |  | 674948 | 5561 | 198713 | 665791 | pass | pass | load + stock build |
| s2c | 95276 |  | 675079 | 5561 | 198844 | 665922 | pass | pass | load + stock build |
| s2c | 95323 |  | 675079 | 5561 | 198844 | 665922 | pass | pass | load + stock build |
| s2c | 95354 |  | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build |
| s2c | 95372 |  | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build |
| s2c | 95385 |  | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build |
| s2c | 95398 |  | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build |
| s2c | 95405 |  | 675210 | 5561 | 198975 | 666053 | pass | pass | load + stock build |
| s2c | 95435 |  | 675215 | 5561 | 198975 | 666058 | pass | pass | load + stock build |
| s2c | 95556 |  | 675215 | 5561 | 198975 | 666058 | pass | pass | load + stock build |
| s2c | 95621 |  | 675219 | 5561 | 198979 | 666062 | pass | pass | load + stock build |
| s2c | 95687 |  | 675221 | 5561 | 198981 | 666064 | pass | pass | load + stock build |
| s2c | 95740 |  | 675223 | 5561 | 198983 | 666066 | pass | pass | load + stock build |
| s2c | 96163 |  | 675235 | 5561 | 198995 | 666078 | pass | pass | load + stock build |
| s2c | 96238 |  | 675237 | 5561 | 199002 | 666080 | pass | pass | load + stock build |
| s2c | 96314 |  | 675250 | 5561 | 199011 | 666093 | pass | pass | load + stock build |
| s2c | 96516 |  | 675252 | 5561 | 199013 | 666095 | pass | pass | load + stock build |
| s2c | 96921 |  | 675259 | 5561 | 199019 | 666102 | pass | pass | load + stock build |
| s2c | 97579 |  | 675268 | 5561 | 199029 | 666111 | pass | pass | load + stock build |
| s2c | 98311 |  | 675271 | 5561 | 199032 | 666114 | pass | pass | load + stock build |
| s2c | 98370 |  | 675270 | 5561 | 199031 | 666113 | pass | pass | load + stock build |
| s2t | 80948 | 5.0.0.80948 | 671532 | 5558 | 195344 | 662375 | pass | pass | load + stock build |
| s2t | 87485 | 5.0.9.87485 | 673116 | 5561 | 196881 | 663959 | pass | pass | load + stock build |
| s2t | 89391 | 5.0.11.89391 | 673511 | 5561 | 197276 | 664354 | pass | pass | load + stock build |
| s2t | 90712 | 5.0.11.90712 | 673905 | 5561 | 197670 | 664748 | pass | pass | load + stock build |
| s2t | 91046 | 5.0.12.91046 | 674167 | 5561 | 197932 | 665010 | pass | pass | load + stock build |
| s2t | 91959 | 5.0.13.91959 | 674298 | 5561 | 198063 | 665141 | pass | pass | load + stock build |
| s2t | 93053 | 5.0.14.93053 | 674429 | 5561 | 198194 | 665272 | pass | pass | load + stock build |
| s2t | 93139 | 5.0.14.93139 | 674560 | 5561 | 198325 | 665403 | pass | pass | load + stock build |
| s2t | 94342 | 5.0.15.94342 | 674822 | 5561 | 198587 | 665665 | pass | pass | load + stock build |
| s2t | 95122 | 5.0.15.95122 | 674822 | 5561 | 198587 | 665665 | pass | pass | load + stock build |
| s2t | 95162 | 5.0.15.95162 | 674953 | 5561 | 198718 | 665796 | pass | pass | load + stock build |
| s2t | 97172 |  | 675093 | 5561 | 198853 | 665936 | pass | pass | load + stock build |
| s2t | 97337 |  | 675224 | 5561 | 198984 | 666067 | pass | pass | load + stock build |
| s2t | 98274 |  | 675355 | 5561 | 199115 | 666198 | pass | pass | load + stock build |

`–` = not run yet for that build.
