# Log files and trigger debug output

Which log file the client writes for which kind of message, how to switch a log on, and where `TriggerDebugOutput` goes.

> Observed on S2C 5.0.15.96921.

## 1. Log channels

A channel is a named stream of messages. Each has its own on/off variable and writes to a text file in `Documents\StarCraft II\GameLogs`, with the start time in front of the file name (`<time> UI.txt`). A file is created when the first line is written, so no file means no message. Several channels can share a file.

| Channel | File | Variable |
|---|---|---|
| `UI` | `UI.txt` | `LogUI` |
| `AnimLog` | `UIAnimation.txt` | `LogAnimLog` |
| `StateGroupLog` | `UIStates.txt` | `LogStateGroupLog` |
| `XML` | `XMLAlerts.txt` | `LogXML` |
| `TextError`, `LanguageError` | `Text.txt` | `LogTextError`, `LogLanguageError` |
| `Scri` | `ScriptError.txt` | |
| `GalaxyVerboseAssertion` | `GalaxyVerboseAssertion.txt` | `LogGalaxyVerboseAssertion` |
| `GFX` | `Graphics.txt` | `LogGFX` |
| `SHAD` | `Shaders.txt` | `LogSHAD` |
| `Cutscenes` | `Cutscenes.txt` | |
| `LocalityFail` | `LocalityFail.txt` | `LogLocalityFail` |
| `SystemInfo` | `SystemInfo.txt` | `LogSystemInfo` |
| `IME` | `IME.txt` | `LogIME` |
| `DebugTraceEBA` | `DebugTraceEBA.txt` | `LogDebugTraceEBA` |
| `ContentAlerts`, `ContentNotes` | `Content.txt` | `LogContentAlerts`, `LogContentNotes` |
| `USER` | `Alerts.txt` | `LogUSER` |
| `ActorMovie`, `Andy`, `Bob`, `Dave`, `Move`, `PCG`, `Scott` | `Alerts.txt` | `LogActorMovie`, `LogAndy` and so on |

The defaults and descriptions of the variables are in the [CVar list](cvariable-list.md#logging--detailed-analysis). Changing a variable takes effect at once, without a restart.

**For authors:** layout errors are in `UI.txt`, data and layout XML that does not parse in `XMLAlerts.txt`, script errors in `ScriptError.txt`, missing or broken text in `Text.txt`.

A missing `UI.txt` does not prove that a layout is correct: S2C 98370 wrote none for a login-screen layout with four planted errors (unknown frame type, unknown property, anchor to a missing frame, missing texture). The cause is not known.

`LocalityFail.txt` lists files that the game wanted while their data was not on the computer yet; see [texture-resolution.md](texture-resolution.md#2-lookup-result).

## 2. Trigger debug output

`TriggerDebugOutput(type, text, includeGameUI)` does not write a log file by itself. The text goes through these steps:

1. It is dropped if debug output is switched off (`TriggerDebugOutputEnable`; on by default) or the type is not one of the 16 types.
2. It is added to the message list that the trigger debug window shows.
3. With `includeGameUI`, it also appears in the message area of the game.
4. If the type has a file, it is written there.

A type gets a file with `TriggerDebugSetTypeFile`. The path is

```
Documents\StarCraft II\UserLogs\<map name>_<checksum>\<name>.txt
```

- `<map name>` is the name of the map, `<checksum>` the CRC-32 of that name as 8 hexadecimal digits. Each map therefore has its own folder;
- `<name>` is the given name; `.txt` is added if it is missing, and an empty name becomes `Unknown`;
- in both names the characters `< > : " / \ | ? * %` and `.` are replaced by `_`;
- a folder holds at most **32** files. A new file beyond that is refused with an error message; existing files can still be used;
- a file holds at most **2 MB**. After that an "error log too large" message comes instead of the text;
- `<n/>` in the text becomes a real line break.

## 3. What is not there

The client also has a second logging system with levels (Fail, Warn, Note, Info, Debug) and outputs for a debugger, a console and a file. In the released client nothing sends messages to it, so switching it on gives no output.
