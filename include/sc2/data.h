// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: data (3 definitions).
#pragma once
#include "base.h"
#include "engine.h"
#include "ui.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: data
struct CVariable {  // 72 bytes (0x48)
    uint8_t object_header[8];  // object header
    SSOString16 name;  // variable name (SSO capacity 8, heap for long names)
    uint32_t name_hash;  // registry bucket key
    uint32_t _pad_1C;
    void * hash_next;  // intrusive hash-bucket list (bit 0 = sentinel); node offset = 32
    uint16_t typeId;  // 0 = bool / int, 6 = string; bit 0x10 = registered
    uint16_t observerTypeId;
    uint32_t _pad_2C;
    void * pChangeCallback;
    uint32_t regFlags;  // 1 = register in the registry
    uint32_t _pad_3C;
    void * observerListHead;  // head of the change-observer list
};
static_assert(sizeof(CVariable) == 72, "CVariable");
static_assert(offsetof(CVariable, object_header) == 0x0, "CVariable.object_header");
static_assert(offsetof(CVariable, name) == 0x8, "CVariable.name");
static_assert(offsetof(CVariable, name_hash) == 0x18, "CVariable.name_hash");
static_assert(offsetof(CVariable, _pad_1C) == 0x1C, "CVariable._pad_1C");
static_assert(offsetof(CVariable, hash_next) == 0x20, "CVariable.hash_next");
static_assert(offsetof(CVariable, typeId) == 0x28, "CVariable.typeId");
static_assert(offsetof(CVariable, observerTypeId) == 0x2A, "CVariable.observerTypeId");
static_assert(offsetof(CVariable, _pad_2C) == 0x2C, "CVariable._pad_2C");
static_assert(offsetof(CVariable, pChangeCallback) == 0x30, "CVariable.pChangeCallback");
static_assert(offsetof(CVariable, regFlags) == 0x38, "CVariable.regFlags");
static_assert(offsetof(CVariable, _pad_3C) == 0x3C, "CVariable._pad_3C");
static_assert(offsetof(CVariable, observerListHead) == 0x40, "CVariable.observerListHead");

// domain: data
struct CVariableT_string {  // 136 bytes (0x88)
    CVariable base;
    void * pOnChange;
    void * pParseFn;
    void * pSerializeFn;
    SSOString16 defaultValue;  // SSO string (16 bytes)
    SSOString16 currentValue;  // SSO string (16 bytes)
    void * contextListHead;
};
static_assert(sizeof(CVariableT_string) == 136, "CVariableT_string");
static_assert(offsetof(CVariableT_string, base) == 0x0, "CVariableT_string.base");
static_assert(offsetof(CVariableT_string, pOnChange) == 0x48, "CVariableT_string.pOnChange");
static_assert(offsetof(CVariableT_string, pParseFn) == 0x50, "CVariableT_string.pParseFn");
static_assert(offsetof(CVariableT_string, pSerializeFn) == 0x58, "CVariableT_string.pSerializeFn");
static_assert(offsetof(CVariableT_string, defaultValue) == 0x60, "CVariableT_string.defaultValue");
static_assert(offsetof(CVariableT_string, currentValue) == 0x70, "CVariableT_string.currentValue");
static_assert(offsetof(CVariableT_string, contextListHead) == 0x80, "CVariableT_string.contextListHead");

// domain: data
struct XmlEntityPair {  // 32 bytes (0x20)
    StrView name;
    StrView ch;
};
static_assert(sizeof(XmlEntityPair) == 32, "XmlEntityPair");
static_assert(offsetof(XmlEntityPair, name) == 0x0, "XmlEntityPair.name");
static_assert(offsetof(XmlEntityPair, ch) == 0x10, "XmlEntityPair.ch");

#pragma pack(pop)

}  // namespace sc2
