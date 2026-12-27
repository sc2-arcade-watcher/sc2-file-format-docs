// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: simulation (6 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: simulation
struct GameEditorCommand {  // 7056 bytes (0x1B90)
    int32_t command_code;  // command code; -1 = unset
    char _pad_4[4];
    SSOString260 primary_path;  // map or mod path
    uint32_t fixedseed;  // code 1: non-zero requests a fixed seed
    uint32_t seedvalue;  // code 1: seed used with fixedseed
    uint32_t testtype;  // code 1: test type
    uint8_t speed;  // code 1: game speed 0-4; larger values leave the default 2
    uint8_t difficulty;  // code 1: difficulty
    char _pad_126[2];
    SSOString260 secondary_path;  // code 1: test-config file path; the two following strings are the test-mod parts
    SSOString260 third_path;
    SSOString260 fourth_path;
    uint32_t scene_mask;  // code 2: mask of the game-instance types to apply the block to
    char _pad_45C[4];
    char scene_settings[744];  // code 2: scene settings block (includes 3 x 48 B and 4 x 96 B records)
    uint32_t scene_entry_count;  // code 2: entry count
    uint8_t scene_entries[3072];  // code 2: 256 x {int32 id (-1 = unused); uint32; uint32}; meaning unknown (unverified)
    char _pad_134C[4];
    int32_t cursor_delta;  // codes 3 / 4: non-zero makes the position relative to the cursor's world position
    uint32_t look_active;  // codes 3 / 4: look / track mode flag
    int32_t position[2];  // codes 3 / 4: position in fixed point, value x 4096
    int32_t camera_params[18];  // codes 3 / 4: camera values in fixed point, value x 4096
    uint8_t input_struct[144];  // code 5: dword; 80-capacity string at +8; count at +96 with 128-byte items; count at +120 with 104-byte items (unverified)
    uint32_t array_b_count;  // code 5: element count of array B (84-byte elements)
    char _pad_143C[12];
    void * array_b_data;
    uint32_t array_c_count;  // code 5: element count of array C (20-byte elements)
    char _pad_1454[12];
    void * array_c_data;
    uint32_t code7_op;  // code 7: operation; only 0 does anything
    char _pad_146C[4];
    char code7_path[264];  // code 7: path to select in the layout tree view (capacity 256)
    uint32_t code7_count;  // code 7: number of 288-byte items
    char _pad_157C[12];
    void * code7_items;  // code 7: array of 288-byte items
    ReverbSlotWire reverb;  // codes 11 / 13: reverb body (88 bytes)
    char field_15E8[136];
    int32_t field_1670;  // default -1; use unknown
    char _pad_1674[4];
    char field_1678[136];
    char field_1700[136];
    char large_buffer[1032];  // large text string (capacity 1024) (unverified)
};
static_assert(sizeof(GameEditorCommand) == 7056, "GameEditorCommand");
static_assert(offsetof(GameEditorCommand, command_code) == 0x0, "GameEditorCommand.command_code");
static_assert(offsetof(GameEditorCommand, _pad_4) == 0x4, "GameEditorCommand._pad_4");
static_assert(offsetof(GameEditorCommand, primary_path) == 0x8, "GameEditorCommand.primary_path");
static_assert(offsetof(GameEditorCommand, fixedseed) == 0x118, "GameEditorCommand.fixedseed");
static_assert(offsetof(GameEditorCommand, seedvalue) == 0x11C, "GameEditorCommand.seedvalue");
static_assert(offsetof(GameEditorCommand, testtype) == 0x120, "GameEditorCommand.testtype");
static_assert(offsetof(GameEditorCommand, speed) == 0x124, "GameEditorCommand.speed");
static_assert(offsetof(GameEditorCommand, difficulty) == 0x125, "GameEditorCommand.difficulty");
static_assert(offsetof(GameEditorCommand, _pad_126) == 0x126, "GameEditorCommand._pad_126");
static_assert(offsetof(GameEditorCommand, secondary_path) == 0x128, "GameEditorCommand.secondary_path");
static_assert(offsetof(GameEditorCommand, third_path) == 0x238, "GameEditorCommand.third_path");
static_assert(offsetof(GameEditorCommand, fourth_path) == 0x348, "GameEditorCommand.fourth_path");
static_assert(offsetof(GameEditorCommand, scene_mask) == 0x458, "GameEditorCommand.scene_mask");
static_assert(offsetof(GameEditorCommand, _pad_45C) == 0x45C, "GameEditorCommand._pad_45C");
static_assert(offsetof(GameEditorCommand, scene_settings) == 0x460, "GameEditorCommand.scene_settings");
static_assert(offsetof(GameEditorCommand, scene_entry_count) == 0x748, "GameEditorCommand.scene_entry_count");
static_assert(offsetof(GameEditorCommand, scene_entries) == 0x74C, "GameEditorCommand.scene_entries");
static_assert(offsetof(GameEditorCommand, _pad_134C) == 0x134C, "GameEditorCommand._pad_134C");
static_assert(offsetof(GameEditorCommand, cursor_delta) == 0x1350, "GameEditorCommand.cursor_delta");
static_assert(offsetof(GameEditorCommand, look_active) == 0x1354, "GameEditorCommand.look_active");
static_assert(offsetof(GameEditorCommand, position) == 0x1358, "GameEditorCommand.position");
static_assert(offsetof(GameEditorCommand, camera_params) == 0x1360, "GameEditorCommand.camera_params");
static_assert(offsetof(GameEditorCommand, input_struct) == 0x13A8, "GameEditorCommand.input_struct");
static_assert(offsetof(GameEditorCommand, array_b_count) == 0x1438, "GameEditorCommand.array_b_count");
static_assert(offsetof(GameEditorCommand, _pad_143C) == 0x143C, "GameEditorCommand._pad_143C");
static_assert(offsetof(GameEditorCommand, array_b_data) == 0x1448, "GameEditorCommand.array_b_data");
static_assert(offsetof(GameEditorCommand, array_c_count) == 0x1450, "GameEditorCommand.array_c_count");
static_assert(offsetof(GameEditorCommand, _pad_1454) == 0x1454, "GameEditorCommand._pad_1454");
static_assert(offsetof(GameEditorCommand, array_c_data) == 0x1460, "GameEditorCommand.array_c_data");
static_assert(offsetof(GameEditorCommand, code7_op) == 0x1468, "GameEditorCommand.code7_op");
static_assert(offsetof(GameEditorCommand, _pad_146C) == 0x146C, "GameEditorCommand._pad_146C");
static_assert(offsetof(GameEditorCommand, code7_path) == 0x1470, "GameEditorCommand.code7_path");
static_assert(offsetof(GameEditorCommand, code7_count) == 0x1578, "GameEditorCommand.code7_count");
static_assert(offsetof(GameEditorCommand, _pad_157C) == 0x157C, "GameEditorCommand._pad_157C");
static_assert(offsetof(GameEditorCommand, code7_items) == 0x1588, "GameEditorCommand.code7_items");
static_assert(offsetof(GameEditorCommand, reverb) == 0x1590, "GameEditorCommand.reverb");
static_assert(offsetof(GameEditorCommand, field_15E8) == 0x15E8, "GameEditorCommand.field_15E8");
static_assert(offsetof(GameEditorCommand, field_1670) == 0x1670, "GameEditorCommand.field_1670");
static_assert(offsetof(GameEditorCommand, _pad_1674) == 0x1674, "GameEditorCommand._pad_1674");
static_assert(offsetof(GameEditorCommand, field_1678) == 0x1678, "GameEditorCommand.field_1678");
static_assert(offsetof(GameEditorCommand, field_1700) == 0x1700, "GameEditorCommand.field_1700");
static_assert(offsetof(GameEditorCommand, large_buffer) == 0x1788, "GameEditorCommand.large_buffer");

// domain: simulation
struct SlotNode {  // 7072 bytes (0x1BA0)
    uint64_t prev;  // tagged list link; low 2 bits: 0 = plain pointer, bit 0 = end of list; the list a slot is on tells free from pending
    uint64_t next;
    GameEditorCommand cmd;  // the queued command (7,056 bytes)
};
static_assert(sizeof(SlotNode) == 7072, "SlotNode");
static_assert(offsetof(SlotNode, prev) == 0x0, "SlotNode.prev");
static_assert(offsetof(SlotNode, next) == 0x8, "SlotNode.next");
static_assert(offsetof(SlotNode, cmd) == 0x10, "SlotNode.cmd");

// domain: simulation
struct GameEditorShm {  // 8192 bytes (0x2000)
    uint32_t state;  // 3 = a live command is present
    uint32_t target_mode;  // role of the consumer: 1 = editor, 2 = game, 0 = free
    uint8_t payload[8184];  // command stream, 8,184 bytes
};
static_assert(sizeof(GameEditorShm) == 8192, "GameEditorShm");
static_assert(offsetof(GameEditorShm, state) == 0x0, "GameEditorShm.state");
static_assert(offsetof(GameEditorShm, target_mode) == 0x4, "GameEditorShm.target_mode");
static_assert(offsetof(GameEditorShm, payload) == 0x8, "GameEditorShm.payload");

// domain: simulation
struct NamedSharedMem {  // 24 bytes (0x18)
    uint32_t size;  // mapped region size (0x2000)
    char _pad_4[4];
    void * mapped_view;  // base pointer of the mapped view
    void * file_mapping_handle;  // handle of the file mapping
};
static_assert(sizeof(NamedSharedMem) == 24, "NamedSharedMem");
static_assert(offsetof(NamedSharedMem, size) == 0x0, "NamedSharedMem.size");
static_assert(offsetof(NamedSharedMem, _pad_4) == 0x4, "NamedSharedMem._pad_4");
static_assert(offsetof(NamedSharedMem, mapped_view) == 0x8, "NamedSharedMem.mapped_view");
static_assert(offsetof(NamedSharedMem, file_mapping_handle) == 0x10, "NamedSharedMem.file_mapping_handle");

// domain: simulation
struct PlacedObjCmd {  // 84 bytes (0x54)
    uint32_t slot_id;  // slot lookup for the placed doodad
    uint8_t data[80];  // u32[2] + u32[18]: placement data
};
static_assert(sizeof(PlacedObjCmd) == 84, "PlacedObjCmd");
static_assert(offsetof(PlacedObjCmd, slot_id) == 0x0, "PlacedObjCmd.slot_id");
static_assert(offsetof(PlacedObjCmd, data) == 0x4, "PlacedObjCmd.data");

// domain: simulation
struct PointEntityCmd {  // 20 bytes (0x14)
    uint32_t slot_id;  // slot lookup for the point entity (unverified)
    int32_t pos_x;  // position pair
    int32_t pos_y;
    int32_t field_C;
    int32_t field_10;
};
static_assert(sizeof(PointEntityCmd) == 20, "PointEntityCmd");
static_assert(offsetof(PointEntityCmd, slot_id) == 0x0, "PointEntityCmd.slot_id");
static_assert(offsetof(PointEntityCmd, pos_x) == 0x4, "PointEntityCmd.pos_x");
static_assert(offsetof(PointEntityCmd, pos_y) == 0x8, "PointEntityCmd.pos_y");
static_assert(offsetof(PointEntityCmd, field_C) == 0xC, "PointEntityCmd.field_C");
static_assert(offsetof(PointEntityCmd, field_10) == 0x10, "PointEntityCmd.field_10");

#pragma pack(pop)

}  // namespace sc2
