# ClientAPI HTTP Server

The client embeds an HTTP server that exposes game state as JSON over `http://127.0.0.1:6119/`.
It provides two endpoints (`/game`, `/ui`) intended for streaming overlays, OBS scene switchers and
casting tools. It is enabled with the `-clientapi` command-line flag (e.g. `-clientapi 6119` for any
IP, `-clientapi 127.0.0.1:6119` for localhost only). Known consumers include
[OBS-SC2Switcher](https://github.com/leigholiver/OBS-SC2Switcher) and
[StarCraft-Casting-Tool](https://github.com/teampheenix/StarCraft-Casting-Tool).

A small reference client is published as [`scripts/sc2_clientapi.py`](scripts/sc2_clientapi.py).

> Observed on S2C 5.0.15.96921.

**Not the SC2API.** This is a read-only JSON status feed. It is separate from the
protobuf-over-WebSocket machine-control API ([s2client-api](https://github.com/Blizzard/s2client-api),
endpoint `/sc2api`, controlled by `-listen`/`-port`, default port 8168+). Both servers are built on the
same embedded HTTP library but run as independent instances on different ports; see the
[comparison](#relationship-to-sc2api) below.

## Server configuration

| Setting | Value |
|---|---|
| Enable flag / CVar | `-clientapi` (CVar `clientapi`) |
| Bind address | CVar value, default `127.0.0.1:6119`; a bare port number binds any IP |
| Request timeout | 10 s |
| WebSocket timeout | 1 hr (not used by the two endpoints) |
| Worker threads | 1 (requests are handled one at a time) |

## Request handling

Requests are not answered on the HTTP thread. The server parses the first path component, looks up the
endpoint of that name, hands the request to the game thread and blocks until the game thread has
produced the JSON body. The game thread services pending requests once per frame, so:

- a response reflects state as of the current frame;
- the response is `HTTP/1.1 200 OK` with `Content-Type: application/json`.

## Request timing within a frame

Observed on S2C 5.0.15.96921. The two local endpoints are serviced at different points of the frame update:

| Queue | Service point |
|---|---|
| `/game` | After the early SC2API frame-advance phase and before the net tick |
| `/ui` | During subsystem ticks, after the net tick and before input dispatch and rendering |

The net tick may run zero or more gameplay steps. Queue-service order does not establish response snapshot time,
handler completion, or a fixed difference in game-loop number between endpoint responses. A handler may queue work.

See [Frame and clocks](frame-and-clocks.md#5-when-requests-take-effect) for the other servicing phases.

## Endpoint lifetime

| Endpoint | Becomes available |
|---|---|
| `/game` | when a game session is created (the data is refreshed at session init and when the session is committed) |
| `/ui` | when the glue (menu) subsystem is created, i.e. early in client start-up |

The server itself is started when the first endpoint registers, and stopped at shutdown.

## `/game` endpoint

```json
{
  "isReplay": false,
  "displayTime": 0.0,
  "players": [
    {"id": 1, "name": "Local Player", "type": "user", "race": "random", "result": "Undecided"}
  ]
}
```

| Field | Details |
|---|---|
| `isReplay` | Boolean; `true` when observing a replay |
| `displayTime` | Float seconds of game time, derived from the Q12 fixed-point simulation clock (rounded +0.5) |
| `players` | Array of player objects (`id`, `name`, `type`, `race`, `result`); populated while a game session is active |

## `/ui` endpoint

```json
{
  "activeScreens": ["ScreenHome/ScreenHome", "ScreenNavigationSC2/ScreenNavigationSC2"]
}
```

`GET /ui/activeScreens` returns only the `activeScreens` array (the sub-path is matched
case-insensitively). An empty sub-path returns the full object.

`activeScreens` is derived from a 26-bit active-screen bitmask; bit N maps to the name below. Dialogs do
not appear in the response.

| Bit | Screen name |
|-----|-------------|
| 0   | `ScreenBackgroundSC2/ScreenBackgroundSC2` |
| 1   | `ScreenNewUser/ScreenNewUser` |
| 2   | `ScreenSingle/ScreenSingle` |
| 3   | `ScreenLobby/ScreenLobby` |
| 4   | `ScreenNetworkLobby/ScreenNetworkLobby` |
| 5   | `ScreenMulti/ScreenMulti` |
| 6   | `ScreenNetwork/ScreenNetwork` |
| 7   | `ScreenReplay/ScreenReplay` |
| 8   | `ScreenCreditsSC2/ScreenCreditsSC2` |
| 9   | `ScreenCoopCampaign/ScreenCoopCampaign` |
| 10  | `ScreenLoading/ScreenLoading` |
| 11  | `ScreenLoginUnified/ScreenLoginUnified` |
| 12  | `ScreenHome/ScreenHome` |
| 13  | `ScreenNavigationSC2/ScreenNavigationSC2` |
| 14  | `ScreenForegroundSC2/ScreenForegroundSC2` |
| 15  | `ScreenMovie/ScreenMovie` |
| 16  | `ScreenMultiplayer/ScreenMultiplayer` |
| 17  | `ScreenCollection/ScreenCollection` |
| 18  | `ScreenScore/ScreenScore` |
| 19  | `ScreenBattleLobby/ScreenBattleLobby` |
| 20  | `ScreenClubProfile/ScreenClubProfile` |
| 21  | `ScreenBattleMapProfile/ScreenBattleMapProfile` |
| 22  | `ScreenUserProfile/ScreenUserProfile` |
| 23  | `ScreenCustom/ScreenCustom` |
| 24  | `ScreenCustomFeatured/ScreenCustomFeatured` |
| 25  | `ScreenMapToMapTransition/ScreenMapToMapTransition` |

The `/ui` queue is serviced at the end of each frame tick, after the glue subsystems have updated.
`activeScreens` can be an empty array when the client runs in listen mode (`-listen`) without the
menu screens having been activated.

## Relationship to SC2API

| | ClientAPI (this document) | SC2API |
|---|---|---|
| **Transport** | HTTP JSON | WebSocket + protobuf |
| **Endpoint** | `/game`, `/ui` | `/sc2api` |
| **Port flag** | `-clientapi` (default 6119) | `-port` (default 8168+) |
| **Direction** | Read-only polling | Full machine control |
| **Wire format** | Hand-built JSON string | `s2clientprotocol` protobuf |
| **Consumers** | OBS switchers, casting tools | Bot libraries (s2client-api, python-sc2) |
| **HTTP library** | Own instance | Separate instance |
