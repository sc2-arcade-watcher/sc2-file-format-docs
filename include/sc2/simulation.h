// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: simulation (1 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: simulation
struct GameEditorCommand {  // 7056 bytes (0x1B90)
    int32_t command_code;  // -1 = unset; dispatch value (0..13)
    char _pad_4[4];
    char primary_path[272];  // map / mod path (272 bytes: 0x0008..0x0117)
    uint32_t flags_118[3];  // code 1: bool
    uint8_t flags_124[2];  // code 1
    char _pad_126[2];
    char secondary_path[272];  // code 1 strings: +0x128 / +0x238 / +0x348
    char third_path[272];
    char fourth_path[272];
    uint32_t field_458;  // code 2: which parts of the scene block are set
    char _pad_45C[4];
    char _pad_460[744];  // code 2: scene / lighting settings (3 x 48 B, 4 x 96 B, bools, floats)
    uint32_t field_748;  // code 2
    uint8_t memmove_block[3072];  // code 2: 256 x {int32 id (-1 = unused); uint32; uint32}; meaning unknown
    uint8_t _pad_134C[668];
    char field_15E8[136];
    int32_t field_1670;  // default: -1
    char _pad_1674[4];
    char field_1678[136];
    char field_1700[136];
    char large_buffer[1032];  // command-line args or large text
};
static_assert(sizeof(GameEditorCommand) == 7056, "GameEditorCommand");
static_assert(offsetof(GameEditorCommand, command_code) == 0x0, "GameEditorCommand.command_code");
static_assert(offsetof(GameEditorCommand, _pad_4) == 0x4, "GameEditorCommand._pad_4");
static_assert(offsetof(GameEditorCommand, primary_path) == 0x8, "GameEditorCommand.primary_path");
static_assert(offsetof(GameEditorCommand, flags_118) == 0x118, "GameEditorCommand.flags_118");
static_assert(offsetof(GameEditorCommand, flags_124) == 0x124, "GameEditorCommand.flags_124");
static_assert(offsetof(GameEditorCommand, _pad_126) == 0x126, "GameEditorCommand._pad_126");
static_assert(offsetof(GameEditorCommand, secondary_path) == 0x128, "GameEditorCommand.secondary_path");
static_assert(offsetof(GameEditorCommand, third_path) == 0x238, "GameEditorCommand.third_path");
static_assert(offsetof(GameEditorCommand, fourth_path) == 0x348, "GameEditorCommand.fourth_path");
static_assert(offsetof(GameEditorCommand, field_458) == 0x458, "GameEditorCommand.field_458");
static_assert(offsetof(GameEditorCommand, _pad_45C) == 0x45C, "GameEditorCommand._pad_45C");
static_assert(offsetof(GameEditorCommand, _pad_460) == 0x460, "GameEditorCommand._pad_460");
static_assert(offsetof(GameEditorCommand, field_748) == 0x748, "GameEditorCommand.field_748");
static_assert(offsetof(GameEditorCommand, memmove_block) == 0x74C, "GameEditorCommand.memmove_block");
static_assert(offsetof(GameEditorCommand, _pad_134C) == 0x134C, "GameEditorCommand._pad_134C");
static_assert(offsetof(GameEditorCommand, field_15E8) == 0x15E8, "GameEditorCommand.field_15E8");
static_assert(offsetof(GameEditorCommand, field_1670) == 0x1670, "GameEditorCommand.field_1670");
static_assert(offsetof(GameEditorCommand, _pad_1674) == 0x1674, "GameEditorCommand._pad_1674");
static_assert(offsetof(GameEditorCommand, field_1678) == 0x1678, "GameEditorCommand.field_1678");
static_assert(offsetof(GameEditorCommand, field_1700) == 0x1700, "GameEditorCommand.field_1700");
static_assert(offsetof(GameEditorCommand, large_buffer) == 0x1788, "GameEditorCommand.large_buffer");

#pragma pack(pop)

}  // namespace sc2
