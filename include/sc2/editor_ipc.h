// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: editor_ipc (7 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: editor_ipc
struct CapabilityEntry {  // 16 bytes (0x10)
    uint64_t content_hash;  // copied from cap_hash[i]
    uint16_t cap_id;  // copied from cap_id[i]
    uint8_t zero;  // written as 0
    uint8_t _pad_B[5];  // not initialised (unverified)
};
static_assert(sizeof(CapabilityEntry) == 16, "CapabilityEntry");
static_assert(offsetof(CapabilityEntry, content_hash) == 0x0, "CapabilityEntry.content_hash");
static_assert(offsetof(CapabilityEntry, cap_id) == 0x8, "CapabilityEntry.cap_id");
static_assert(offsetof(CapabilityEntry, zero) == 0xA, "CapabilityEntry.zero");
static_assert(offsetof(CapabilityEntry, _pad_B) == 0xB, "CapabilityEntry._pad_B");

// domain: editor_ipc
struct LaunchCtx {  // 16 bytes (0x10)
    uint32_t error_code;  // Win32 last error on failure, 0 on success
    char _pad_4[4];
    void * process_handle;  // handle of the created process
};
static_assert(sizeof(LaunchCtx) == 16, "LaunchCtx");
static_assert(offsetof(LaunchCtx, error_code) == 0x0, "LaunchCtx.error_code");
static_assert(offsetof(LaunchCtx, _pad_4) == 0x4, "LaunchCtx._pad_4");
static_assert(offsetof(LaunchCtx, process_handle) == 0x8, "LaunchCtx.process_handle");

// domain: editor_ipc
enum class LaunchMode : uint32_t {
    LAUNCH_NORMAL = 0x0,
    LAUNCH_SINGLEPLAYER = 0x1,
    LAUNCH_JOIN = 0x2,
    LAUNCH_HOST = 0x3,
    LAUNCH_REPLAY = 0x4,
};
static_assert(sizeof(LaunchMode) == 4, "LaunchMode");

// domain: editor_ipc
enum class LauncherIPC_State : uint32_t {
    LIPC_IDLE = 0x0,
    LIPC_GAME_CLAIMED = 0x1,
    LIPC_DATA_SUBMITTED = 0x2,
    LIPC_LAUNCHER_ACK = 0x3,
    LIPC_LAUNCHER_ACTIVE = 0x4,
    LIPC_GAME_PROCESSING = 0x5,
    LIPC_LAUNCHER_RESPONDED = 0x6,
    LIPC_GAME_READ_DONE = 0x7,
};
static_assert(sizeof(LauncherIPC_State) == 4, "LauncherIPC_State");

// domain: editor_ipc
struct LauncherIPC_SharedMemHeader {  // 48 bytes (0x30)
    uint32_t version_counter;  // incremented on every connect
    uint32_t instance_counter;  // attached clients: incremented on connect, decremented on release
    uint32_t ref_count_b;  // incremented on connect and decremented on release; some listen-mode instances skip both
    uint32_t owner_pid;  // process id of the owner, claimed with compare-and-swap from 0
    uint32_t ref_count_c;  // number of attached headless or console-mode instances
    uint32_t notification_flag;  // non-zero = notification pending; the game swaps it to 0 when it polls
    char _pad_18[8];
    uint32_t state;  // handshake state (LauncherIPC_State)
    uint32_t ack_flag;  // set to 1 by the game; it waits until the launcher clears it
    uint32_t launcher_pid;  // process id of the writer: the launcher's (the game waits on it), or the game's own when it spawns the launcher
    uint32_t data_version_field;  // protocol version; the game writes 6 before spawning the launcher
};
static_assert(sizeof(LauncherIPC_SharedMemHeader) == 48, "LauncherIPC_SharedMemHeader");
static_assert(offsetof(LauncherIPC_SharedMemHeader, version_counter) == 0x0, "LauncherIPC_SharedMemHeader.version_counter");
static_assert(offsetof(LauncherIPC_SharedMemHeader, instance_counter) == 0x4, "LauncherIPC_SharedMemHeader.instance_counter");
static_assert(offsetof(LauncherIPC_SharedMemHeader, ref_count_b) == 0x8, "LauncherIPC_SharedMemHeader.ref_count_b");
static_assert(offsetof(LauncherIPC_SharedMemHeader, owner_pid) == 0xC, "LauncherIPC_SharedMemHeader.owner_pid");
static_assert(offsetof(LauncherIPC_SharedMemHeader, ref_count_c) == 0x10, "LauncherIPC_SharedMemHeader.ref_count_c");
static_assert(offsetof(LauncherIPC_SharedMemHeader, notification_flag) == 0x14, "LauncherIPC_SharedMemHeader.notification_flag");
static_assert(offsetof(LauncherIPC_SharedMemHeader, _pad_18) == 0x18, "LauncherIPC_SharedMemHeader._pad_18");
static_assert(offsetof(LauncherIPC_SharedMemHeader, state) == 0x20, "LauncherIPC_SharedMemHeader.state");
static_assert(offsetof(LauncherIPC_SharedMemHeader, ack_flag) == 0x24, "LauncherIPC_SharedMemHeader.ack_flag");
static_assert(offsetof(LauncherIPC_SharedMemHeader, launcher_pid) == 0x28, "LauncherIPC_SharedMemHeader.launcher_pid");
static_assert(offsetof(LauncherIPC_SharedMemHeader, data_version_field) == 0x2C, "LauncherIPC_SharedMemHeader.data_version_field");

// domain: editor_ipc
struct LauncherIPC_Payload {  // 16764 bytes (0x417C)
    uint32_t command_type;  // default 6
    int32_t window_rect[5];  // window state, position and size, written by the game when it dispatches to the launcher
    uint32_t launch_mode;  // 0 normal, 1 single player, 2 join, 3 host, 4 replay (3 and 4 pass the connect check by themselves); the game can also write 5
    int32_t capability_sentinel;  // -1 sets the game's capability flag; the game writes -1 when it dispatches
    uint32_t window_handle;  // stored by the game at connect and written back when it dispatches (unverified)
    int32_t difficulty;  // difficulty override used when joining; -1 (default) leaves it unchanged
    uint32_t flags;  // see Dispatch flags
    char map_path[260];  // null-terminated map or replay path
    uint32_t mod_path_count;  // number of map / mod path entries
    char mod_path[10][260];  // mod path entries 0-9 (stride 260; entries 10-19 are stored further on)
    int32_t locale_id;  // text locale of the game, written on dispatch
    uint32_t cap_present_guard;  // non-zero (with the capability flag clear) makes the game build the capability list; separate from cap_count
    char _pad_B64[1024];
    char string_F64[32];
    char string_F84[80];
    uint32_t game_speed;  // game speed used when joining: 1-5 select speed 0-4; other values give the default speed 2
    char string_FD8[260];
    char string_10DC[256];  // text field 2 of 5, read when flags bit 1 is set
    char string_11DC[256];  // text field 3 of 5
    char string_12DC[2048];  // text field 4 of 5
    char string_1ADC[1024];  // text field 5 of 5 (1,024 bytes)
    uint32_t replay_mode;  // replay sub-type 0-8; valid when flags bit 3 is set
    uint32_t replay_param0;  // replay metadata field 0
    uint32_t replay_param1;  // replay metadata field 1
    uint32_t replay_param2;  // replay metadata field 2
    uint32_t replay_param3;  // replay metadata field 3
    char mod_path_ext[10][260];  // mod path entries 10-19
    uint8_t _pad_2918[3120];  // 3,120 bytes with no known reader or writer (unverified)
    char string_3548[512];  // reserved; byte 0 is cleared at initialisation (unverified)
    uint8_t run_req_root_key[16];  // 16-byte value written to version.xml as RunRequestRootKey
    uint8_t run_req_build_key[16];  // 16-byte value written to version.xml as RunRequestBuildKey
    uint8_t run_req_cdn_key[16];  // 16-byte value written to version.xml as RunRequestCdnKey
    uint32_t cap_count;  // capability entry count; the arrays hold 256 entries
    uint16_t cap_id[256];  // capability ids, one per entry
    uint64_t cap_hash[256];  // 8-byte value per capability id
};
static_assert(sizeof(LauncherIPC_Payload) == 16764, "LauncherIPC_Payload");
static_assert(offsetof(LauncherIPC_Payload, command_type) == 0x0, "LauncherIPC_Payload.command_type");
static_assert(offsetof(LauncherIPC_Payload, window_rect) == 0x4, "LauncherIPC_Payload.window_rect");
static_assert(offsetof(LauncherIPC_Payload, launch_mode) == 0x18, "LauncherIPC_Payload.launch_mode");
static_assert(offsetof(LauncherIPC_Payload, capability_sentinel) == 0x1C, "LauncherIPC_Payload.capability_sentinel");
static_assert(offsetof(LauncherIPC_Payload, window_handle) == 0x20, "LauncherIPC_Payload.window_handle");
static_assert(offsetof(LauncherIPC_Payload, difficulty) == 0x24, "LauncherIPC_Payload.difficulty");
static_assert(offsetof(LauncherIPC_Payload, flags) == 0x28, "LauncherIPC_Payload.flags");
static_assert(offsetof(LauncherIPC_Payload, map_path) == 0x2C, "LauncherIPC_Payload.map_path");
static_assert(offsetof(LauncherIPC_Payload, mod_path_count) == 0x130, "LauncherIPC_Payload.mod_path_count");
static_assert(offsetof(LauncherIPC_Payload, mod_path) == 0x134, "LauncherIPC_Payload.mod_path");
static_assert(offsetof(LauncherIPC_Payload, locale_id) == 0xB5C, "LauncherIPC_Payload.locale_id");
static_assert(offsetof(LauncherIPC_Payload, cap_present_guard) == 0xB60, "LauncherIPC_Payload.cap_present_guard");
static_assert(offsetof(LauncherIPC_Payload, _pad_B64) == 0xB64, "LauncherIPC_Payload._pad_B64");
static_assert(offsetof(LauncherIPC_Payload, string_F64) == 0xF64, "LauncherIPC_Payload.string_F64");
static_assert(offsetof(LauncherIPC_Payload, string_F84) == 0xF84, "LauncherIPC_Payload.string_F84");
static_assert(offsetof(LauncherIPC_Payload, game_speed) == 0xFD4, "LauncherIPC_Payload.game_speed");
static_assert(offsetof(LauncherIPC_Payload, string_FD8) == 0xFD8, "LauncherIPC_Payload.string_FD8");
static_assert(offsetof(LauncherIPC_Payload, string_10DC) == 0x10DC, "LauncherIPC_Payload.string_10DC");
static_assert(offsetof(LauncherIPC_Payload, string_11DC) == 0x11DC, "LauncherIPC_Payload.string_11DC");
static_assert(offsetof(LauncherIPC_Payload, string_12DC) == 0x12DC, "LauncherIPC_Payload.string_12DC");
static_assert(offsetof(LauncherIPC_Payload, string_1ADC) == 0x1ADC, "LauncherIPC_Payload.string_1ADC");
static_assert(offsetof(LauncherIPC_Payload, replay_mode) == 0x1EDC, "LauncherIPC_Payload.replay_mode");
static_assert(offsetof(LauncherIPC_Payload, replay_param0) == 0x1EE0, "LauncherIPC_Payload.replay_param0");
static_assert(offsetof(LauncherIPC_Payload, replay_param1) == 0x1EE4, "LauncherIPC_Payload.replay_param1");
static_assert(offsetof(LauncherIPC_Payload, replay_param2) == 0x1EE8, "LauncherIPC_Payload.replay_param2");
static_assert(offsetof(LauncherIPC_Payload, replay_param3) == 0x1EEC, "LauncherIPC_Payload.replay_param3");
static_assert(offsetof(LauncherIPC_Payload, mod_path_ext) == 0x1EF0, "LauncherIPC_Payload.mod_path_ext");
static_assert(offsetof(LauncherIPC_Payload, _pad_2918) == 0x2918, "LauncherIPC_Payload._pad_2918");
static_assert(offsetof(LauncherIPC_Payload, string_3548) == 0x3548, "LauncherIPC_Payload.string_3548");
static_assert(offsetof(LauncherIPC_Payload, run_req_root_key) == 0x3748, "LauncherIPC_Payload.run_req_root_key");
static_assert(offsetof(LauncherIPC_Payload, run_req_build_key) == 0x3758, "LauncherIPC_Payload.run_req_build_key");
static_assert(offsetof(LauncherIPC_Payload, run_req_cdn_key) == 0x3768, "LauncherIPC_Payload.run_req_cdn_key");
static_assert(offsetof(LauncherIPC_Payload, cap_count) == 0x3778, "LauncherIPC_Payload.cap_count");
static_assert(offsetof(LauncherIPC_Payload, cap_id) == 0x377C, "LauncherIPC_Payload.cap_id");
static_assert(offsetof(LauncherIPC_Payload, cap_hash) == 0x397C, "LauncherIPC_Payload.cap_hash");

// domain: editor_ipc
struct LauncherLocaleResult {  // 552 bytes (0x228)
    uint8_t hasListA;  // display_locales present (optional array<fourcc>) (unverified)
    uint8_t countA[8];
    uint8_t itemsA[263];  // display_locales FourCCs (unverified)
    uint64_t installCount;  // installed_locales count; when non-zero the first entry sets the install-locale CVar
    uint32_t installLocales[64];  // locale FourCCs; [0] goes to CVar localeidinstall
    int32_t textLocale;  // selected text locale
    int32_t assetLocale;  // selected asset locale
    uint8_t hasError;  // error present: the read fails
    uint8_t _pad_221[3];
    int32_t error;
};
static_assert(sizeof(LauncherLocaleResult) == 552, "LauncherLocaleResult");
static_assert(offsetof(LauncherLocaleResult, hasListA) == 0x0, "LauncherLocaleResult.hasListA");
static_assert(offsetof(LauncherLocaleResult, countA) == 0x1, "LauncherLocaleResult.countA");
static_assert(offsetof(LauncherLocaleResult, itemsA) == 0x9, "LauncherLocaleResult.itemsA");
static_assert(offsetof(LauncherLocaleResult, installCount) == 0x110, "LauncherLocaleResult.installCount");
static_assert(offsetof(LauncherLocaleResult, installLocales) == 0x118, "LauncherLocaleResult.installLocales");
static_assert(offsetof(LauncherLocaleResult, textLocale) == 0x218, "LauncherLocaleResult.textLocale");
static_assert(offsetof(LauncherLocaleResult, assetLocale) == 0x21C, "LauncherLocaleResult.assetLocale");
static_assert(offsetof(LauncherLocaleResult, hasError) == 0x220, "LauncherLocaleResult.hasError");
static_assert(offsetof(LauncherLocaleResult, _pad_221) == 0x221, "LauncherLocaleResult._pad_221");
static_assert(offsetof(LauncherLocaleResult, error) == 0x224, "LauncherLocaleResult.error");

#pragma pack(pop)

}  // namespace sc2
