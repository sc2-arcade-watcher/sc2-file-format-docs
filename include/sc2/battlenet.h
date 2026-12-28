// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: battlenet (9 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: battlenet
struct ResultMap {  // 96 bytes (0x60)
    BSNResultMapVector players;  // 56-byte entries (root 3326): u32, then a tagged value; tag 0 = toon handle, 1 or 2 = one byte (unverified)
    BSNResultMapVector instances;  // 32-byte entries {u32 key_a, u32 key_b, vector of rows}; each row is a vector of 16-byte samples
    BSNResultMapVector definitions;  // 240-byte definition entries (root 3297)
    BSNResultMapVector byKey;  // 48-byte buckets: hash FNV1a(key_b) ^ FNV1a(key_a) | 0x80000000, the 8-byte key, the instance. Same key replaces
};
static_assert(sizeof(ResultMap) == 96, "ResultMap");
static_assert(offsetof(ResultMap, players) == 0x0, "ResultMap.players");
static_assert(offsetof(ResultMap, instances) == 0x18, "ResultMap.instances");
static_assert(offsetof(ResultMap, definitions) == 0x30, "ResultMap.definitions");
static_assert(offsetof(ResultMap, byKey) == 0x48, "ResultMap.byKey");

// domain: battlenet
struct ResultInstance {  // 32 bytes (0x20)
    uint32_t key_a;  // name space of the handle
    uint32_t key_b;  // id of the handle
    BSNResultMapVector rows;  // one 24-byte vector of 16-byte samples per row
};
static_assert(sizeof(ResultInstance) == 32, "ResultInstance");
static_assert(offsetof(ResultInstance, key_a) == 0x0, "ResultInstance.key_a");
static_assert(offsetof(ResultInstance, key_b) == 0x4, "ResultInstance.key_b");
static_assert(offsetof(ResultInstance, rows) == 0x8, "ResultInstance.rows");

// domain: battlenet
struct GameResultHolder {  // 12216 bytes (0x2FB8)
    uint8_t _pad_0[8];
    uint32_t eventId;  // u32; a result map is taken only when its event id equals this value
    uint8_t _pad_C[12076];
    uint32_t flags;
    uint8_t _pad_2F3C[52];
    BSNResultMapVector players;
    BSNResultMapVector instances;
    BSNResultMapVector definitions;
};
static_assert(sizeof(GameResultHolder) == 12216, "GameResultHolder");
static_assert(offsetof(GameResultHolder, _pad_0) == 0x0, "GameResultHolder._pad_0");
static_assert(offsetof(GameResultHolder, eventId) == 0x8, "GameResultHolder.eventId");
static_assert(offsetof(GameResultHolder, _pad_C) == 0xC, "GameResultHolder._pad_C");
static_assert(offsetof(GameResultHolder, flags) == 0x2F38, "GameResultHolder.flags");
static_assert(offsetof(GameResultHolder, _pad_2F3C) == 0x2F3C, "GameResultHolder._pad_2F3C");
static_assert(offsetof(GameResultHolder, players) == 0x2F70, "GameResultHolder.players");
static_assert(offsetof(GameResultHolder, instances) == 0x2F88, "GameResultHolder.instances");
static_assert(offsetof(GameResultHolder, definitions) == 0x2FA0, "GameResultHolder.definitions");

#pragma pack(pop)

/** Appends the 240-byte definitions of one root. */
void ResultMap_AppendDefinitions(ResultMap * self, const BSNResultMapVector * definitions);

/** Appends the 56-byte players of one root. */
void ResultMap_AppendPlayers(ResultMap * self, const BSNResultMapVector * players);

/** Copies the instances from the hash table into the list, in table order. */
void ResultMap_Flatten(ResultMap * self);

/** Inserts one instance by its handle; an instance with the same handle is replaced, not merged. */
void ResultMap_InsertInstance(ResultMap * self, const ResultInstance * instance);

/** Inserts every instance of one root. */
void ResultMap_InsertInstances(ResultMap * self, const BSNResultMapVector * instances);

/** Decodes the roots of a summary into a result map and passes a copy to the game side. */
int64_t GameSummary_Decode(GameSummaryContext * self, int32_t request_id, const BSNResultMapVector * data);

}  // namespace sc2
