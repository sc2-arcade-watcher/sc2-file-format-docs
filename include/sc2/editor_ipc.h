// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: editor_ipc (4 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: editor_ipc
struct LaunchCtx {  // 16 bytes (0x10)
    uint32_t error_code;  // Win32 GetLastError() on failure, 0 on success
    char _pad_4[4];
    void * process_handle;  // process handle returned by CreateProcessW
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
struct LauncherLocaleResult {  // 552 bytes (0x228)
    uint8_t hasListA;  // display_locales present (optional array<fourcc>)
    uint8_t countA[8];
    uint8_t itemsA[263];  // display_locales FourCCs
    uint64_t installCount;  // installed_locales
    uint32_t installLocales[64];  // FourCC ('enUS' ...); [0] -> CVar localeidinstall
    int32_t textLocale;  // selected_locale
    int32_t assetLocale;  // selected_asset_locale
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
