#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""SC2 ClientAPI poller -- query the read-only game-state HTTP feed.

Polls the SC2 Client API (CivetWeb JSON server, default http://127.0.0.1:6119/).
Endpoints: /game (match state), /ui (active screens).
Enable in SC2 via Battle.net launcher -> Options -> Game Settings -> SC2 ->
Additional Command Line Arguments -> add: -clientapi 6119
Spec: clientapi-http-server.md
"""
from __future__ import annotations

import argparse
import json
import sys
import time
import urllib.error
import urllib.request

DEFAULT_HOST = "127.0.0.1"
DEFAULT_PORT = 6119
CONNECT_TIMEOUT_S = 2.0

KNOWN_SCREENS = [
    "ScreenBackgroundSC2",
    "ScreenNewUser",
    "ScreenSingle",
    "ScreenLobby",
    "ScreenNetworkLobby",
    "ScreenMulti",
    "ScreenNetwork",
    "ScreenReplay",
    "ScreenCreditsSC2",
    "ScreenCoopCampaign",
    "ScreenLoading",
    "ScreenLoginUnified",
    "ScreenHome",
    "ScreenNavigationSC2",
    "ScreenForegroundSC2",
    "ScreenMovie",
    "ScreenMultiplayer",
    "ScreenCollection",
    "ScreenScore",
    "ScreenBattleLobby",
    "ScreenClubProfile",
    "ScreenBattleMapProfile",
    "ScreenUserProfile",
    "ScreenCustom",
    "ScreenCustomFeatured",
    "ScreenMapToMapTransition",
]


def _base_url(args) -> str:
    return f"http://{args.host}:{args.port}"


def _fetch(url: str) -> dict | None:
    try:
        with urllib.request.urlopen(url, timeout=CONNECT_TIMEOUT_S) as resp:
            return json.loads(resp.read().decode("utf-8"))
    except urllib.error.URLError as e:
        print(f"[ERR] Cannot connect to {url}: {e.reason}")
        return None
    except json.JSONDecodeError as e:
        print(f"[ERR] Invalid JSON from {url}: {e}")
        return None


def _fetch_game(base: str) -> dict | None:
    return _fetch(f"{base}/game")


def _fetch_ui(base: str) -> dict | None:
    return _fetch(f"{base}/ui")


def _strip_screen_path(name: str) -> str:
    """ScreenHome/ScreenHome -> ScreenHome"""
    if "/" in name:
        return name.split("/")[0]
    return name


def _print_game(data: dict) -> None:
    is_replay = data.get("isReplay", False)
    display_time = data.get("displayTime", 0.0)
    players = data.get("players", [])

    mins = int(display_time) // 60
    secs = int(display_time) % 60

    print(f"  isReplay    : {is_replay}")
    print(f"  displayTime : {display_time:.1f}s ({mins}:{secs:02d})")
    print(f"  players     : {len(players)}")
    for p in players:
        pid = p.get("id", "?")
        name = p.get("name", "?")
        ptype = p.get("type", "?")
        race = p.get("race", "?")
        result = p.get("result", "?")
        print(f"    [{pid}] {name}  type={ptype}  race={race}  result={result}")


def _print_ui(data: dict) -> None:
    screens = data.get("activeScreens", [])
    short = [_strip_screen_path(s) for s in screens]
    print(f"  activeScreens : {len(screens)}")
    for s in short:
        print(f"    - {s}")


# -- subcommands --------------------------------------------------------

def cmd_status(args) -> int:
    base = _base_url(args)
    print(f"=== SC2 ClientAPI Status ({base}) ===")

    game = _fetch_game(base)
    if game is None:
        print("[ERR] SC2 ClientAPI not reachable. Is SC2 running with -clientapi?")
        return 1

    if args.json:
        ui = _fetch_ui(base)
        print(json.dumps({"game": game, "ui": ui}, indent=2))
        return 0

    print("--- /game ---")
    _print_game(game)

    ui = _fetch_ui(base)
    if ui is not None:
        print("--- /ui ---")
        _print_ui(ui)
    return 0


def cmd_game(args) -> int:
    base = _base_url(args)
    data = _fetch_game(base)
    if data is None:
        return 1
    if args.json:
        print(json.dumps(data, indent=2))
    else:
        _print_game(data)
    return 0


def cmd_ui(args) -> int:
    base = _base_url(args)
    data = _fetch_ui(base)
    if data is None:
        return 1
    if args.json:
        print(json.dumps(data, indent=2))
    else:
        _print_ui(data)
    return 0


def cmd_watch(args) -> int:
    base = _base_url(args)
    interval = args.interval
    prev_game = None
    prev_ui = None

    print(f"[INFO] Watching {base} every {interval}s (Ctrl+C to stop)")
    try:
        while True:
            game = _fetch_game(base)
            ui = _fetch_ui(base)

            if args.json:
                out = {"game": game, "ui": ui, "ts": time.time()}
                print(json.dumps(out))
                sys.stdout.flush()
            else:
                changed = game != prev_game or ui != prev_ui
                if changed:
                    ts = time.strftime("%H:%M:%S")
                    print(f"\n--- {ts} ---")
                    if game is not None:
                        _print_game(game)
                    else:
                        print("  /game: unreachable")
                    if ui is not None:
                        _print_ui(ui)
                    else:
                        print("  /ui: unreachable")
                    sys.stdout.flush()
                prev_game = game
                prev_ui = ui

            time.sleep(interval)
    except KeyboardInterrupt:
        print("\n[INFO] Stopped.")
        return 0


def selftest() -> int:
    print("sc2_clientapi selftest (offline)")
    ok = True

    def check(name, cond):
        nonlocal ok
        ok = ok and cond
        print(f"  [{'PASS' if cond else 'FAIL'}] {name}")

    # -- JSON parse: /game with players
    game_json = '{"isReplay":false,"displayTime":123.0,"players":[{"id":1,"name":"Test","type":"user","race":"terran","result":"Undecided"}]}'
    game = json.loads(game_json)
    check("parse /game JSON", game["isReplay"] is False)
    check("/game displayTime", game["displayTime"] == 123.0)
    check("/game players count", len(game["players"]) == 1)
    check("/game player fields", game["players"][0]["race"] == "terran")

    # -- JSON parse: /game empty
    game_empty = json.loads('{"isReplay":false,"displayTime":0.0,"players":[]}')
    check("/game empty players", len(game_empty["players"]) == 0)

    # -- JSON parse: /ui
    ui_json = '{"activeScreens":["ScreenHome/ScreenHome","ScreenNavigationSC2/ScreenNavigationSC2"]}'
    ui = json.loads(ui_json)
    check("parse /ui JSON", len(ui["activeScreens"]) == 2)

    # -- screen name strip
    check("strip ScreenHome/ScreenHome", _strip_screen_path("ScreenHome/ScreenHome") == "ScreenHome")
    check("strip bare name", _strip_screen_path("ScreenHome") == "ScreenHome")

    # -- known screens list
    check("26 known screens", len(KNOWN_SCREENS) == 26)
    check("ScreenHome in known", "ScreenHome" in KNOWN_SCREENS)
    check("ScreenLoading in known", "ScreenLoading" in KNOWN_SCREENS)

    # -- URL construction
    class FakeArgs:
        host = "10.0.0.1"
        port = 7777
    check("base URL", _base_url(FakeArgs()) == "http://10.0.0.1:7777")

    # -- display time formatting
    mins = int(123.0) // 60
    secs = int(123.0) % 60
    check("time format 123s -> 2:03", f"{mins}:{secs:02d}" == "2:03")

    print("RESULT:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


# -- CLI ----------------------------------------------------------------

def _add_common(p):
    p.add_argument("--host", default=DEFAULT_HOST,
                   help=f"SC2 ClientAPI host (default: {DEFAULT_HOST})")
    p.add_argument("--port", type=int, default=DEFAULT_PORT,
                   help=f"SC2 ClientAPI port (default: {DEFAULT_PORT})")
    p.add_argument("--json", action="store_true",
                   help="Output raw JSON instead of formatted text")


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="sc2_clientapi.py",
        description=__doc__,
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument("--selftest", action="store_true",
                        help="offline self-test (no SC2 needed); same as the selftest subcommand")
    sub = parser.add_subparsers(dest="cmd")

    p = sub.add_parser("status", help="Poll /game and /ui, show combined state")
    _add_common(p)

    p = sub.add_parser("game", help="Poll /game endpoint only")
    _add_common(p)

    p = sub.add_parser("ui", help="Poll /ui endpoint only")
    _add_common(p)

    p = sub.add_parser("watch",
                       help="Continuously poll both endpoints (Ctrl+C to stop)")
    _add_common(p)
    p.add_argument("--interval", type=float, default=2.0,
                   help="Poll interval in seconds (default: 2.0)")

    sub.add_parser("selftest", help="Offline self-test (no SC2 needed)")

    return parser


def main(argv=None) -> int:
    parser = build_parser()
    args = parser.parse_args(argv)
    if args.selftest:
        return selftest()
    if not args.cmd:
        parser.error("a subcommand is required (status, game, ui, watch, selftest)")
    dispatch = {
        "selftest": lambda _: selftest(),
        "status": cmd_status,
        "game": cmd_game,
        "ui": cmd_ui,
        "watch": cmd_watch,
    }
    return dispatch[args.cmd](args)


if __name__ == "__main__":
    sys.exit(main())
