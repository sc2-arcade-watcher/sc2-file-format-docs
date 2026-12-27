// SPDX-License-Identifier: MIT
// Reference type declarations for StarCraft II build 96921 (generated; do not edit).
// Layouts are exact: packed, gaps spelled out, every size and member offset checked by static_assert.
// Pointers and handles are 64-bit; this header describes the x86-64 client.
// Domain: ui (18 definitions).
#pragma once
#include "base.h"

namespace sc2 {

#pragma pack(push, 1)

// domain: ui
struct CFrameCurveSample {  // 8 bytes (0x8)
    float time;
    float value;
};
static_assert(sizeof(CFrameCurveSample) == 8, "CFrameCurveSample");
static_assert(offsetof(CFrameCurveSample, time) == 0x0, "CFrameCurveSample.time");
static_assert(offsetof(CFrameCurveSample, value) == 0x4, "CFrameCurveSample.value");

// domain: ui
struct CUIEditorLayer {  // 1632 bytes (0x660)
    uint8_t object_header[8];  // object header
    char clayer_base[548];
    uint32_t state_flags;  // bit 0 = session initialised on first command, bit 1 = editor panel activated; further bits gate the info tooltip
    uint32_t frame_sel_count;
    char _pad_234[12];
    void * frame_sel_array;
    char _pad_248[24];
    int32_t grid_spacing;
    char _pad_264[12];
    uint32_t marquee_count;
    char _pad_274[12];
    void * marquee_array;
    char _pad_288[80];
    void * hover_frame;  // frame that the info tooltip describes (unverified)
    int32_t hover_sel_idx;
    char _pad_2E4[12];
    void * info_tooltip;  // info tooltip object
    char _pad_2F8[32];
    uint32_t undo_count;
    char _pad_31C[12];
    void * undo_array;
    int32_t undo_index;
    char _pad_334[84];
    void * editor_panel;
    void * top_panel;
    void * title_label;
    void * collapse_top_button;
    void * explore_file_button;
    void * left_panel;
    void * toggle_grid_button;
    void * toggle_snap_to_grid_button;
    void * align_top_button;
    void * align_left_button;
    void * align_bottom_button;
    void * align_right_button;
    void * align_height_button;
    void * align_width_button;
    void * frame_add_button;
    void * frame_remove_button;
    void * frame_reset_button;
    void * frame_edit_button;
    void * save_selected_button;
    char _pad_420[88];
    void * right_panel;
    void * view_frame_button;
    void * edit_layout_button;
    void * frame_tree_view;
    void * desc_tree_view;
    char _pad_4A0[8];
    void * find_edit;
    void * find_label;
    void * frame_panel;
    void * name_label;
    void * name_edit;
    void * type_label;
    void * type_pulldown;
    void * template_label;
    void * template_edit;
    void * template_pick_button;
    char _pad_4F8[8];
    void * property_list_box;
    char _pad_508[8];
    void * apply_button;
    void * revert_button;
    void * collapse_right_button;
    void * lookup_panel;
    char _pad_530[232];
    void * frame_properties_panel;
    char _pad_620[64];
};
static_assert(sizeof(CUIEditorLayer) == 1632, "CUIEditorLayer");
static_assert(offsetof(CUIEditorLayer, object_header) == 0x0, "CUIEditorLayer.object_header");
static_assert(offsetof(CUIEditorLayer, clayer_base) == 0x8, "CUIEditorLayer.clayer_base");
static_assert(offsetof(CUIEditorLayer, state_flags) == 0x22C, "CUIEditorLayer.state_flags");
static_assert(offsetof(CUIEditorLayer, frame_sel_count) == 0x230, "CUIEditorLayer.frame_sel_count");
static_assert(offsetof(CUIEditorLayer, _pad_234) == 0x234, "CUIEditorLayer._pad_234");
static_assert(offsetof(CUIEditorLayer, frame_sel_array) == 0x240, "CUIEditorLayer.frame_sel_array");
static_assert(offsetof(CUIEditorLayer, _pad_248) == 0x248, "CUIEditorLayer._pad_248");
static_assert(offsetof(CUIEditorLayer, grid_spacing) == 0x260, "CUIEditorLayer.grid_spacing");
static_assert(offsetof(CUIEditorLayer, _pad_264) == 0x264, "CUIEditorLayer._pad_264");
static_assert(offsetof(CUIEditorLayer, marquee_count) == 0x270, "CUIEditorLayer.marquee_count");
static_assert(offsetof(CUIEditorLayer, _pad_274) == 0x274, "CUIEditorLayer._pad_274");
static_assert(offsetof(CUIEditorLayer, marquee_array) == 0x280, "CUIEditorLayer.marquee_array");
static_assert(offsetof(CUIEditorLayer, _pad_288) == 0x288, "CUIEditorLayer._pad_288");
static_assert(offsetof(CUIEditorLayer, hover_frame) == 0x2D8, "CUIEditorLayer.hover_frame");
static_assert(offsetof(CUIEditorLayer, hover_sel_idx) == 0x2E0, "CUIEditorLayer.hover_sel_idx");
static_assert(offsetof(CUIEditorLayer, _pad_2E4) == 0x2E4, "CUIEditorLayer._pad_2E4");
static_assert(offsetof(CUIEditorLayer, info_tooltip) == 0x2F0, "CUIEditorLayer.info_tooltip");
static_assert(offsetof(CUIEditorLayer, _pad_2F8) == 0x2F8, "CUIEditorLayer._pad_2F8");
static_assert(offsetof(CUIEditorLayer, undo_count) == 0x318, "CUIEditorLayer.undo_count");
static_assert(offsetof(CUIEditorLayer, _pad_31C) == 0x31C, "CUIEditorLayer._pad_31C");
static_assert(offsetof(CUIEditorLayer, undo_array) == 0x328, "CUIEditorLayer.undo_array");
static_assert(offsetof(CUIEditorLayer, undo_index) == 0x330, "CUIEditorLayer.undo_index");
static_assert(offsetof(CUIEditorLayer, _pad_334) == 0x334, "CUIEditorLayer._pad_334");
static_assert(offsetof(CUIEditorLayer, editor_panel) == 0x388, "CUIEditorLayer.editor_panel");
static_assert(offsetof(CUIEditorLayer, top_panel) == 0x390, "CUIEditorLayer.top_panel");
static_assert(offsetof(CUIEditorLayer, title_label) == 0x398, "CUIEditorLayer.title_label");
static_assert(offsetof(CUIEditorLayer, collapse_top_button) == 0x3A0, "CUIEditorLayer.collapse_top_button");
static_assert(offsetof(CUIEditorLayer, explore_file_button) == 0x3A8, "CUIEditorLayer.explore_file_button");
static_assert(offsetof(CUIEditorLayer, left_panel) == 0x3B0, "CUIEditorLayer.left_panel");
static_assert(offsetof(CUIEditorLayer, toggle_grid_button) == 0x3B8, "CUIEditorLayer.toggle_grid_button");
static_assert(offsetof(CUIEditorLayer, toggle_snap_to_grid_button) == 0x3C0, "CUIEditorLayer.toggle_snap_to_grid_button");
static_assert(offsetof(CUIEditorLayer, align_top_button) == 0x3C8, "CUIEditorLayer.align_top_button");
static_assert(offsetof(CUIEditorLayer, align_left_button) == 0x3D0, "CUIEditorLayer.align_left_button");
static_assert(offsetof(CUIEditorLayer, align_bottom_button) == 0x3D8, "CUIEditorLayer.align_bottom_button");
static_assert(offsetof(CUIEditorLayer, align_right_button) == 0x3E0, "CUIEditorLayer.align_right_button");
static_assert(offsetof(CUIEditorLayer, align_height_button) == 0x3E8, "CUIEditorLayer.align_height_button");
static_assert(offsetof(CUIEditorLayer, align_width_button) == 0x3F0, "CUIEditorLayer.align_width_button");
static_assert(offsetof(CUIEditorLayer, frame_add_button) == 0x3F8, "CUIEditorLayer.frame_add_button");
static_assert(offsetof(CUIEditorLayer, frame_remove_button) == 0x400, "CUIEditorLayer.frame_remove_button");
static_assert(offsetof(CUIEditorLayer, frame_reset_button) == 0x408, "CUIEditorLayer.frame_reset_button");
static_assert(offsetof(CUIEditorLayer, frame_edit_button) == 0x410, "CUIEditorLayer.frame_edit_button");
static_assert(offsetof(CUIEditorLayer, save_selected_button) == 0x418, "CUIEditorLayer.save_selected_button");
static_assert(offsetof(CUIEditorLayer, _pad_420) == 0x420, "CUIEditorLayer._pad_420");
static_assert(offsetof(CUIEditorLayer, right_panel) == 0x478, "CUIEditorLayer.right_panel");
static_assert(offsetof(CUIEditorLayer, view_frame_button) == 0x480, "CUIEditorLayer.view_frame_button");
static_assert(offsetof(CUIEditorLayer, edit_layout_button) == 0x488, "CUIEditorLayer.edit_layout_button");
static_assert(offsetof(CUIEditorLayer, frame_tree_view) == 0x490, "CUIEditorLayer.frame_tree_view");
static_assert(offsetof(CUIEditorLayer, desc_tree_view) == 0x498, "CUIEditorLayer.desc_tree_view");
static_assert(offsetof(CUIEditorLayer, _pad_4A0) == 0x4A0, "CUIEditorLayer._pad_4A0");
static_assert(offsetof(CUIEditorLayer, find_edit) == 0x4A8, "CUIEditorLayer.find_edit");
static_assert(offsetof(CUIEditorLayer, find_label) == 0x4B0, "CUIEditorLayer.find_label");
static_assert(offsetof(CUIEditorLayer, frame_panel) == 0x4B8, "CUIEditorLayer.frame_panel");
static_assert(offsetof(CUIEditorLayer, name_label) == 0x4C0, "CUIEditorLayer.name_label");
static_assert(offsetof(CUIEditorLayer, name_edit) == 0x4C8, "CUIEditorLayer.name_edit");
static_assert(offsetof(CUIEditorLayer, type_label) == 0x4D0, "CUIEditorLayer.type_label");
static_assert(offsetof(CUIEditorLayer, type_pulldown) == 0x4D8, "CUIEditorLayer.type_pulldown");
static_assert(offsetof(CUIEditorLayer, template_label) == 0x4E0, "CUIEditorLayer.template_label");
static_assert(offsetof(CUIEditorLayer, template_edit) == 0x4E8, "CUIEditorLayer.template_edit");
static_assert(offsetof(CUIEditorLayer, template_pick_button) == 0x4F0, "CUIEditorLayer.template_pick_button");
static_assert(offsetof(CUIEditorLayer, _pad_4F8) == 0x4F8, "CUIEditorLayer._pad_4F8");
static_assert(offsetof(CUIEditorLayer, property_list_box) == 0x500, "CUIEditorLayer.property_list_box");
static_assert(offsetof(CUIEditorLayer, _pad_508) == 0x508, "CUIEditorLayer._pad_508");
static_assert(offsetof(CUIEditorLayer, apply_button) == 0x510, "CUIEditorLayer.apply_button");
static_assert(offsetof(CUIEditorLayer, revert_button) == 0x518, "CUIEditorLayer.revert_button");
static_assert(offsetof(CUIEditorLayer, collapse_right_button) == 0x520, "CUIEditorLayer.collapse_right_button");
static_assert(offsetof(CUIEditorLayer, lookup_panel) == 0x528, "CUIEditorLayer.lookup_panel");
static_assert(offsetof(CUIEditorLayer, _pad_530) == 0x530, "CUIEditorLayer._pad_530");
static_assert(offsetof(CUIEditorLayer, frame_properties_panel) == 0x618, "CUIEditorLayer.frame_properties_panel");
static_assert(offsetof(CUIEditorLayer, _pad_620) == 0x620, "CUIEditorLayer._pad_620");

// domain: ui
struct DescNode {  // 120 bytes (0x78)
    uint8_t object_header[8];  // object header
    uint64_t sibling_prev;  // tagged pointer: previous sibling in the parent's child list
    uint64_t sibling_next;  // tagged pointer: next sibling in the parent's child list
    DescNode * parent;  // parent node (walked by $parent, $layer)
    uint64_t last_child;  // tagged link to the last child; updated on every append
    uint64_t first_child;  // tagged link to the first child, head of the single child list (file nodes under the root)
    void * type_info;  // pre-resolved frame type; its first field is the interned type-name handle
    DescNode * base_desc;  // template inheritance chain (template= attribute)
    uint32_t prop_count;  // property entries set by this node itself
    uint32_t _pad_44;
    uint64_t _pad_48;
    void ** props;  // array of pointers to property entries
    void * name;  // pointer to the frame's name handle; the name string is at +0x18 of that object; null means empty
    uint64_t _pad_60;
    uint64_t _pad_68;
    uint32_t node_state;  // state flag bits
    uint32_t _pad_74;
};
static_assert(sizeof(DescNode) == 120, "DescNode");
static_assert(offsetof(DescNode, object_header) == 0x0, "DescNode.object_header");
static_assert(offsetof(DescNode, sibling_prev) == 0x8, "DescNode.sibling_prev");
static_assert(offsetof(DescNode, sibling_next) == 0x10, "DescNode.sibling_next");
static_assert(offsetof(DescNode, parent) == 0x18, "DescNode.parent");
static_assert(offsetof(DescNode, last_child) == 0x20, "DescNode.last_child");
static_assert(offsetof(DescNode, first_child) == 0x28, "DescNode.first_child");
static_assert(offsetof(DescNode, type_info) == 0x30, "DescNode.type_info");
static_assert(offsetof(DescNode, base_desc) == 0x38, "DescNode.base_desc");
static_assert(offsetof(DescNode, prop_count) == 0x40, "DescNode.prop_count");
static_assert(offsetof(DescNode, _pad_44) == 0x44, "DescNode._pad_44");
static_assert(offsetof(DescNode, _pad_48) == 0x48, "DescNode._pad_48");
static_assert(offsetof(DescNode, props) == 0x50, "DescNode.props");
static_assert(offsetof(DescNode, name) == 0x58, "DescNode.name");
static_assert(offsetof(DescNode, _pad_60) == 0x60, "DescNode._pad_60");
static_assert(offsetof(DescNode, _pad_68) == 0x68, "DescNode._pad_68");
static_assert(offsetof(DescNode, node_state) == 0x70, "DescNode.node_state");
static_assert(offsetof(DescNode, _pad_74) == 0x74, "DescNode._pad_74");

// domain: ui
struct DescPropEntry {  // 32 bytes (0x20)
    uint8_t object_header[8];  // object header
    void * name_signal;  // property name handle; the string is at +0x18 of the handle
    uint16_t flags;  // bit 0 = property is set; bit 4 = bound or reference (binding text kept in a side table) (unverified)
    uint16_t _pad_12;
    uint32_t _pad_14;
    uint64_t value;  // strings: interned handle; numbers: stored inline
};
static_assert(sizeof(DescPropEntry) == 32, "DescPropEntry");
static_assert(offsetof(DescPropEntry, object_header) == 0x0, "DescPropEntry.object_header");
static_assert(offsetof(DescPropEntry, name_signal) == 0x8, "DescPropEntry.name_signal");
static_assert(offsetof(DescPropEntry, flags) == 0x10, "DescPropEntry.flags");
static_assert(offsetof(DescPropEntry, _pad_12) == 0x12, "DescPropEntry._pad_12");
static_assert(offsetof(DescPropEntry, _pad_14) == 0x14, "DescPropEntry._pad_14");
static_assert(offsetof(DescPropEntry, value) == 0x18, "DescPropEntry.value");

// domain: ui
enum class EAnimationDirection : uint32_t {
    EAnimDir_Both = 0x0,
    EAnimDir_Forward = 0x1,
    EAnimDir_Reverse = 0x2,
};
static_assert(sizeof(EAnimationDirection) == 4, "EAnimationDirection");

// domain: ui
enum class EAnimationEasing : uint32_t {
    EAnimEase_Auto = 0x0,
    EAnimEase_Linear = 0x1,
    EAnimEase_Slow = 0x2,
    EAnimEase_Fast = 0x3,
    EAnimEase_Smooth = 0x4,
    EAnimEase_Step = 0x5,
    EAnimEase_Slower = 0x6,
    EAnimEase_Faster = 0x7,
};
static_assert(sizeof(EAnimationEasing) == 4, "EAnimationEasing");

// domain: ui
enum class EAnimationEndAction : uint32_t {
    EAnimEnd_Stop = 0x0,
    EAnimEnd_Pause = 0x1,
    EAnimEnd_Clamp = 0x2,
    EAnimEnd_Loop = 0x3,
    EAnimEnd_PingPong = 0x4,
    EAnimEnd_Reset = 0x5,
};
static_assert(sizeof(EAnimationEndAction) == 4, "EAnimationEndAction");

// domain: ui
enum class EAnimationEventAction : uint32_t {
    EAA_Play = 0x0,
    EAA_Stop = 0x1,
    EAA_Pause = 0x2,
    EAA_ToggleDirection = 0x3,
    EAA_RefreshBaseValue = 0x4,
    EAA_Reset = 0x5,
    EAA_TogglePause = 0x6,
    EAA_DirectionForward = 0x7,
    EAA_DirectionReverse = 0x8,
    EAA_Restart = 0x9,
    EAA_Breakpoint = 0xA,
};
static_assert(sizeof(EAnimationEventAction) == 4, "EAnimationEventAction");

// domain: ui
enum class EAnimationFlags : uint32_t {
    EAnimFlag_Log = 0x1,
    EAnimFlag_NoEventsWhileHidden = 0x2,
    EAnimFlag_Disabled = 0x4,
};
static_assert(sizeof(EAnimationFlags) == 4, "EAnimationFlags");

// domain: ui
enum class EDataRefOp : uint32_t {
    DataRefOp_Add = 0x0,
    DataRefOp_Sub = 0x1,
    DataRefOp_Mul = 0x2,
    DataRefOp_Div = 0x3,
};
static_assert(sizeof(EDataRefOp) == 4, "EDataRefOp");

// domain: ui
enum class EStyleFlags : uint16_t {
    StyleFlag_Shadow = 0x1,
    StyleFlag_Glow = 0x2,
    StyleFlag_InlineJustification = 0x4,
    StyleFlag_Uppercase = 0x8,
    StyleFlag_TightGradient = 0x10,
    StyleFlag_Outline = 0x20,
    StyleFlag_Bold = 0x40,
    StyleFlag_Italic = 0x80,
    StyleFlag_HintingOff = 0x100,
    StyleFlag_HintingNative = 0x200,
    StyleFlag_HintingAuto = 0x400,
    StyleFlag_HintStyleNormal = 0x1000,
    StyleFlag_HintStyleLight = 0x2000,
    StyleFlag_HintStyleLCD = 0x4000,
    StyleFlag_HintStyleLCDVertical = 0x8000,
};
static_assert(sizeof(EStyleFlags) == 2, "EStyleFlags");

// domain: ui
enum class ETextMarkupFilter : uint64_t {
    TMF_Strip_c = 0x1,
    TMF_Strip_n = 0x2,
    TMF_Strip_w = 0x4,
    TMF_Strip_u = 0x8,
    TMF_Strip_a = 0x10,
    TMF_Strip_ul_li = 0x20,
    TMF_Strip_h = 0x40,
    TMF_Strip_img = 0x80,
    TMF_Strip_s = 0x100,
    TMF_Strip_ignore = 0x200,
    TMF_Strip_d = 0x400,
    TMF_Strip_info = 0x800,
    TMF_Strip_sp = 0x1000,
    TMF_Strip_k = 0x2000,
    TMF_Strip_up = 0x4000,
    TMF_Strip_param = 0x8000,
    TMF_Strip_lang = 0x10000,
    TMF_STRIP_ALL_MASK = 0x1FFFF,
    TMF_Ignore_c = 0x100000,
    TMF_Ignore_n = 0x200000,
    TMF_Ignore_w = 0x400000,
    TMF_Ignore_u = 0x800000,
    TMF_Ignore_a = 0x1000000,
    TMF_Ignore_ul_li = 0x2000000,
    TMF_Ignore_h = 0x4000000,
    TMF_Ignore_img = 0x8000000,
    TMF_Ignore_s = 0x10000000,
    TMF_Ignore_ignore = 0x20000000,
    TMF_Ignore_d = 0x40000000,
    TMF_Ignore_info = 0x80000000,
    TMF_Ignore_sp = 0x100000000,
    TMF_Ignore_k = 0x200000000,
    TMF_Ignore_up = 0x400000000,
    TMF_Ignore_param = 0x800000000,
    TMF_Ignore_lang = 0x1000000000,
    TMF_IGNORE_ALL_MASK = 0x1FFFF00000,
};
static_assert(sizeof(ETextMarkupFilter) == 8, "ETextMarkupFilter");

// domain: ui
enum class ETextMarkupParserState : uint32_t {
    TMPS_Text = 0x0,
    TMPS_Entity = 0x1,
    TMPS_SkipToGt = 0x2,
    TMPS_AfterLt = 0x3,
    TMPS_InTag = 0x4,
    TMPS_TagName = 0x5,
    TMPS_SelfClose = 0x6,
    TMPS_CloseTagName = 0x7,
    TMPS_AttrName = 0x8,
    TMPS_ExpectEquals = 0x9,
    TMPS_ExpectQuote = 0xA,
    TMPS_AttrValue = 0xB,
};
static_assert(sizeof(ETextMarkupParserState) == 4, "ETextMarkupParserState");

// domain: ui
enum class ETextTag : uint32_t {
    TextTag_Style = 0x0,
    TextTag_Anchor = 0x1,
    TextTag_Newline = 0x2,
    TextTag_Color = 0x3,
    TextTag_DataRef = 0x4,
    TextTag_UList = 0x5,
    TextTag_ListItem = 0x6,
    TextTag_Image = 0x7,
    TextTag_Highlight = 0x8,
    TextTag_NoWrap = 0x9,
    TextTag_Hotkey = 0xA,
    TextTag_Underline = 0xB,
    TextTag_Space = 0xC,
    TextTag_Ignore = 0xD,
    TextTag_Up = 0xE,
    TextTag_Info = 0xF,
    TextTag_Param = 0x10,
    TextTag_Lang = 0x11,
    TextTag_COUNT = 0x12,
};
static_assert(sizeof(ETextTag) == 4, "ETextTag");

// domain: ui
enum class ETextTagEvent : uint32_t {
    TextTagEvent_Open = 0x0,
    TextTagEvent_Close = 0x1,
    TextTagEvent_SelfClose = 0x2,
};
static_assert(sizeof(ETextTagEvent) == 4, "ETextTagEvent");

// domain: ui
struct TextMarkupConstant {  // 64 bytes (0x40)
    SSOString24 name;
    SSOString24 value;
    char _pad_30[16];
};
static_assert(sizeof(TextMarkupConstant) == 64, "TextMarkupConstant");
static_assert(offsetof(TextMarkupConstant, name) == 0x0, "TextMarkupConstant.name");
static_assert(offsetof(TextMarkupConstant, value) == 0x18, "TextMarkupConstant.value");
static_assert(offsetof(TextMarkupConstant, _pad_30) == 0x30, "TextMarkupConstant._pad_30");

// domain: ui
struct TextMarkupSink {  // 96 bytes (0x60)
    uint8_t object_header[8];  // object header
    uint64_t filterMask;  // ETextMarkupFilter; written from the caller's mask at the start of every parse
    uint8_t text[24];
    uint8_t _pad_28[16];
    uint32_t validatorStack;
    uint32_t remainingLength;
    uint32_t constantCount;
    uint8_t _pad_44[12];
    void * constants;
    uint8_t suppressText;
    uint8_t _pad_59[7];
};
static_assert(sizeof(TextMarkupSink) == 96, "TextMarkupSink");
static_assert(offsetof(TextMarkupSink, object_header) == 0x0, "TextMarkupSink.object_header");
static_assert(offsetof(TextMarkupSink, filterMask) == 0x8, "TextMarkupSink.filterMask");
static_assert(offsetof(TextMarkupSink, text) == 0x10, "TextMarkupSink.text");
static_assert(offsetof(TextMarkupSink, _pad_28) == 0x28, "TextMarkupSink._pad_28");
static_assert(offsetof(TextMarkupSink, validatorStack) == 0x38, "TextMarkupSink.validatorStack");
static_assert(offsetof(TextMarkupSink, remainingLength) == 0x3C, "TextMarkupSink.remainingLength");
static_assert(offsetof(TextMarkupSink, constantCount) == 0x40, "TextMarkupSink.constantCount");
static_assert(offsetof(TextMarkupSink, _pad_44) == 0x44, "TextMarkupSink._pad_44");
static_assert(offsetof(TextMarkupSink, constants) == 0x50, "TextMarkupSink.constants");
static_assert(offsetof(TextMarkupSink, suppressText) == 0x58, "TextMarkupSink.suppressText");
static_assert(offsetof(TextMarkupSink, _pad_59) == 0x59, "TextMarkupSink._pad_59");

// domain: ui
struct TextTagAttr {  // 32 bytes (0x20)
    StrView name;
    StrView value;
};
static_assert(sizeof(TextTagAttr) == 32, "TextTagAttr");
static_assert(offsetof(TextTagAttr, name) == 0x0, "TextTagAttr.name");
static_assert(offsetof(TextTagAttr, value) == 0x10, "TextTagAttr.value");

#pragma pack(pop)

}  // namespace sc2
