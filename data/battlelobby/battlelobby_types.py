# SPDX-License-Identifier: MIT
"""Wire schema of Battlenet::Event::S2GameEngine::OnlineStartGameRequest, from BSN builds 94137, 96883, 96921.

Generated from the raw Battlenet protocol type catalogs of the three builds (see battlelobby-schema.md).

PROTOCOL_TYPES[build] maps a native BSN typeId to an s2protocol typeinfo
tuple for s2protocol's BitPackedDecoder. DynArray wrappers keep their own ID
and carry the wrapped type; String lengths include the codec's +2 bits.
PROTOCOL_ALIASES maps a build to the build whose schema it decodes
identically (native IDs differ, the wire shape does not).
"""

ROOT_NAME = 'Battlenet::Event::S2GameEngine::OnlineStartGameRequest'

PROTOCOL_SOURCE_HASHES = {
    94137: '69c44999b209c4f2965c49be749a53f1a454d774e3733c497f2271ee0fc92b7f',
    96883: '520a9c28cc1c39856cba83dbdc2c1896c393853f198aec7a2cb87283d431a75f',
    96921: 'd24b9617f70f2b3464ce4f2662f9013af89178a885179198b3ed41c47cfd061c',
}

PROTOCOL_ROOTS = {
    94137: 8108,
    96883: 8162,
}

PROTOCOL_ALIASES = {
    96921: 96883,
}

PROTOCOL_TYPES = {
    94137: {
        5: ('_blob', [(0, 8)]),  # Battlenet::Account::NamePart
        6: ('_blob', [(0, 8)]),  # Battlenet::Account::NamePart
        160: ('_struct', [[('m_nameSpace', 163, 0), ('m_id', 164, 1)]]),  # Battlenet::Attribute::DefinitionHandle
        161: ('_bool', []),
        163: ('_int', [(0, 32)]),  # Battlenet::u32
        164: ('_int', [(0, 32)]),  # Battlenet::u32
        166: ('_struct', [[('m_handle', 160, 0), ('m_hidden', 161, 1)]]),  # Battlenet::Attribute::VisibilityOverride
        169: ('_struct', [[('m_nameSpace', 163, 0), ('m_id', 164, 1)]]),  # Battlenet::Attribute::DefinitionHandle
        170: ('_choice', [(0, 1), {0: ('AllSlots', 172), 1: ('PerSlot', 173)}]),  # Battlenet::Attribute::IndexRestriction::Data
        172: ('_struct', [[('m_byIndex', 174, 0)]]),  # Battlenet::Attribute::IndexRestriction::Data::AllSlots
        173: ('_struct', [[('m_bySlot', 175, 0)]]),  # Battlenet::Attribute::IndexRestriction::Data::PerSlot
        174: ('_bitarray', [(0, 11)]),  # Battlenet::Attribute::IndexBitfield
        175: ('_array', [(0, 5), 176]),
        176: ('_bitarray', [(0, 11)]),  # Battlenet::Attribute::IndexBitfield
        178: ('_struct', [[('m_handle', 169, 0), ('m_data', 170, 1)]]),  # Battlenet::Attribute::IndexRestriction
        180: ('_struct', [[('m_nameSpace', 163, 0), ('m_id', 164, 1)]]),  # Battlenet::Attribute::DefinitionHandle
        181: ('_bitarray', [(0, 11)]),  # Battlenet::Attribute::IndexBitfield
        182: ('_array', [(0, 5), 183]),
        183: ('_struct', [[('m_scope', 185, 0), ('m_id', 186, 1)]]),  # Battlenet::Permission::Handle
        185: ('_fourcc', []),  # Battlenet::Permission::Scope
        186: ('_int', [(0, 64)]),  # Battlenet::u64
        189: ('_struct', [[('m_handle', 180, 0), ('m_indexes', 181, 1), ('m_requiredPermissions', 182, 2)]]),  # Battlenet::Attribute::PermissionRestriction
        193: ('_fourcc', []),  # Battlenet::Attribute::EntryCode
        195: ('_int', [(0, 6)]),  # Battlenet::Attribute::VisualFileIndex
        196: ('_int', [(0, 16)]),  # Battlenet::u16
        197: ('_int', [(0, 16)]),  # Battlenet::u16
        198: ('_int', [(0, 16)]),  # Battlenet::u16
        199: ('_int', [(0, 16)]),  # Battlenet::u16
        202: ('_optional', [205]),
        203: ('_int', [(0, 6)]),  # Battlenet::Attribute::StringFileIndex
        204: ('_int', [(0, 16)]),  # Battlenet::u16
        205: ('_int', [(0, 32)]),  # Battlenet::u32
        208: ('_blob', [(40, 0)]),  # Battlenet::Cache::Handle
        210: ('_fourcc', []),  # Battlenet::Locale::Id
        211: ('_array', [(0, 6), 208]),  # Battlenet::Attribute::StringFileTable
        214: ('_struct', [[('m_locale', 210, 0), ('m_stringFileTable', 211, 1)]]),  # Battlenet::Attribute::LocaleTableEntry
        216: ('_optional', [219]),
        217: ('_optional', [220]),
        218: ('_optional', [221]),
        219: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        220: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        221: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        228: ('_blob', [(0, 8)]),  # Battlenet::BattlePay::LicenseName
        231: ('_fourcc', []),  # Battlenet::Attribute::EntryCode
        232: ('_struct', [[('m_text', 216, 0), ('m_tip', 217, 1), ('m_art', 218, 2)]]),  # Battlenet::Attribute::Visual
        233: ('_array', [(0, 3), 234]),
        234: ('_struct', [[('m_attributeValue', 228, 1)]]),  # Battlenet::Attribute::Requirement
        236: ('_struct', [[('m_code', 231, 0), ('m_visual', 232, 1), ('m_requirements', 233, 2)]]),  # Battlenet::Attribute::Entry
        238: ('_int', [(0, 5)]),  # Battlenet::Attribute::Scope::Enum
        239: ('_struct', [[('m_nameSpace', 163, 0), ('m_id', 164, 1)]]),  # Battlenet::Attribute::DefinitionHandle
        241: ('_struct', [[('m_scope', 238, 0), ('m_definitionHandle', 239, 1)]]),  # Battlenet::Attribute::Address
        242: ('_array', [(0, 11), 193]),  # Battlenet::Attribute::EntryCodeList
        244: ('_struct', [[('m_address', 241, 0), ('m_set', 242, 1)]]),  # Battlenet::Attribute::Parent
        246: ('_int', [(0, 10)]),  # Battlenet::Attribute::Index
        247: ('_bool', []),
        250: ('_struct', [[('m_index', 246, 0), ('m_baked', 247, 1)]]),  # Battlenet::Attribute::NearInstance
        252: ('_struct', [[('m_index', 246, 0), ('m_baked', 247, 1)]]),  # Battlenet::Attribute::NearInstanceList::Game
        253: ('_array', [(0, 5), 250]),  # Battlenet::Attribute::NearInstanceList::Slot
        282: ('_struct', [[('m_nameSpace', 163, 0), ('m_id', 164, 1)]]),  # Battlenet::Attribute::DefinitionHandle
        283: ('_choice', [(0, 8), {0: ('game', 252), 1: ('slot', 253)}]),  # Battlenet::Attribute::NearInstanceList
        285: ('_struct', [[('m_definitionHandle', 282, 0), ('m_data', 283, 1)]]),  # Battlenet::Attribute::Instance
        287: ('_struct', [[('m_nameSpace', 163, 0), ('m_id', 164, 1)]]),  # Battlenet::Attribute::DefinitionHandle
        288: ('_array', [(0, 11), 236]),  # Battlenet::Attribute::EntryList
        289: ('_struct', [[('m_text', 216, 0), ('m_tip', 217, 1), ('m_art', 218, 2)]]),  # Battlenet::Attribute::Visual
        290: ('_array', [(0, 5), 244]),  # Battlenet::Attribute::ParentList
        291: ('_int', [(0, 5)]),  # Battlenet::Attribute::Arbitration::Enum
        292: ('_int', [(0, 5)]),  # Battlenet::Attribute::Visibility::Enum
        293: ('_int', [(0, 5)]),  # Battlenet::Attribute::Access::Enum
        294: ('_int', [(0, 32)]),  # Battlenet::Attribute::Flags::Ints
        295: ('_choice', [(0, 8), {0: ('game', 252), 1: ('slot', 253)}]),  # Battlenet::Attribute::NearInstanceList
        296: ('_int', [(0, 9)]),  # Battlenet::Attribute::SortOrder
        298: ('_struct', [[('m_handle', 287, 0), ('m_table', 288, 1), ('m_visual', 289, 2), ('m_parents', 290, 3), ('m_arbitration', 291, 4), ('m_visibility', 292, 5), ('m_access', 293, 6), ('m_flags', 294, 7), ('m_defaults', 295, 8), ('m_sortOrder', 296, 9)]]),  # Battlenet::Attribute::Definition
        309: ('_blob', [(40, 0)]),  # Battlenet::Cache::Handle
        311: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        312: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        313: ('_optional', [323]),
        314: ('_optional', [324]),
        315: ('_int', [(1, 4)]),  # Battlenet::Attribute::MaxPlayers
        316: ('_int', [(0, 5)]),  # Battlenet::Attribute::Scope::Enum
        317: ('_array', [(0, 9), 285]),  # Battlenet::Attribute::InstanceList
        318: ('_array', [(0, 6), 309]),  # Battlenet::Attribute::VisualFileTable
        319: ('_array', [(0, 5), 214]),  # Battlenet::Attribute::LocaleTable
        320: ('_array', [(0, 8), 166]),  # Battlenet::Attribute::VisibilityOverrideList
        321: ('_array', [(0, 8), 178]),  # Battlenet::Attribute::IndexRestrictionList
        322: ('_array', [(0, 9), 189]),  # Battlenet::Attribute::PermissionRestrictionList
        323: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        324: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        855: ('_int', [(0, 8)]),  # Battlenet::u8
        856: ('_fourcc', []),  # Battlenet::Program::Id
        857: ('_int', [(0, 32)]),  # Battlenet::u32
        858: ('_int', [(0, 64)]),  # Battlenet::u64
        863: ('_int', [(0, 32)]),  # Battlenet::u32
        864: ('_int', [(0, 64)]),  # Battlenet::u64
        945: ('_int', [(0, 32)]),  # Battlenet::u32
        946: ('_int', [(0, 32)]),  # Battlenet::u32
        948: ('_fourcc', []),  # Battlenet::S2Map::Label
        976: ('_struct', [[('m_clientId', 990, -24), ('m_playerScope', 991, -23), ('m_toonHandle', 992, -22), ('m_toonName', 993, -21), ('m_talkerInfo', 994, -20), ('m_talkerNetworkId', 995, -19), ('m_voiceSessionId', 996, -18), ('m_profileAddress', 997, -17), ('m_relevantPermissions', 998, -16), ('m_rating', 999, -15), ('m_clanTag', 1000, -14), ('m_clanLogo', 1001, -13), ('m_highestLeague', 1002, -12), ('m_clientBuildVersion', 1003, -11), ('m_resourceAccess', 1004, -10), ('m_sharedPlayerInfo', 1005, -9), ('m_accountNickname', 1006, -8), ('m_scaledRating', 1007, -7), ('m_trophyDefinitionId', 1008, -6), ('m_gameLeague', 1009, -5), ('m_terranLeague', 1010, -4), ('m_protossLeague', 1011, -3), ('m_zergLeague', 1012, -2), ('m_randomLeague', 1013, -1)]]),  # Battlenet::Client::S2GameDefines::ClientInfo
        977: ('_int', [(0, 32)]),  # Battlenet::u32
        978: ('_int', [(0, 32)]),  # Battlenet::u32
        979: ('_int', [(-2147483648, 32)]),  # Battlenet::s32
        985: ('_int', [(0, 8)]),  # Battlenet::u8
        986: ('_fourcc', []),  # Battlenet::Program::Id
        987: ('_int', [(0, 32)]),  # Battlenet::u32
        988: ('_int', [(0, 16)]),  # Battlenet::u16
        989: ('_struct', [[('m_scope', 1038, -3), ('m_mmr', 1039, -2), ('m_seasonRating', 1040, -1)]]),  # Battlenet::Client::S2GameDefines::LadderStats
        990: ('_int', [(0, 32)]),  # Battlenet::u32
        991: ('_int', [(0, 5)]),  # Battlenet::Attribute::Scope::Enum
        992: ('_struct', [[('m_region', 855, 0), ('m_programId', 856, 1), ('m_realm', 857, 2), ('m_id', 858, 3)]]),  # Battlenet::Toon::Handle
        993: ('_struct', [[('m_region', 1041, 0), ('m_programId', 1042, 1), ('m_realm', 1043, 2), ('m_name', 1044, 3)]]),  # Battlenet::Toon::FullName
        994: ('_struct', [[('m_enabled', 1045, -2), ('m_id', 1046, -1)]]),  # Battlenet::Client::ComSat::TalkerInfo
        995: ('_int', [(0, 8)]),  # Battlenet::u8
        996: ('_int', [(0, 64)]),  # Battlenet::u64
        997: ('_struct', [[('m_label', 863, 0), ('m_id', 864, 1)]]),  # Battlenet::Profile::RecordAddress
        998: ('_array', [(0, 31), 1047]),  # Battlenet::Permission::HandleList
        999: ('_optional', [1023]),
        1000: ('_optional', [1024]),
        1001: ('_optional', [1025]),
        1002: ('_optional', [1026]),
        1003: ('_optional', [1027]),
        1004: ('_bitarray', [(0, 13)]),  # Battlenet::S2Map::ResourceAccessListBits
        1005: ('_choice', [(0, 1), {0: ('infoS2', 1050), 1: ('infoHero', 1051)}]),  # Battlenet::S2Game::SharedPlayerInfo
        1006: ('_optional', [1030]),
        1007: ('_optional', [1031]),
        1008: ('_optional', [1032]),
        1009: ('_optional', [1033]),
        1010: ('_optional', [1034]),
        1011: ('_optional', [1035]),
        1012: ('_optional', [1036]),
        1013: ('_optional', [1037]),
        1023: ('_real64', []),  # Battlenet::Ladder::Rating
        1024: ('_blob', [(0, 5)]),  # Battlenet::Club::ClubTag
        1025: ('_blob', [(40, 0)]),  # Battlenet::Cache::Handle
        1026: ('_int', [(0, 8)]),  # Battlenet::u8
        1027: ('_int', [(0, 32)]),  # Battlenet::u32
        1030: ('_blob', [(0, 7)]),  # Battlenet::Account::Nickname
        1031: ('_int', [(-2147483648, 32)]),  # Battlenet::s32
        1032: ('_int', [(0, 32)]),  # Battlenet::u32
        1033: ('_int', [(0, 8)]),  # Battlenet::u8
        1034: ('_int', [(0, 8)]),  # Battlenet::u8
        1035: ('_int', [(0, 8)]),  # Battlenet::u8
        1036: ('_int', [(0, 8)]),  # Battlenet::u8
        1037: ('_int', [(0, 8)]),  # Battlenet::u8
        1038: ('_int', [(0, 5)]),  # Battlenet::Attribute::Scope::Enum
        1039: ('_real32', []),
        1040: ('_optional', [1052]),
        1041: ('_int', [(0, 8)]),  # Battlenet::u8
        1042: ('_fourcc', []),  # Battlenet::Program::Id
        1043: ('_int', [(0, 32)]),  # Battlenet::u32
        1044: ('_blob', [(2, 7)]),  # Battlenet::Toon::Name
        1045: ('_bool', []),
        1046: ('_struct', [[('m_id', 1059, -1)]]),  # Battlenet::Client::ComSat::TalkerId
        1047: ('_struct', [[('m_scope', 185, 0), ('m_id', 186, 1)]]),  # Battlenet::Permission::Handle
        1050: ('_struct', [[('m_combinedRaceLevels', 1055, -2), ('m_isSilenced', 1056, -1)]]),  # Battlenet::S2Game::SharedPlayerInfo::InfoS2
        1051: ('_struct', [[('m_isSilenced', 1057, -2), ('m_partyAddress', 1058, -1)]]),  # Battlenet::S2Game::SharedPlayerInfo::InfoHero
        1052: ('_real32', []),
        1055: ('_optional', [1061]),
        1056: ('_bool', []),
        1057: ('_bool', []),
        1058: ('_optional', [1062]),
        1059: ('_choice', [(0, 2), {0: ('invalid', 1063), 1: ('datagramConnectionEndPoint', 1064), 2: ('stream', 1065)}]),  # Battlenet::Client::ComSat::TalkerId::Id
        1061: ('_int', [(0, 32)]),  # Battlenet::u32
        1062: ('_struct', [[('m_id', 1069, -2), ('m_sunkenLabel', 1070, -1)]]),  # Battlenet::S2Game::PartyAddress
        1063: ('_null', []),  # Battlenet::Client::ComSat::TalkerId::Id::Invalid
        1064: ('_struct', [[('m_endPoint', 1067, -1)]]),  # Battlenet::Client::ComSat::TalkerId::Id::DatagramConnectionEndPoint
        1065: ('_struct', [[('m_id', 1068, -1)]]),  # Battlenet::Client::ComSat::TalkerId::Id::Stream
        1067: ('_struct', [[('m_id', 1073, -1)]]),  # Battlenet::Client::DatagramConnection::EndPoint
        1068: ('_int', [(0, 8)]),  # Battlenet::u8
        1069: ('_int', [(0, 32)]),  # Battlenet::u32
        1070: ('_int', [(0, 32)]),  # Battlenet::u32
        1073: ('_choice', [(0, 0), {0: ('playerTarget', 1075)}]),  # Battlenet::Client::DatagramConnection::EndPoint::Id
        1075: ('_struct', [[('m_playerTarget', 1076, -1)]]),  # Battlenet::Client::DatagramConnection::EndPoint::Id::PlayerTarget
        1076: ('_choice', [(0, 3), {0: ('presenceId', 1078), 1: ('toonName', 1079), 2: ('accountMail', 1080), 3: ('accountId', 1081), 4: ('profileRecordAddress', 1082), 5: ('toonHandle', 1083)}]),  # Battlenet::Client::Defines::PlayerTarget
        1078: ('_int', [(0, 32)]),  # Battlenet::Client::Defines::PlayerTarget::PresenceId
        1079: ('_struct', [[('m_region', 1041, 0), ('m_programId', 1042, 1), ('m_realm', 1043, 2), ('m_name', 1044, 3)]]),  # Battlenet::Client::Defines::PlayerTarget::ToonName
        1080: ('_blob', [(3, 9)]),  # Battlenet::Client::Defines::PlayerTarget::AccountMail
        1081: ('_int', [(0, 32)]),  # Battlenet::Client::Defines::PlayerTarget::AccountId
        1082: ('_struct', [[('m_label', 863, 0), ('m_id', 864, 1)]]),  # Battlenet::Client::Defines::PlayerTarget::ProfileRecordAddress
        1083: ('_struct', [[('m_region', 855, 0), ('m_programId', 856, 1), ('m_realm', 857, 2), ('m_id', 858, 3)]]),  # Battlenet::Client::Defines::PlayerTarget::ToonHandle
        1203: ('_int', [(0, 32)]),  # Battlenet::u32
        1239: ('_int', [(0, 32)]),  # Battlenet::u32
        1240: ('_int', [(0, 32)]),  # Battlenet::u32
        2158: ('_int', [(0, 6)]),  # Battlenet::S2Map::VariantIndex
        2159: ('_fourcc', []),  # Battlenet::Attribute::EntryCode
        2160: ('_array', [(0, 3), 2162]),
        2162: ('_struct', [[('m_handle', 2164, 0), ('m_type', 2165, 1)]]),  # Battlenet::S2Map::LinkEntry
        2164: ('_struct', [[('m_id', 945, 0), ('m_version', 946, 1)]]),  # Battlenet::S2Map::Handle
        2165: ('_int', [(0, 4)]),  # Battlenet::S2Map::LinkEntryType::Enum
        3377: ('_blob', [(40, 0)]),  # Battlenet::Cache::Handle
        3907: ('_int', [(0, 8)]),  # Battlenet::u8
        3908: ('_int', [(0, 8)]),  # Battlenet::u8
        3944: ('_struct', [[('m_key', 3946, -2), ('m_values', 3947, -1)]]),  # Battlenet::Unlockable::Override
        3946: ('_int', [(0, 32)]),  # Battlenet::u32
        3947: ('_array', [(0, 11), 3948]),
        3948: ('_int', [(0, 32)]),  # Battlenet::u32
        4010: ('_int', [(0, 32)]),  # Battlenet::u32
        4011: ('_array', [(0, 11), 4040]),  # Battlenet::Unlockable::HandleList
        4012: ('_array', [(0, 11), 3944]),  # Battlenet::Unlockable::OverrideList
        4023: ('_int', [(0, 6)]),  # Battlenet::S2Map::VariantIndex
        4024: ('_fourcc', []),  # Battlenet::Attribute::EntryCode
        4025: ('_array', [(0, 6), 4037]),
        4037: ('_struct', [[('m_handle', 2164, 0), ('m_type', 2165, 1)]]),  # Battlenet::S2Map::LinkEntry
        4040: ('_struct', [[('m_program', 4057, -3), ('m_tag', 4058, -2), ('m_index', 4059, -1)]]),  # Battlenet::Unlockable::Handle
        4043: ('_int', [(0, 64)]),  # Battlenet::u64
        4044: ('_int', [(0, 64)]),  # Battlenet::u64
        4057: ('_fourcc', []),  # Battlenet::Program::Id
        4058: ('_fourcc', []),  # Battlenet::Unlockable::Tag
        4059: ('_int', [(0, 32)]),  # Battlenet::u32
        4060: ('_int', [(0, 32)]),  # Battlenet::u32
        4061: ('_array', [(1, 2), 4066]),  # Battlenet::S2Game::BrutalPlusRetryMutations
        4062: ('_fourcc', []),  # Battlenet::Attribute::EntryCode
        4063: ('_int', [(0, 32)]),  # Battlenet::u32
        4066: ('_int', [(0, 32)]),  # Battlenet::u32
        4561: ('_blob', [(40, 0)]),  # Battlenet::Cache::Handle
        4562: ('_blob', [(0, 8)]),  # Battlenet::BattlePay::LicenseName
        4564: ('_struct', [[('m_clientId', 4010, -3), ('m_handleList', 4011, -2), ('m_overrides', 4012, -1)]]),  # Battlenet::Client::S2GameDefines::ClientUnlockableInfo
        4565: ('_struct', [[('m_clientId', 4568, -2), ('m_licenses', 4569, -1)]]),  # Battlenet::Client::S2GameDefines::ClientLicenses
        4568: ('_int', [(0, 32)]),  # Battlenet::u32
        4569: ('_array', [(0, 16), 1203]),  # Battlenet::License::IdList
        7102: ('_int', [(0, 16)]),  # Battlenet::u16
        7103: ('_int', [(0, 16)]),  # Battlenet::u16
        7105: ('_array', [(0, 6), 309]),  # Battlenet::Attribute::VisualFileTable
        7106: ('_array', [(0, 5), 214]),  # Battlenet::Attribute::LocaleTable
        7107: ('_array', [(0, 4), 7160]),  # Battlenet::S2Map::ScreenshotList
        7108: ('_array', [(0, 4), 7160]),  # Battlenet::S2Map::ScreenshotList
        7109: ('_struct', [[('m_headers', 7161, 0), ('m_sectionData', 7162, 1)]]),  # Battlenet::S2Map::ArcadeDataSection
        7110: ('_struct', [[('m_headers', 7161, 0), ('m_sectionData', 7162, 1)]]),  # Battlenet::S2Map::ArcadeDataSection
        7111: ('_optional', [7143]),
        7112: ('_optional', [7144]),
        7113: ('_array', [(0, 5), 7145]),
        7114: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        7143: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        7144: ('_struct', [[('m_variantIndex', 2158, 0), ('m_speed', 2159, 1), ('m_entries', 2160, 2)]]),  # Battlenet::S2Map::ShortLink
        7145: ('_fourcc', []),
        7160: ('_struct', [[('m_picture', 7170, 0), ('m_caption', 7171, 1)]]),  # Battlenet::S2Map::Screenshot
        7161: ('_array', [(0, 4), 7166]),
        7162: ('_array', [(0, 7), 7167]),
        7166: ('_struct', [[('m_title', 7175, 0), ('m_startOffset', 7176, 1), ('m_listType', 7177, 2), ('m_subtitle', 7178, 3)]]),  # Battlenet::S2Map::SectionHeader
        7167: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        7169: ('_int', [(0, 64)]),  # Battlenet::u64
        7170: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        7171: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        7175: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        7176: ('_int', [(0, 32)]),  # Battlenet::u32
        7177: ('_int', [(0, 2)]),  # Battlenet::S2Map::SectionType::Enum
        7178: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8016: ('_array', [(16, 0), 8018]),  # Battlenet::S2Map::ScopeResources
        8018: ('_int', [(0, 16)]),  # Battlenet::u16
        8020: ('_array', [(0, 6), 8026]),  # Battlenet::S2Map::LocalPathLink
        8021: ('_array', [(0, 6), 3377]),  # Battlenet::S2Map::ArchiveCacheHandleList
        8022: ('_array', [(0, 9), 298]),  # Battlenet::Attribute::DefinitionList
        8023: ('_struct', [[('m_name', 311, 0), ('m_description', 312, 1), ('m_thumbnail', 313, 2), ('m_bigMap', 314, 3), ('m_maxPlayers', 315, 4), ('m_specialScope', 316, 5), ('m_instances', 317, 6), ('m_visualFiles', 318, 7), ('m_locales', 319, 8), ('m_visibilityOverrides', 320, 9), ('m_indexRestrictions', 321, 10), ('m_permissionRestrictions', 322, 11)]]),  # Battlenet::Attribute::WorkingSet
        8024: ('_int', [(0, 64)]),  # Battlenet::u64
        8026: ('_blob', [(0, 10)]),  # Battlenet::Cache::LocalPath
        8028: ('_struct', [[('m_map', 8020, -5), ('m_mapCacheHandles', 8021, -4), ('m_definitionList', 8022, -3), ('m_workingSet', 8023, -2), ('m_debugFlags', 8024, -1)]]),  # Battlenet::Event::S2GameEngine::StartRequest
        8029: ('_struct', [[('m_variantIndex', 4023, 0), ('m_speed', 4024, 1), ('m_extraEntries', 4025, 3)]]),  # Battlenet::S2Map::Link
        8030: ('_array', [(0, 7), 8035]),  # Battlenet::Event::S2Maps::S2MapInfoList
        8031: ('_array', [(0, 6), 4561]),  # Battlenet::S2Map::HeaderCacheHandleList
        8032: ('_array', [(0, 32), 4562]),  # Battlenet::S2Map::ResourceMap
        8033: ('_array', [(0, 32), 8016]),  # Battlenet::Event::S2GameEngine::ResourceAccessMatrix
        8035: ('_struct', [[('m_handle', 8037, -34), ('m_mapVersion', 8038, -33), ('m_mapName', 8039, -32), ('m_mapDescription', 8040, -31), ('m_mapThumbnail', 8041, -30), ('m_bigMap', 8042, -29), ('m_maxPlayers', 8043, -28), ('m_visualFiles', 8044, -27), ('m_authorRealName', 8045, -26), ('m_authorToonName', 8046, -25), ('m_authorToonHandle', 8047, -24), ('m_mapSize', 8048, -23), ('m_tileset', 8049, -22), ('m_labels', 8050, -21), ('m_defaultVariantIndex', 8051, -20), ('m_variants', 8052, -19), ('m_isLinked', 8053, -18), ('m_isLocked', 8054, -17), ('m_isPrivate', 8055, -16), ('m_isMod', 8056, -15), ('m_isExtensionMod', 8057, -14), ('m_isSkipInitialDownload', 8058, -13), ('m_isMelee', 8059, -12), ('m_isCluster', 8060, -11), ('m_clusterParent', 8061, -10), ('m_clusterChildren', 8062, -9), ('m_isHiddenLobby', 8063, -8), ('m_profileRecordAddress', 8064, -7), ('m_arcadeGameInfo', 8065, -6), ('m_extraDependencies', 8066, -5), ('m_addMultiMod', 8067, -4), ('m_requiredPermissions', 8068, -3), ('m_versionUploadTime', 8069, -2), ('m_firstPublicPublishTime', 8070, -1)]]),  # Battlenet::Event::S2Maps::S2MapInfo
        8037: ('_struct', [[('m_id', 945, 0), ('m_version', 946, 1)]]),  # Battlenet::S2Map::Handle
        8038: ('_struct', [[('m_major', 8083, -2), ('m_minor', 8084, -1)]]),  # Battlenet::Event::S2Maps::Version
        8039: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8040: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8041: ('_optional', [8072]),
        8042: ('_optional', [8073]),
        8043: ('_int', [(1, 4)]),  # Battlenet::Attribute::MaxPlayers
        8044: ('_array', [(0, 6), 309]),  # Battlenet::Attribute::VisualFileTable
        8045: ('_optional', [8074]),
        8046: ('_struct', [[('m_region', 1041, 0), ('m_programId', 1042, 1), ('m_realm', 1043, 2), ('m_name', 1044, 3)]]),  # Battlenet::Toon::FullName
        8047: ('_struct', [[('m_region', 855, 0), ('m_programId', 856, 1), ('m_realm', 857, 2), ('m_id', 858, 3)]]),  # Battlenet::Toon::Handle
        8048: ('_optional', [8075]),
        8049: ('_optional', [8076]),
        8050: ('_array', [(0, 5), 948]),  # Battlenet::S2Map::LabelList
        8051: ('_int', [(0, 6)]),  # Battlenet::S2Map::VariantIndex
        8052: ('_array', [(1, 5), 8085]),  # Battlenet::Event::S2Maps::S2MapVariantInfoList
        8053: ('_bool', []),
        8054: ('_bool', []),
        8055: ('_bool', []),
        8056: ('_bool', []),
        8057: ('_bool', []),
        8058: ('_bool', []),
        8059: ('_bool', []),
        8060: ('_bool', []),
        8061: ('_optional', [8078]),
        8062: ('_array', [(0, 12), 8079]),
        8063: ('_bool', []),
        8064: ('_struct', [[('m_label', 863, 0), ('m_id', 864, 1)]]),  # Battlenet::Profile::RecordAddress
        8065: ('_optional', [8080]),
        8066: ('_array', [(0, 6), 8081]),
        8067: ('_bool', []),
        8068: ('_array', [(0, 31), 1047]),  # Battlenet::Permission::HandleList
        8069: ('_int', [(-2147483648, 32)]),  # Battlenet::s32
        8070: ('_optional', [8082]),
        8072: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        8073: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        8074: ('_struct', [[('m_givenName', 5, 0), ('m_surname', 6, 1)]]),  # Battlenet::Account::FullName
        8075: ('_struct', [[('m_horizontal', 7102, 0), ('m_vertical', 7103, 1)]]),  # Battlenet::S2Map::MapSize
        8076: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8078: ('_int', [(0, 32)]),  # Battlenet::u32
        8079: ('_int', [(0, 32)]),  # Battlenet::u32
        8080: ('_struct', [[('m_visualizationFiles', 7105, 0), ('m_localizationFiles', 7106, 1), ('m_gameInfoScreenshots', 7107, 2), ('m_howToPlayScreenshots', 7108, 3), ('m_howToPlaySections', 7109, 4), ('m_patchNoteSections', 7110, 5), ('m_mapIcon', 7111, 6), ('m_tutorialLink', 7112, 7), ('m_matchmakerTags', 7113, 8), ('m_website', 7114, 9)]]),  # Battlenet::S2Map::ArcadeGameInfo
        8081: ('_struct', [[('m_id', 945, 0), ('m_version', 946, 1)]]),  # Battlenet::S2Map::Handle
        8082: ('_int', [(-2147483648, 32)]),  # Battlenet::s32
        8083: ('_int', [(0, 16)]),  # Battlenet::u16
        8084: ('_int', [(0, 16)]),  # Battlenet::u16
        8085: ('_struct', [[('m_variantId', 8089, -13), ('m_categoryName', 8090, -12), ('m_modeName', 8091, -11), ('m_categoryDescription', 8092, -10), ('m_modeDescription', 8093, -9), ('m_visual', 8094, -8), ('m_maxTeamSize', 8095, -7), ('m_maxHumanPlayers', 8096, -6), ('m_maxOpenSlots', 8097, -5), ('m_mapHandle', 8098, -4), ('m_variantIndex', 8099, -3), ('m_premiumInfo', 8100, -2), ('m_teamNames', 8101, -1)]]),  # Battlenet::Event::S2Maps::S2MapVariantInfo
        8089: ('_struct', [[('m_category', 3907, 0), ('m_mode', 3908, 1)]]),  # Battlenet::S2Map::VariantId
        8090: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8091: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8092: ('_optional', [8102]),
        8093: ('_optional', [8103]),
        8094: ('_struct', [[('m_text', 216, 0), ('m_tip', 217, 1), ('m_art', 218, 2)]]),  # Battlenet::Attribute::Visual
        8095: ('_int', [(1, 4)]),  # Battlenet::Attribute::MaxPlayers
        8096: ('_optional', [8104]),
        8097: ('_optional', [8105]),
        8098: ('_struct', [[('m_id', 945, 0), ('m_version', 946, 1)]]),  # Battlenet::S2Map::Handle
        8099: ('_int', [(0, 32)]),  # Battlenet::u32
        8100: ('_optional', [8106]),
        8101: ('_array', [(0, 4), 8107]),
        8102: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8103: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8104: ('_int', [(1, 4)]),  # Battlenet::Attribute::MaxPlayers
        8105: ('_int', [(1, 4)]),  # Battlenet::Attribute::MaxPlayers
        8106: ('_struct', [[('m_license', 7169, 0)]]),  # Battlenet::S2Map::PremiumVariantInfo
        8107: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8108: ('_struct', [[('StartGameRequest', 8109, -23), ('m_randomSeed', 8110, -22), ('m_clientId', 8111, -21), ('m_clientInfoList', 8112, -20), ('m_voiceSessionId', 8113, -19), ('m_ammHandle', 8114, -18), ('m_isCompetitive', 8115, -17), ('m_isRanked', 8116, -16), ('m_isPractice', 8117, -15), ('m_isCooperative', 8118, -14), ('m_saveStats', 8119, -13), ('m_saveReplay', 8120, -12), ('m_instanceHandle', 8121, -11), ('m_ladderStats', 8122, -10), ('m_races', 8123, -9), ('m_clientUnlockableInfoList', 8124, -8), ('m_achievementTags', 8125, -7), ('m_clientLicensesList', 8126, -6), ('m_currentTurn', 8127, -5), ('m_turnIntervalMS', 8128, -4), ('m_currentSyncEventNumber', 8129, -3), ('m_tournamentInfo', 8130, -2), ('m_brutalPlusRetryData', 8131, -1)]]),  # Battlenet::Event::S2GameEngine::OnlineStartGameRequest
        8109: ('_struct', [[('StartRequest', 8028, -6), ('m_mapLink', 8029, -5), ('m_mapInfoList', 8030, -4), ('m_headerCacheHandles', 8031, -3), ('m_resourceMap', 8032, -2), ('m_accessMatrix', 8033, -1)]]),  # Battlenet::Event::S2GameEngine::StartGameRequest
        8110: ('_blob', [(4, 0)]),  # Battlenet::S2Game::RandomSeed
        8111: ('_int', [(0, 32)]),  # Battlenet::u32
        8112: ('_array', [(0, 5), 976]),  # Battlenet::Client::S2GameDefines::ClientInfoList
        8113: ('_struct', [[('m_label', 1239, -2), ('m_instance', 1240, -1)]]),  # Battlenet::ComSat::SessionIdUnion
        8114: ('_optional', [8132]),
        8115: ('_bool', []),
        8116: ('_bool', []),
        8117: ('_bool', []),
        8118: ('_bool', []),
        8119: ('_bool', []),
        8120: ('_bool', []),
        8121: ('_struct', [[('m_instanceId', 977, 0), ('m_serverLabel', 978, 1), ('m_serverEpoch', 979, 2)]]),  # Battlenet::S2Master::InstanceHandle
        8122: ('_optional', [8133]),
        8123: ('_optional', [8134]),
        8124: ('_array', [(0, 5), 4564]),  # Battlenet::Client::S2GameDefines::ClientUnlockableInfoList
        8125: ('_array', [(0, 6), 8135]),
        8126: ('_array', [(0, 5), 4565]),  # Battlenet::Client::S2GameDefines::ClientLicensesList
        8127: ('_int', [(0, 32)]),  # Battlenet::u32
        8128: ('_int', [(0, 32)]),  # Battlenet::u32
        8129: ('_int', [(0, 32)]),  # Battlenet::u32
        8130: ('_optional', [8136]),
        8131: ('_optional', [8137]),
        8132: ('_struct', [[('m_region', 985, 0), ('m_programId', 986, 1), ('m_id', 987, 3), ('m_version', 988, 4)]]),  # Battlenet::MatchMaker::Handle
        8133: ('_array', [(1, 4), 989]),  # Battlenet::Client::S2GameDefines::LadderStatsList
        8134: ('_array', [(1, 4), 8138]),
        8135: ('_fourcc', []),
        8136: ('_struct', [[('m_tournamentId', 4043, -2), ('m_matchId', 4044, -1)]]),  # Battlenet::Client::S2GameDefines::TournamentInfo
        8137: ('_struct', [[('m_difficultyLevel', 4060, -4), ('m_mutationIds', 4061, -3), ('m_enemyRace', 4062, -2), ('m_enemyWaveType', 4063, -1)]]),  # Battlenet::Client::S2GameDefines::BrutalPlusRetryData
        8138: ('_fourcc', []),
    },
    96883: {
        5: ('_blob', [(0, 8)]),  # Battlenet::Account::NamePart
        6: ('_blob', [(0, 8)]),  # Battlenet::Account::NamePart
        160: ('_struct', [[('m_nameSpace', 163, 0), ('m_id', 164, 1)]]),  # Battlenet::Attribute::DefinitionHandle
        161: ('_bool', []),
        163: ('_int', [(0, 32)]),  # Battlenet::u32
        164: ('_int', [(0, 32)]),  # Battlenet::u32
        166: ('_struct', [[('m_handle', 160, 0), ('m_hidden', 161, 1)]]),  # Battlenet::Attribute::VisibilityOverride
        169: ('_struct', [[('m_nameSpace', 163, 0), ('m_id', 164, 1)]]),  # Battlenet::Attribute::DefinitionHandle
        170: ('_choice', [(0, 1), {0: ('AllSlots', 172), 1: ('PerSlot', 173)}]),  # Battlenet::Attribute::IndexRestriction::Data
        172: ('_struct', [[('m_byIndex', 174, 0)]]),  # Battlenet::Attribute::IndexRestriction::Data::AllSlots
        173: ('_struct', [[('m_bySlot', 175, 0)]]),  # Battlenet::Attribute::IndexRestriction::Data::PerSlot
        174: ('_bitarray', [(0, 11)]),  # Battlenet::Attribute::IndexBitfield
        175: ('_array', [(0, 5), 176]),
        176: ('_bitarray', [(0, 11)]),  # Battlenet::Attribute::IndexBitfield
        178: ('_struct', [[('m_handle', 169, 0), ('m_data', 170, 1)]]),  # Battlenet::Attribute::IndexRestriction
        180: ('_struct', [[('m_nameSpace', 163, 0), ('m_id', 164, 1)]]),  # Battlenet::Attribute::DefinitionHandle
        181: ('_bitarray', [(0, 11)]),  # Battlenet::Attribute::IndexBitfield
        182: ('_array', [(0, 5), 183]),
        183: ('_struct', [[('m_scope', 185, 0), ('m_id', 186, 1)]]),  # Battlenet::Permission::Handle
        185: ('_fourcc', []),  # Battlenet::Permission::Scope
        186: ('_int', [(0, 64)]),  # Battlenet::u64
        189: ('_struct', [[('m_handle', 180, 0), ('m_indexes', 181, 1), ('m_requiredPermissions', 182, 2)]]),  # Battlenet::Attribute::PermissionRestriction
        193: ('_fourcc', []),  # Battlenet::Attribute::EntryCode
        195: ('_int', [(0, 6)]),  # Battlenet::Attribute::VisualFileIndex
        196: ('_int', [(0, 16)]),  # Battlenet::u16
        197: ('_int', [(0, 16)]),  # Battlenet::u16
        198: ('_int', [(0, 16)]),  # Battlenet::u16
        199: ('_int', [(0, 16)]),  # Battlenet::u16
        202: ('_optional', [205]),
        203: ('_int', [(0, 6)]),  # Battlenet::Attribute::StringFileIndex
        204: ('_int', [(0, 16)]),  # Battlenet::u16
        205: ('_int', [(0, 32)]),  # Battlenet::u32
        208: ('_blob', [(40, 0)]),  # Battlenet::Cache::Handle
        210: ('_fourcc', []),  # Battlenet::Locale::Id
        211: ('_array', [(0, 6), 208]),  # Battlenet::Attribute::StringFileTable
        214: ('_struct', [[('m_locale', 210, 0), ('m_stringFileTable', 211, 1)]]),  # Battlenet::Attribute::LocaleTableEntry
        216: ('_optional', [219]),
        217: ('_optional', [220]),
        218: ('_optional', [221]),
        219: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        220: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        221: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        228: ('_blob', [(0, 8)]),  # Battlenet::BattlePay::LicenseName
        231: ('_fourcc', []),  # Battlenet::Attribute::EntryCode
        232: ('_struct', [[('m_text', 216, 0), ('m_tip', 217, 1), ('m_art', 218, 2)]]),  # Battlenet::Attribute::Visual
        233: ('_array', [(0, 3), 234]),
        234: ('_struct', [[('m_attributeValue', 228, 1)]]),  # Battlenet::Attribute::Requirement
        236: ('_struct', [[('m_code', 231, 0), ('m_visual', 232, 1), ('m_requirements', 233, 2)]]),  # Battlenet::Attribute::Entry
        238: ('_int', [(0, 5)]),  # Battlenet::Attribute::Scope::Enum
        239: ('_struct', [[('m_nameSpace', 163, 0), ('m_id', 164, 1)]]),  # Battlenet::Attribute::DefinitionHandle
        241: ('_struct', [[('m_scope', 238, 0), ('m_definitionHandle', 239, 1)]]),  # Battlenet::Attribute::Address
        242: ('_array', [(0, 11), 193]),  # Battlenet::Attribute::EntryCodeList
        244: ('_struct', [[('m_address', 241, 0), ('m_set', 242, 1)]]),  # Battlenet::Attribute::Parent
        246: ('_int', [(0, 10)]),  # Battlenet::Attribute::Index
        247: ('_bool', []),
        250: ('_struct', [[('m_index', 246, 0), ('m_baked', 247, 1)]]),  # Battlenet::Attribute::NearInstance
        252: ('_struct', [[('m_index', 246, 0), ('m_baked', 247, 1)]]),  # Battlenet::Attribute::NearInstanceList::Game
        253: ('_array', [(0, 5), 250]),  # Battlenet::Attribute::NearInstanceList::Slot
        282: ('_struct', [[('m_nameSpace', 163, 0), ('m_id', 164, 1)]]),  # Battlenet::Attribute::DefinitionHandle
        283: ('_choice', [(0, 8), {0: ('game', 252), 1: ('slot', 253)}]),  # Battlenet::Attribute::NearInstanceList
        285: ('_struct', [[('m_definitionHandle', 282, 0), ('m_data', 283, 1)]]),  # Battlenet::Attribute::Instance
        287: ('_struct', [[('m_nameSpace', 163, 0), ('m_id', 164, 1)]]),  # Battlenet::Attribute::DefinitionHandle
        288: ('_array', [(0, 11), 236]),  # Battlenet::Attribute::EntryList
        289: ('_struct', [[('m_text', 216, 0), ('m_tip', 217, 1), ('m_art', 218, 2)]]),  # Battlenet::Attribute::Visual
        290: ('_array', [(0, 5), 244]),  # Battlenet::Attribute::ParentList
        291: ('_int', [(0, 5)]),  # Battlenet::Attribute::Arbitration::Enum
        292: ('_int', [(0, 5)]),  # Battlenet::Attribute::Visibility::Enum
        293: ('_int', [(0, 5)]),  # Battlenet::Attribute::Access::Enum
        294: ('_int', [(0, 32)]),  # Battlenet::Attribute::Flags::Ints
        295: ('_choice', [(0, 8), {0: ('game', 252), 1: ('slot', 253)}]),  # Battlenet::Attribute::NearInstanceList
        296: ('_int', [(0, 9)]),  # Battlenet::Attribute::SortOrder
        298: ('_struct', [[('m_handle', 287, 0), ('m_table', 288, 1), ('m_visual', 289, 2), ('m_parents', 290, 3), ('m_arbitration', 291, 4), ('m_visibility', 292, 5), ('m_access', 293, 6), ('m_flags', 294, 7), ('m_defaults', 295, 8), ('m_sortOrder', 296, 9)]]),  # Battlenet::Attribute::Definition
        309: ('_blob', [(40, 0)]),  # Battlenet::Cache::Handle
        311: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        312: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        313: ('_optional', [323]),
        314: ('_optional', [324]),
        315: ('_int', [(1, 4)]),  # Battlenet::Attribute::MaxPlayers
        316: ('_int', [(0, 5)]),  # Battlenet::Attribute::Scope::Enum
        317: ('_array', [(0, 9), 285]),  # Battlenet::Attribute::InstanceList
        318: ('_array', [(0, 6), 309]),  # Battlenet::Attribute::VisualFileTable
        319: ('_array', [(0, 5), 214]),  # Battlenet::Attribute::LocaleTable
        320: ('_array', [(0, 8), 166]),  # Battlenet::Attribute::VisibilityOverrideList
        321: ('_array', [(0, 8), 178]),  # Battlenet::Attribute::IndexRestrictionList
        322: ('_array', [(0, 9), 189]),  # Battlenet::Attribute::PermissionRestrictionList
        323: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        324: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        855: ('_int', [(0, 8)]),  # Battlenet::u8
        856: ('_fourcc', []),  # Battlenet::Program::Id
        857: ('_int', [(0, 32)]),  # Battlenet::u32
        858: ('_int', [(0, 64)]),  # Battlenet::u64
        863: ('_int', [(0, 32)]),  # Battlenet::u32
        864: ('_int', [(0, 64)]),  # Battlenet::u64
        945: ('_int', [(0, 32)]),  # Battlenet::u32
        946: ('_int', [(0, 32)]),  # Battlenet::u32
        948: ('_fourcc', []),  # Battlenet::S2Map::Label
        976: ('_struct', [[('m_clientId', 990, -24), ('m_playerScope', 991, -23), ('m_toonHandle', 992, -22), ('m_toonName', 993, -21), ('m_talkerInfo', 994, -20), ('m_talkerNetworkId', 995, -19), ('m_voiceSessionId', 996, -18), ('m_profileAddress', 997, -17), ('m_relevantPermissions', 998, -16), ('m_rating', 999, -15), ('m_clanTag', 1000, -14), ('m_clanLogo', 1001, -13), ('m_highestLeague', 1002, -12), ('m_clientBuildVersion', 1003, -11), ('m_resourceAccess', 1004, -10), ('m_sharedPlayerInfo', 1005, -9), ('m_accountNickname', 1006, -8), ('m_scaledRating', 1007, -7), ('m_trophyDefinitionId', 1008, -6), ('m_gameLeague', 1009, -5), ('m_terranLeague', 1010, -4), ('m_protossLeague', 1011, -3), ('m_zergLeague', 1012, -2), ('m_randomLeague', 1013, -1)]]),  # Battlenet::Client::S2GameDefines::ClientInfo
        977: ('_int', [(0, 32)]),  # Battlenet::u32
        978: ('_int', [(0, 32)]),  # Battlenet::u32
        979: ('_int', [(-2147483648, 32)]),  # Battlenet::s32
        985: ('_int', [(0, 8)]),  # Battlenet::u8
        986: ('_fourcc', []),  # Battlenet::Program::Id
        987: ('_int', [(0, 32)]),  # Battlenet::u32
        988: ('_int', [(0, 16)]),  # Battlenet::u16
        989: ('_struct', [[('m_scope', 1038, -3), ('m_mmr', 1039, -2), ('m_seasonRating', 1040, -1)]]),  # Battlenet::Client::S2GameDefines::LadderStats
        990: ('_int', [(0, 32)]),  # Battlenet::u32
        991: ('_int', [(0, 5)]),  # Battlenet::Attribute::Scope::Enum
        992: ('_struct', [[('m_region', 855, 0), ('m_programId', 856, 1), ('m_realm', 857, 2), ('m_id', 858, 3)]]),  # Battlenet::Toon::Handle
        993: ('_struct', [[('m_region', 1041, 0), ('m_programId', 1042, 1), ('m_realm', 1043, 2), ('m_name', 1044, 3)]]),  # Battlenet::Toon::FullName
        994: ('_struct', [[('m_enabled', 1045, -2), ('m_id', 1046, -1)]]),  # Battlenet::Client::ComSat::TalkerInfo
        995: ('_int', [(0, 8)]),  # Battlenet::u8
        996: ('_int', [(0, 64)]),  # Battlenet::u64
        997: ('_struct', [[('m_label', 863, 0), ('m_id', 864, 1)]]),  # Battlenet::Profile::RecordAddress
        998: ('_array', [(0, 31), 1047]),  # Battlenet::Permission::HandleList
        999: ('_optional', [1023]),
        1000: ('_optional', [1024]),
        1001: ('_optional', [1025]),
        1002: ('_optional', [1026]),
        1003: ('_optional', [1027]),
        1004: ('_bitarray', [(0, 13)]),  # Battlenet::S2Map::ResourceAccessListBits
        1005: ('_choice', [(0, 1), {0: ('infoS2', 1050), 1: ('infoHero', 1051)}]),  # Battlenet::S2Game::SharedPlayerInfo
        1006: ('_optional', [1030]),
        1007: ('_optional', [1031]),
        1008: ('_optional', [1032]),
        1009: ('_optional', [1033]),
        1010: ('_optional', [1034]),
        1011: ('_optional', [1035]),
        1012: ('_optional', [1036]),
        1013: ('_optional', [1037]),
        1023: ('_real64', []),  # Battlenet::Ladder::Rating
        1024: ('_blob', [(0, 5)]),  # Battlenet::Club::ClubTag
        1025: ('_blob', [(40, 0)]),  # Battlenet::Cache::Handle
        1026: ('_int', [(0, 8)]),  # Battlenet::u8
        1027: ('_int', [(0, 32)]),  # Battlenet::u32
        1030: ('_blob', [(0, 7)]),  # Battlenet::Account::Nickname
        1031: ('_int', [(-2147483648, 32)]),  # Battlenet::s32
        1032: ('_int', [(0, 32)]),  # Battlenet::u32
        1033: ('_int', [(0, 8)]),  # Battlenet::u8
        1034: ('_int', [(0, 8)]),  # Battlenet::u8
        1035: ('_int', [(0, 8)]),  # Battlenet::u8
        1036: ('_int', [(0, 8)]),  # Battlenet::u8
        1037: ('_int', [(0, 8)]),  # Battlenet::u8
        1038: ('_int', [(0, 5)]),  # Battlenet::Attribute::Scope::Enum
        1039: ('_real32', []),
        1040: ('_optional', [1052]),
        1041: ('_int', [(0, 8)]),  # Battlenet::u8
        1042: ('_fourcc', []),  # Battlenet::Program::Id
        1043: ('_int', [(0, 32)]),  # Battlenet::u32
        1044: ('_blob', [(2, 7)]),  # Battlenet::Toon::Name
        1045: ('_bool', []),
        1046: ('_struct', [[('m_id', 1059, -1)]]),  # Battlenet::Client::ComSat::TalkerId
        1047: ('_struct', [[('m_scope', 185, 0), ('m_id', 186, 1)]]),  # Battlenet::Permission::Handle
        1050: ('_struct', [[('m_combinedRaceLevels', 1055, -2), ('m_isSilenced', 1056, -1)]]),  # Battlenet::S2Game::SharedPlayerInfo::InfoS2
        1051: ('_struct', [[('m_isSilenced', 1057, -2), ('m_partyAddress', 1058, -1)]]),  # Battlenet::S2Game::SharedPlayerInfo::InfoHero
        1052: ('_real32', []),
        1055: ('_optional', [1061]),
        1056: ('_bool', []),
        1057: ('_bool', []),
        1058: ('_optional', [1062]),
        1059: ('_choice', [(0, 2), {0: ('invalid', 1063), 1: ('datagramConnectionEndPoint', 1064), 2: ('stream', 1065)}]),  # Battlenet::Client::ComSat::TalkerId::Id
        1061: ('_int', [(0, 32)]),  # Battlenet::u32
        1062: ('_struct', [[('m_id', 1069, -2), ('m_sunkenLabel', 1070, -1)]]),  # Battlenet::S2Game::PartyAddress
        1063: ('_null', []),  # Battlenet::Client::ComSat::TalkerId::Id::Invalid
        1064: ('_struct', [[('m_endPoint', 1067, -1)]]),  # Battlenet::Client::ComSat::TalkerId::Id::DatagramConnectionEndPoint
        1065: ('_struct', [[('m_id', 1068, -1)]]),  # Battlenet::Client::ComSat::TalkerId::Id::Stream
        1067: ('_struct', [[('m_id', 1073, -1)]]),  # Battlenet::Client::DatagramConnection::EndPoint
        1068: ('_int', [(0, 8)]),  # Battlenet::u8
        1069: ('_int', [(0, 32)]),  # Battlenet::u32
        1070: ('_int', [(0, 32)]),  # Battlenet::u32
        1073: ('_choice', [(0, 0), {0: ('playerTarget', 1075)}]),  # Battlenet::Client::DatagramConnection::EndPoint::Id
        1075: ('_struct', [[('m_playerTarget', 1076, -1)]]),  # Battlenet::Client::DatagramConnection::EndPoint::Id::PlayerTarget
        1076: ('_choice', [(0, 3), {0: ('presenceId', 1078), 1: ('toonName', 1079), 2: ('accountMail', 1080), 3: ('accountId', 1081), 4: ('profileRecordAddress', 1082), 5: ('toonHandle', 1083)}]),  # Battlenet::Client::Defines::PlayerTarget
        1078: ('_int', [(0, 32)]),  # Battlenet::Client::Defines::PlayerTarget::PresenceId
        1079: ('_struct', [[('m_region', 1041, 0), ('m_programId', 1042, 1), ('m_realm', 1043, 2), ('m_name', 1044, 3)]]),  # Battlenet::Client::Defines::PlayerTarget::ToonName
        1080: ('_blob', [(3, 9)]),  # Battlenet::Client::Defines::PlayerTarget::AccountMail
        1081: ('_int', [(0, 32)]),  # Battlenet::Client::Defines::PlayerTarget::AccountId
        1082: ('_struct', [[('m_label', 863, 0), ('m_id', 864, 1)]]),  # Battlenet::Client::Defines::PlayerTarget::ProfileRecordAddress
        1083: ('_struct', [[('m_region', 855, 0), ('m_programId', 856, 1), ('m_realm', 857, 2), ('m_id', 858, 3)]]),  # Battlenet::Client::Defines::PlayerTarget::ToonHandle
        1203: ('_int', [(0, 32)]),  # Battlenet::u32
        1239: ('_int', [(0, 32)]),  # Battlenet::u32
        1240: ('_int', [(0, 32)]),  # Battlenet::u32
        2158: ('_int', [(0, 6)]),  # Battlenet::S2Map::VariantIndex
        2159: ('_fourcc', []),  # Battlenet::Attribute::EntryCode
        2160: ('_array', [(0, 3), 2162]),
        2162: ('_struct', [[('m_handle', 2164, 0), ('m_type', 2165, 1)]]),  # Battlenet::S2Map::LinkEntry
        2164: ('_struct', [[('m_id', 945, 0), ('m_version', 946, 1)]]),  # Battlenet::S2Map::Handle
        2165: ('_int', [(0, 4)]),  # Battlenet::S2Map::LinkEntryType::Enum
        3377: ('_blob', [(40, 0)]),  # Battlenet::Cache::Handle
        3907: ('_int', [(0, 8)]),  # Battlenet::u8
        3908: ('_int', [(0, 8)]),  # Battlenet::u8
        3944: ('_struct', [[('m_key', 3946, -2), ('m_values', 3947, -1)]]),  # Battlenet::Unlockable::Override
        3946: ('_int', [(0, 32)]),  # Battlenet::u32
        3947: ('_array', [(0, 11), 3948]),
        3948: ('_int', [(0, 32)]),  # Battlenet::u32
        4010: ('_int', [(0, 32)]),  # Battlenet::u32
        4011: ('_array', [(0, 11), 4040]),  # Battlenet::Unlockable::HandleList
        4012: ('_array', [(0, 11), 3944]),  # Battlenet::Unlockable::OverrideList
        4023: ('_int', [(0, 6)]),  # Battlenet::S2Map::VariantIndex
        4024: ('_fourcc', []),  # Battlenet::Attribute::EntryCode
        4025: ('_array', [(0, 6), 4037]),
        4037: ('_struct', [[('m_handle', 2164, 0), ('m_type', 2165, 1)]]),  # Battlenet::S2Map::LinkEntry
        4040: ('_struct', [[('m_program', 4057, -3), ('m_tag', 4058, -2), ('m_index', 4059, -1)]]),  # Battlenet::Unlockable::Handle
        4043: ('_int', [(0, 64)]),  # Battlenet::u64
        4044: ('_int', [(0, 64)]),  # Battlenet::u64
        4057: ('_fourcc', []),  # Battlenet::Program::Id
        4058: ('_fourcc', []),  # Battlenet::Unlockable::Tag
        4059: ('_int', [(0, 32)]),  # Battlenet::u32
        4060: ('_int', [(0, 32)]),  # Battlenet::u32
        4061: ('_array', [(1, 2), 4066]),  # Battlenet::S2Game::BrutalPlusRetryMutations
        4062: ('_fourcc', []),  # Battlenet::Attribute::EntryCode
        4063: ('_int', [(0, 32)]),  # Battlenet::u32
        4066: ('_int', [(0, 32)]),  # Battlenet::u32
        4561: ('_blob', [(40, 0)]),  # Battlenet::Cache::Handle
        4562: ('_blob', [(0, 8)]),  # Battlenet::BattlePay::LicenseName
        4564: ('_struct', [[('m_clientId', 4010, -3), ('m_handleList', 4011, -2), ('m_overrides', 4012, -1)]]),  # Battlenet::Client::S2GameDefines::ClientUnlockableInfo
        4565: ('_struct', [[('m_clientId', 4568, -2), ('m_licenses', 4569, -1)]]),  # Battlenet::Client::S2GameDefines::ClientLicenses
        4568: ('_int', [(0, 32)]),  # Battlenet::u32
        4569: ('_array', [(0, 16), 1203]),  # Battlenet::License::IdList
        7140: ('_int', [(0, 16)]),  # Battlenet::u16
        7141: ('_int', [(0, 16)]),  # Battlenet::u16
        7143: ('_array', [(0, 6), 309]),  # Battlenet::Attribute::VisualFileTable
        7144: ('_array', [(0, 5), 214]),  # Battlenet::Attribute::LocaleTable
        7145: ('_array', [(0, 4), 7198]),  # Battlenet::S2Map::ScreenshotList
        7146: ('_array', [(0, 4), 7198]),  # Battlenet::S2Map::ScreenshotList
        7147: ('_struct', [[('m_headers', 7199, 0), ('m_sectionData', 7200, 1)]]),  # Battlenet::S2Map::ArcadeDataSection
        7148: ('_struct', [[('m_headers', 7199, 0), ('m_sectionData', 7200, 1)]]),  # Battlenet::S2Map::ArcadeDataSection
        7149: ('_optional', [7181]),
        7150: ('_optional', [7182]),
        7151: ('_array', [(0, 5), 7183]),
        7152: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        7181: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        7182: ('_struct', [[('m_variantIndex', 2158, 0), ('m_speed', 2159, 1), ('m_entries', 2160, 2)]]),  # Battlenet::S2Map::ShortLink
        7183: ('_fourcc', []),
        7198: ('_struct', [[('m_picture', 7208, 0), ('m_caption', 7209, 1)]]),  # Battlenet::S2Map::Screenshot
        7199: ('_array', [(0, 4), 7204]),
        7200: ('_array', [(0, 7), 7205]),
        7204: ('_struct', [[('m_title', 7213, 0), ('m_startOffset', 7214, 1), ('m_listType', 7215, 2), ('m_subtitle', 7216, 3)]]),  # Battlenet::S2Map::SectionHeader
        7205: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        7207: ('_int', [(0, 64)]),  # Battlenet::u64
        7208: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        7209: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        7213: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        7214: ('_int', [(0, 32)]),  # Battlenet::u32
        7215: ('_int', [(0, 2)]),  # Battlenet::S2Map::SectionType::Enum
        7216: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8068: ('_array', [(16, 0), 8070]),  # Battlenet::S2Map::ScopeResources
        8070: ('_int', [(0, 16)]),  # Battlenet::u16
        8072: ('_array', [(0, 6), 8078]),  # Battlenet::S2Map::LocalPathLink
        8073: ('_array', [(0, 6), 3377]),  # Battlenet::S2Map::ArchiveCacheHandleList
        8074: ('_array', [(0, 9), 298]),  # Battlenet::Attribute::DefinitionList
        8075: ('_struct', [[('m_name', 311, 0), ('m_description', 312, 1), ('m_thumbnail', 313, 2), ('m_bigMap', 314, 3), ('m_maxPlayers', 315, 4), ('m_specialScope', 316, 5), ('m_instances', 317, 6), ('m_visualFiles', 318, 7), ('m_locales', 319, 8), ('m_visibilityOverrides', 320, 9), ('m_indexRestrictions', 321, 10), ('m_permissionRestrictions', 322, 11)]]),  # Battlenet::Attribute::WorkingSet
        8076: ('_int', [(0, 64)]),  # Battlenet::u64
        8078: ('_blob', [(0, 10)]),  # Battlenet::Cache::LocalPath
        8080: ('_struct', [[('m_map', 8072, -5), ('m_mapCacheHandles', 8073, -4), ('m_definitionList', 8074, -3), ('m_workingSet', 8075, -2), ('m_debugFlags', 8076, -1)]]),  # Battlenet::Event::S2GameEngine::StartRequest
        8081: ('_struct', [[('m_variantIndex', 4023, 0), ('m_speed', 4024, 1), ('m_extraEntries', 4025, 3)]]),  # Battlenet::S2Map::Link
        8082: ('_array', [(0, 7), 8087]),  # Battlenet::Event::S2Maps::S2MapInfoList
        8083: ('_array', [(0, 6), 4561]),  # Battlenet::S2Map::HeaderCacheHandleList
        8084: ('_array', [(0, 32), 4562]),  # Battlenet::S2Map::ResourceMap
        8085: ('_array', [(0, 32), 8068]),  # Battlenet::Event::S2GameEngine::ResourceAccessMatrix
        8087: ('_struct', [[('m_handle', 8089, -36), ('m_mapVersion', 8090, -35), ('m_mapName', 8091, -34), ('m_mapDescription', 8092, -33), ('m_mapThumbnail', 8093, -32), ('m_bigMap', 8094, -31), ('m_maxPlayers', 8095, -30), ('m_visualFiles', 8096, -29), ('m_authorRealName', 8097, -28), ('m_authorToonName', 8098, -27), ('m_authorToonHandle', 8099, -26), ('m_mapSize', 8100, -25), ('m_tileset', 8101, -24), ('m_labels', 8102, -23), ('m_defaultVariantIndex', 8103, -22), ('m_variants', 8104, -21), ('m_isLinked', 8105, -20), ('m_isLocked', 8106, -19), ('m_isPrivate', 8107, -18), ('m_isMod', 8108, -17), ('m_isExtensionMod', 8109, -16), ('m_isSkipInitialDownload', 8110, -15), ('m_isMelee', 8111, -14), ('m_isCluster', 8112, -13), ('m_clusterParent', 8113, -12), ('m_clusterChildren', 8114, -11), ('m_isHiddenLobby', 8115, -10), ('m_profileRecordAddress', 8116, -9), ('m_arcadeGameInfo', 8117, -8), ('m_extraDependencies', 8118, -7), ('m_addMultiMod', 8119, -6), ('m_requiredPermissions', 8120, -5), ('m_versionUploadTime', 8121, -4), ('m_firstPublicPublishTime', 8122, -3), ('m_isApproved', 8123, -2), ('m_isUnderModeration', 8124, -1)]]),  # Battlenet::Event::S2Maps::S2MapInfo
        8089: ('_struct', [[('m_id', 945, 0), ('m_version', 946, 1)]]),  # Battlenet::S2Map::Handle
        8090: ('_struct', [[('m_major', 8137, -2), ('m_minor', 8138, -1)]]),  # Battlenet::Event::S2Maps::Version
        8091: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8092: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8093: ('_optional', [8126]),
        8094: ('_optional', [8127]),
        8095: ('_int', [(1, 4)]),  # Battlenet::Attribute::MaxPlayers
        8096: ('_array', [(0, 6), 309]),  # Battlenet::Attribute::VisualFileTable
        8097: ('_optional', [8128]),
        8098: ('_struct', [[('m_region', 1041, 0), ('m_programId', 1042, 1), ('m_realm', 1043, 2), ('m_name', 1044, 3)]]),  # Battlenet::Toon::FullName
        8099: ('_struct', [[('m_region', 855, 0), ('m_programId', 856, 1), ('m_realm', 857, 2), ('m_id', 858, 3)]]),  # Battlenet::Toon::Handle
        8100: ('_optional', [8129]),
        8101: ('_optional', [8130]),
        8102: ('_array', [(0, 5), 948]),  # Battlenet::S2Map::LabelList
        8103: ('_int', [(0, 6)]),  # Battlenet::S2Map::VariantIndex
        8104: ('_array', [(1, 5), 8139]),  # Battlenet::Event::S2Maps::S2MapVariantInfoList
        8105: ('_bool', []),
        8106: ('_bool', []),
        8107: ('_bool', []),
        8108: ('_bool', []),
        8109: ('_bool', []),
        8110: ('_bool', []),
        8111: ('_bool', []),
        8112: ('_bool', []),
        8113: ('_optional', [8132]),
        8114: ('_array', [(0, 12), 8133]),
        8115: ('_bool', []),
        8116: ('_struct', [[('m_label', 863, 0), ('m_id', 864, 1)]]),  # Battlenet::Profile::RecordAddress
        8117: ('_optional', [8134]),
        8118: ('_array', [(0, 6), 8135]),
        8119: ('_bool', []),
        8120: ('_array', [(0, 31), 1047]),  # Battlenet::Permission::HandleList
        8121: ('_int', [(-2147483648, 32)]),  # Battlenet::s32
        8122: ('_optional', [8136]),
        8123: ('_bool', []),
        8124: ('_bool', []),
        8126: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        8127: ('_struct', [[('m_visualFileIndex', 195, 0), ('m_top', 196, 1), ('m_left', 197, 2), ('m_height', 198, 3), ('m_width', 199, 4)]]),  # Battlenet::Attribute::ArtId
        8128: ('_struct', [[('m_givenName', 5, 0), ('m_surname', 6, 1)]]),  # Battlenet::Account::FullName
        8129: ('_struct', [[('m_horizontal', 7140, 0), ('m_vertical', 7141, 1)]]),  # Battlenet::S2Map::MapSize
        8130: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8132: ('_int', [(0, 32)]),  # Battlenet::u32
        8133: ('_int', [(0, 32)]),  # Battlenet::u32
        8134: ('_struct', [[('m_visualizationFiles', 7143, 0), ('m_localizationFiles', 7144, 1), ('m_gameInfoScreenshots', 7145, 2), ('m_howToPlayScreenshots', 7146, 3), ('m_howToPlaySections', 7147, 4), ('m_patchNoteSections', 7148, 5), ('m_mapIcon', 7149, 6), ('m_tutorialLink', 7150, 7), ('m_matchmakerTags', 7151, 8), ('m_website', 7152, 9)]]),  # Battlenet::S2Map::ArcadeGameInfo
        8135: ('_struct', [[('m_id', 945, 0), ('m_version', 946, 1)]]),  # Battlenet::S2Map::Handle
        8136: ('_int', [(-2147483648, 32)]),  # Battlenet::s32
        8137: ('_int', [(0, 16)]),  # Battlenet::u16
        8138: ('_int', [(0, 16)]),  # Battlenet::u16
        8139: ('_struct', [[('m_variantId', 8143, -13), ('m_categoryName', 8144, -12), ('m_modeName', 8145, -11), ('m_categoryDescription', 8146, -10), ('m_modeDescription', 8147, -9), ('m_visual', 8148, -8), ('m_maxTeamSize', 8149, -7), ('m_maxHumanPlayers', 8150, -6), ('m_maxOpenSlots', 8151, -5), ('m_mapHandle', 8152, -4), ('m_variantIndex', 8153, -3), ('m_premiumInfo', 8154, -2), ('m_teamNames', 8155, -1)]]),  # Battlenet::Event::S2Maps::S2MapVariantInfo
        8143: ('_struct', [[('m_category', 3907, 0), ('m_mode', 3908, 1)]]),  # Battlenet::S2Map::VariantId
        8144: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8145: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8146: ('_optional', [8156]),
        8147: ('_optional', [8157]),
        8148: ('_struct', [[('m_text', 216, 0), ('m_tip', 217, 1), ('m_art', 218, 2)]]),  # Battlenet::Attribute::Visual
        8149: ('_int', [(1, 4)]),  # Battlenet::Attribute::MaxPlayers
        8150: ('_optional', [8158]),
        8151: ('_optional', [8159]),
        8152: ('_struct', [[('m_id', 945, 0), ('m_version', 946, 1)]]),  # Battlenet::S2Map::Handle
        8153: ('_int', [(0, 32)]),  # Battlenet::u32
        8154: ('_optional', [8160]),
        8155: ('_array', [(0, 4), 8161]),
        8156: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8157: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8158: ('_int', [(1, 4)]),  # Battlenet::Attribute::MaxPlayers
        8159: ('_int', [(1, 4)]),  # Battlenet::Attribute::MaxPlayers
        8160: ('_struct', [[('m_license', 7207, 0)]]),  # Battlenet::S2Map::PremiumVariantInfo
        8161: ('_struct', [[('m_colorHint', 202, 0), ('m_fileIndex', 203, 1), ('m_id', 204, 2)]]),  # Battlenet::Attribute::LocalizedString
        8162: ('_struct', [[('StartGameRequest', 8163, -23), ('m_randomSeed', 8164, -22), ('m_clientId', 8165, -21), ('m_clientInfoList', 8166, -20), ('m_voiceSessionId', 8167, -19), ('m_ammHandle', 8168, -18), ('m_isCompetitive', 8169, -17), ('m_isRanked', 8170, -16), ('m_isPractice', 8171, -15), ('m_isCooperative', 8172, -14), ('m_saveStats', 8173, -13), ('m_saveReplay', 8174, -12), ('m_instanceHandle', 8175, -11), ('m_ladderStats', 8176, -10), ('m_races', 8177, -9), ('m_clientUnlockableInfoList', 8178, -8), ('m_achievementTags', 8179, -7), ('m_clientLicensesList', 8180, -6), ('m_currentTurn', 8181, -5), ('m_turnIntervalMS', 8182, -4), ('m_currentSyncEventNumber', 8183, -3), ('m_tournamentInfo', 8184, -2), ('m_brutalPlusRetryData', 8185, -1)]]),  # Battlenet::Event::S2GameEngine::OnlineStartGameRequest
        8163: ('_struct', [[('StartRequest', 8080, -6), ('m_mapLink', 8081, -5), ('m_mapInfoList', 8082, -4), ('m_headerCacheHandles', 8083, -3), ('m_resourceMap', 8084, -2), ('m_accessMatrix', 8085, -1)]]),  # Battlenet::Event::S2GameEngine::StartGameRequest
        8164: ('_blob', [(4, 0)]),  # Battlenet::S2Game::RandomSeed
        8165: ('_int', [(0, 32)]),  # Battlenet::u32
        8166: ('_array', [(0, 5), 976]),  # Battlenet::Client::S2GameDefines::ClientInfoList
        8167: ('_struct', [[('m_label', 1239, -2), ('m_instance', 1240, -1)]]),  # Battlenet::ComSat::SessionIdUnion
        8168: ('_optional', [8186]),
        8169: ('_bool', []),
        8170: ('_bool', []),
        8171: ('_bool', []),
        8172: ('_bool', []),
        8173: ('_bool', []),
        8174: ('_bool', []),
        8175: ('_struct', [[('m_instanceId', 977, 0), ('m_serverLabel', 978, 1), ('m_serverEpoch', 979, 2)]]),  # Battlenet::S2Master::InstanceHandle
        8176: ('_optional', [8187]),
        8177: ('_optional', [8188]),
        8178: ('_array', [(0, 5), 4564]),  # Battlenet::Client::S2GameDefines::ClientUnlockableInfoList
        8179: ('_array', [(0, 6), 8189]),
        8180: ('_array', [(0, 5), 4565]),  # Battlenet::Client::S2GameDefines::ClientLicensesList
        8181: ('_int', [(0, 32)]),  # Battlenet::u32
        8182: ('_int', [(0, 32)]),  # Battlenet::u32
        8183: ('_int', [(0, 32)]),  # Battlenet::u32
        8184: ('_optional', [8190]),
        8185: ('_optional', [8191]),
        8186: ('_struct', [[('m_region', 985, 0), ('m_programId', 986, 1), ('m_id', 987, 3), ('m_version', 988, 4)]]),  # Battlenet::MatchMaker::Handle
        8187: ('_array', [(1, 4), 989]),  # Battlenet::Client::S2GameDefines::LadderStatsList
        8188: ('_array', [(1, 4), 8192]),
        8189: ('_fourcc', []),
        8190: ('_struct', [[('m_tournamentId', 4043, -2), ('m_matchId', 4044, -1)]]),  # Battlenet::Client::S2GameDefines::TournamentInfo
        8191: ('_struct', [[('m_difficultyLevel', 4060, -4), ('m_mutationIds', 4061, -3), ('m_enemyRace', 4062, -2), ('m_enemyWaveType', 4063, -1)]]),  # Battlenet::Client::S2GameDefines::BrutalPlusRetryData
        8192: ('_fourcc', []),
    },
}

TYPE_NAMES = {
    94137: {
        5: 'Battlenet::Account::NamePart',
        6: 'Battlenet::Account::NamePart',
        160: 'Battlenet::Attribute::DefinitionHandle',
        163: 'Battlenet::u32',
        164: 'Battlenet::u32',
        166: 'Battlenet::Attribute::VisibilityOverride',
        169: 'Battlenet::Attribute::DefinitionHandle',
        170: 'Battlenet::Attribute::IndexRestriction::Data',
        172: 'Battlenet::Attribute::IndexRestriction::Data::AllSlots',
        173: 'Battlenet::Attribute::IndexRestriction::Data::PerSlot',
        174: 'Battlenet::Attribute::IndexBitfield',
        176: 'Battlenet::Attribute::IndexBitfield',
        178: 'Battlenet::Attribute::IndexRestriction',
        180: 'Battlenet::Attribute::DefinitionHandle',
        181: 'Battlenet::Attribute::IndexBitfield',
        183: 'Battlenet::Permission::Handle',
        185: 'Battlenet::Permission::Scope',
        186: 'Battlenet::u64',
        189: 'Battlenet::Attribute::PermissionRestriction',
        193: 'Battlenet::Attribute::EntryCode',
        195: 'Battlenet::Attribute::VisualFileIndex',
        196: 'Battlenet::u16',
        197: 'Battlenet::u16',
        198: 'Battlenet::u16',
        199: 'Battlenet::u16',
        203: 'Battlenet::Attribute::StringFileIndex',
        204: 'Battlenet::u16',
        205: 'Battlenet::u32',
        208: 'Battlenet::Cache::Handle',
        210: 'Battlenet::Locale::Id',
        211: 'Battlenet::Attribute::StringFileTable',
        214: 'Battlenet::Attribute::LocaleTableEntry',
        219: 'Battlenet::Attribute::LocalizedString',
        220: 'Battlenet::Attribute::LocalizedString',
        221: 'Battlenet::Attribute::ArtId',
        228: 'Battlenet::BattlePay::LicenseName',
        231: 'Battlenet::Attribute::EntryCode',
        232: 'Battlenet::Attribute::Visual',
        234: 'Battlenet::Attribute::Requirement',
        236: 'Battlenet::Attribute::Entry',
        238: 'Battlenet::Attribute::Scope::Enum',
        239: 'Battlenet::Attribute::DefinitionHandle',
        241: 'Battlenet::Attribute::Address',
        242: 'Battlenet::Attribute::EntryCodeList',
        244: 'Battlenet::Attribute::Parent',
        246: 'Battlenet::Attribute::Index',
        250: 'Battlenet::Attribute::NearInstance',
        252: 'Battlenet::Attribute::NearInstanceList::Game',
        253: 'Battlenet::Attribute::NearInstanceList::Slot',
        282: 'Battlenet::Attribute::DefinitionHandle',
        283: 'Battlenet::Attribute::NearInstanceList',
        285: 'Battlenet::Attribute::Instance',
        287: 'Battlenet::Attribute::DefinitionHandle',
        288: 'Battlenet::Attribute::EntryList',
        289: 'Battlenet::Attribute::Visual',
        290: 'Battlenet::Attribute::ParentList',
        291: 'Battlenet::Attribute::Arbitration::Enum',
        292: 'Battlenet::Attribute::Visibility::Enum',
        293: 'Battlenet::Attribute::Access::Enum',
        294: 'Battlenet::Attribute::Flags::Ints',
        295: 'Battlenet::Attribute::NearInstanceList',
        296: 'Battlenet::Attribute::SortOrder',
        298: 'Battlenet::Attribute::Definition',
        309: 'Battlenet::Cache::Handle',
        311: 'Battlenet::Attribute::LocalizedString',
        312: 'Battlenet::Attribute::LocalizedString',
        315: 'Battlenet::Attribute::MaxPlayers',
        316: 'Battlenet::Attribute::Scope::Enum',
        317: 'Battlenet::Attribute::InstanceList',
        318: 'Battlenet::Attribute::VisualFileTable',
        319: 'Battlenet::Attribute::LocaleTable',
        320: 'Battlenet::Attribute::VisibilityOverrideList',
        321: 'Battlenet::Attribute::IndexRestrictionList',
        322: 'Battlenet::Attribute::PermissionRestrictionList',
        323: 'Battlenet::Attribute::ArtId',
        324: 'Battlenet::Attribute::ArtId',
        855: 'Battlenet::u8',
        856: 'Battlenet::Program::Id',
        857: 'Battlenet::u32',
        858: 'Battlenet::u64',
        863: 'Battlenet::u32',
        864: 'Battlenet::u64',
        945: 'Battlenet::u32',
        946: 'Battlenet::u32',
        948: 'Battlenet::S2Map::Label',
        976: 'Battlenet::Client::S2GameDefines::ClientInfo',
        977: 'Battlenet::u32',
        978: 'Battlenet::u32',
        979: 'Battlenet::s32',
        985: 'Battlenet::u8',
        986: 'Battlenet::Program::Id',
        987: 'Battlenet::u32',
        988: 'Battlenet::u16',
        989: 'Battlenet::Client::S2GameDefines::LadderStats',
        990: 'Battlenet::u32',
        991: 'Battlenet::Attribute::Scope::Enum',
        992: 'Battlenet::Toon::Handle',
        993: 'Battlenet::Toon::FullName',
        994: 'Battlenet::Client::ComSat::TalkerInfo',
        995: 'Battlenet::u8',
        996: 'Battlenet::u64',
        997: 'Battlenet::Profile::RecordAddress',
        998: 'Battlenet::Permission::HandleList',
        1004: 'Battlenet::S2Map::ResourceAccessListBits',
        1005: 'Battlenet::S2Game::SharedPlayerInfo',
        1023: 'Battlenet::Ladder::Rating',
        1024: 'Battlenet::Club::ClubTag',
        1025: 'Battlenet::Cache::Handle',
        1026: 'Battlenet::u8',
        1027: 'Battlenet::u32',
        1030: 'Battlenet::Account::Nickname',
        1031: 'Battlenet::s32',
        1032: 'Battlenet::u32',
        1033: 'Battlenet::u8',
        1034: 'Battlenet::u8',
        1035: 'Battlenet::u8',
        1036: 'Battlenet::u8',
        1037: 'Battlenet::u8',
        1038: 'Battlenet::Attribute::Scope::Enum',
        1041: 'Battlenet::u8',
        1042: 'Battlenet::Program::Id',
        1043: 'Battlenet::u32',
        1044: 'Battlenet::Toon::Name',
        1046: 'Battlenet::Client::ComSat::TalkerId',
        1047: 'Battlenet::Permission::Handle',
        1050: 'Battlenet::S2Game::SharedPlayerInfo::InfoS2',
        1051: 'Battlenet::S2Game::SharedPlayerInfo::InfoHero',
        1059: 'Battlenet::Client::ComSat::TalkerId::Id',
        1061: 'Battlenet::u32',
        1062: 'Battlenet::S2Game::PartyAddress',
        1063: 'Battlenet::Client::ComSat::TalkerId::Id::Invalid',
        1064: 'Battlenet::Client::ComSat::TalkerId::Id::DatagramConnectionEndPoint',
        1065: 'Battlenet::Client::ComSat::TalkerId::Id::Stream',
        1067: 'Battlenet::Client::DatagramConnection::EndPoint',
        1068: 'Battlenet::u8',
        1069: 'Battlenet::u32',
        1070: 'Battlenet::u32',
        1073: 'Battlenet::Client::DatagramConnection::EndPoint::Id',
        1075: 'Battlenet::Client::DatagramConnection::EndPoint::Id::PlayerTarget',
        1076: 'Battlenet::Client::Defines::PlayerTarget',
        1078: 'Battlenet::Client::Defines::PlayerTarget::PresenceId',
        1079: 'Battlenet::Client::Defines::PlayerTarget::ToonName',
        1080: 'Battlenet::Client::Defines::PlayerTarget::AccountMail',
        1081: 'Battlenet::Client::Defines::PlayerTarget::AccountId',
        1082: 'Battlenet::Client::Defines::PlayerTarget::ProfileRecordAddress',
        1083: 'Battlenet::Client::Defines::PlayerTarget::ToonHandle',
        1203: 'Battlenet::u32',
        1239: 'Battlenet::u32',
        1240: 'Battlenet::u32',
        2158: 'Battlenet::S2Map::VariantIndex',
        2159: 'Battlenet::Attribute::EntryCode',
        2162: 'Battlenet::S2Map::LinkEntry',
        2164: 'Battlenet::S2Map::Handle',
        2165: 'Battlenet::S2Map::LinkEntryType::Enum',
        3377: 'Battlenet::Cache::Handle',
        3907: 'Battlenet::u8',
        3908: 'Battlenet::u8',
        3944: 'Battlenet::Unlockable::Override',
        3946: 'Battlenet::u32',
        3948: 'Battlenet::u32',
        4010: 'Battlenet::u32',
        4011: 'Battlenet::Unlockable::HandleList',
        4012: 'Battlenet::Unlockable::OverrideList',
        4023: 'Battlenet::S2Map::VariantIndex',
        4024: 'Battlenet::Attribute::EntryCode',
        4037: 'Battlenet::S2Map::LinkEntry',
        4040: 'Battlenet::Unlockable::Handle',
        4043: 'Battlenet::u64',
        4044: 'Battlenet::u64',
        4057: 'Battlenet::Program::Id',
        4058: 'Battlenet::Unlockable::Tag',
        4059: 'Battlenet::u32',
        4060: 'Battlenet::u32',
        4061: 'Battlenet::S2Game::BrutalPlusRetryMutations',
        4062: 'Battlenet::Attribute::EntryCode',
        4063: 'Battlenet::u32',
        4066: 'Battlenet::u32',
        4561: 'Battlenet::Cache::Handle',
        4562: 'Battlenet::BattlePay::LicenseName',
        4564: 'Battlenet::Client::S2GameDefines::ClientUnlockableInfo',
        4565: 'Battlenet::Client::S2GameDefines::ClientLicenses',
        4568: 'Battlenet::u32',
        4569: 'Battlenet::License::IdList',
        7102: 'Battlenet::u16',
        7103: 'Battlenet::u16',
        7105: 'Battlenet::Attribute::VisualFileTable',
        7106: 'Battlenet::Attribute::LocaleTable',
        7107: 'Battlenet::S2Map::ScreenshotList',
        7108: 'Battlenet::S2Map::ScreenshotList',
        7109: 'Battlenet::S2Map::ArcadeDataSection',
        7110: 'Battlenet::S2Map::ArcadeDataSection',
        7114: 'Battlenet::Attribute::LocalizedString',
        7143: 'Battlenet::Attribute::ArtId',
        7144: 'Battlenet::S2Map::ShortLink',
        7160: 'Battlenet::S2Map::Screenshot',
        7166: 'Battlenet::S2Map::SectionHeader',
        7167: 'Battlenet::Attribute::LocalizedString',
        7169: 'Battlenet::u64',
        7170: 'Battlenet::Attribute::ArtId',
        7171: 'Battlenet::Attribute::LocalizedString',
        7175: 'Battlenet::Attribute::LocalizedString',
        7176: 'Battlenet::u32',
        7177: 'Battlenet::S2Map::SectionType::Enum',
        7178: 'Battlenet::Attribute::LocalizedString',
        8016: 'Battlenet::S2Map::ScopeResources',
        8018: 'Battlenet::u16',
        8020: 'Battlenet::S2Map::LocalPathLink',
        8021: 'Battlenet::S2Map::ArchiveCacheHandleList',
        8022: 'Battlenet::Attribute::DefinitionList',
        8023: 'Battlenet::Attribute::WorkingSet',
        8024: 'Battlenet::u64',
        8026: 'Battlenet::Cache::LocalPath',
        8028: 'Battlenet::Event::S2GameEngine::StartRequest',
        8029: 'Battlenet::S2Map::Link',
        8030: 'Battlenet::Event::S2Maps::S2MapInfoList',
        8031: 'Battlenet::S2Map::HeaderCacheHandleList',
        8032: 'Battlenet::S2Map::ResourceMap',
        8033: 'Battlenet::Event::S2GameEngine::ResourceAccessMatrix',
        8035: 'Battlenet::Event::S2Maps::S2MapInfo',
        8037: 'Battlenet::S2Map::Handle',
        8038: 'Battlenet::Event::S2Maps::Version',
        8039: 'Battlenet::Attribute::LocalizedString',
        8040: 'Battlenet::Attribute::LocalizedString',
        8043: 'Battlenet::Attribute::MaxPlayers',
        8044: 'Battlenet::Attribute::VisualFileTable',
        8046: 'Battlenet::Toon::FullName',
        8047: 'Battlenet::Toon::Handle',
        8050: 'Battlenet::S2Map::LabelList',
        8051: 'Battlenet::S2Map::VariantIndex',
        8052: 'Battlenet::Event::S2Maps::S2MapVariantInfoList',
        8064: 'Battlenet::Profile::RecordAddress',
        8068: 'Battlenet::Permission::HandleList',
        8069: 'Battlenet::s32',
        8072: 'Battlenet::Attribute::ArtId',
        8073: 'Battlenet::Attribute::ArtId',
        8074: 'Battlenet::Account::FullName',
        8075: 'Battlenet::S2Map::MapSize',
        8076: 'Battlenet::Attribute::LocalizedString',
        8078: 'Battlenet::u32',
        8079: 'Battlenet::u32',
        8080: 'Battlenet::S2Map::ArcadeGameInfo',
        8081: 'Battlenet::S2Map::Handle',
        8082: 'Battlenet::s32',
        8083: 'Battlenet::u16',
        8084: 'Battlenet::u16',
        8085: 'Battlenet::Event::S2Maps::S2MapVariantInfo',
        8089: 'Battlenet::S2Map::VariantId',
        8090: 'Battlenet::Attribute::LocalizedString',
        8091: 'Battlenet::Attribute::LocalizedString',
        8094: 'Battlenet::Attribute::Visual',
        8095: 'Battlenet::Attribute::MaxPlayers',
        8098: 'Battlenet::S2Map::Handle',
        8099: 'Battlenet::u32',
        8102: 'Battlenet::Attribute::LocalizedString',
        8103: 'Battlenet::Attribute::LocalizedString',
        8104: 'Battlenet::Attribute::MaxPlayers',
        8105: 'Battlenet::Attribute::MaxPlayers',
        8106: 'Battlenet::S2Map::PremiumVariantInfo',
        8107: 'Battlenet::Attribute::LocalizedString',
        8108: 'Battlenet::Event::S2GameEngine::OnlineStartGameRequest',
        8109: 'Battlenet::Event::S2GameEngine::StartGameRequest',
        8110: 'Battlenet::S2Game::RandomSeed',
        8111: 'Battlenet::u32',
        8112: 'Battlenet::Client::S2GameDefines::ClientInfoList',
        8113: 'Battlenet::ComSat::SessionIdUnion',
        8121: 'Battlenet::S2Master::InstanceHandle',
        8124: 'Battlenet::Client::S2GameDefines::ClientUnlockableInfoList',
        8126: 'Battlenet::Client::S2GameDefines::ClientLicensesList',
        8127: 'Battlenet::u32',
        8128: 'Battlenet::u32',
        8129: 'Battlenet::u32',
        8132: 'Battlenet::MatchMaker::Handle',
        8133: 'Battlenet::Client::S2GameDefines::LadderStatsList',
        8136: 'Battlenet::Client::S2GameDefines::TournamentInfo',
        8137: 'Battlenet::Client::S2GameDefines::BrutalPlusRetryData',
    },
    96883: {
        5: 'Battlenet::Account::NamePart',
        6: 'Battlenet::Account::NamePart',
        160: 'Battlenet::Attribute::DefinitionHandle',
        163: 'Battlenet::u32',
        164: 'Battlenet::u32',
        166: 'Battlenet::Attribute::VisibilityOverride',
        169: 'Battlenet::Attribute::DefinitionHandle',
        170: 'Battlenet::Attribute::IndexRestriction::Data',
        172: 'Battlenet::Attribute::IndexRestriction::Data::AllSlots',
        173: 'Battlenet::Attribute::IndexRestriction::Data::PerSlot',
        174: 'Battlenet::Attribute::IndexBitfield',
        176: 'Battlenet::Attribute::IndexBitfield',
        178: 'Battlenet::Attribute::IndexRestriction',
        180: 'Battlenet::Attribute::DefinitionHandle',
        181: 'Battlenet::Attribute::IndexBitfield',
        183: 'Battlenet::Permission::Handle',
        185: 'Battlenet::Permission::Scope',
        186: 'Battlenet::u64',
        189: 'Battlenet::Attribute::PermissionRestriction',
        193: 'Battlenet::Attribute::EntryCode',
        195: 'Battlenet::Attribute::VisualFileIndex',
        196: 'Battlenet::u16',
        197: 'Battlenet::u16',
        198: 'Battlenet::u16',
        199: 'Battlenet::u16',
        203: 'Battlenet::Attribute::StringFileIndex',
        204: 'Battlenet::u16',
        205: 'Battlenet::u32',
        208: 'Battlenet::Cache::Handle',
        210: 'Battlenet::Locale::Id',
        211: 'Battlenet::Attribute::StringFileTable',
        214: 'Battlenet::Attribute::LocaleTableEntry',
        219: 'Battlenet::Attribute::LocalizedString',
        220: 'Battlenet::Attribute::LocalizedString',
        221: 'Battlenet::Attribute::ArtId',
        228: 'Battlenet::BattlePay::LicenseName',
        231: 'Battlenet::Attribute::EntryCode',
        232: 'Battlenet::Attribute::Visual',
        234: 'Battlenet::Attribute::Requirement',
        236: 'Battlenet::Attribute::Entry',
        238: 'Battlenet::Attribute::Scope::Enum',
        239: 'Battlenet::Attribute::DefinitionHandle',
        241: 'Battlenet::Attribute::Address',
        242: 'Battlenet::Attribute::EntryCodeList',
        244: 'Battlenet::Attribute::Parent',
        246: 'Battlenet::Attribute::Index',
        250: 'Battlenet::Attribute::NearInstance',
        252: 'Battlenet::Attribute::NearInstanceList::Game',
        253: 'Battlenet::Attribute::NearInstanceList::Slot',
        282: 'Battlenet::Attribute::DefinitionHandle',
        283: 'Battlenet::Attribute::NearInstanceList',
        285: 'Battlenet::Attribute::Instance',
        287: 'Battlenet::Attribute::DefinitionHandle',
        288: 'Battlenet::Attribute::EntryList',
        289: 'Battlenet::Attribute::Visual',
        290: 'Battlenet::Attribute::ParentList',
        291: 'Battlenet::Attribute::Arbitration::Enum',
        292: 'Battlenet::Attribute::Visibility::Enum',
        293: 'Battlenet::Attribute::Access::Enum',
        294: 'Battlenet::Attribute::Flags::Ints',
        295: 'Battlenet::Attribute::NearInstanceList',
        296: 'Battlenet::Attribute::SortOrder',
        298: 'Battlenet::Attribute::Definition',
        309: 'Battlenet::Cache::Handle',
        311: 'Battlenet::Attribute::LocalizedString',
        312: 'Battlenet::Attribute::LocalizedString',
        315: 'Battlenet::Attribute::MaxPlayers',
        316: 'Battlenet::Attribute::Scope::Enum',
        317: 'Battlenet::Attribute::InstanceList',
        318: 'Battlenet::Attribute::VisualFileTable',
        319: 'Battlenet::Attribute::LocaleTable',
        320: 'Battlenet::Attribute::VisibilityOverrideList',
        321: 'Battlenet::Attribute::IndexRestrictionList',
        322: 'Battlenet::Attribute::PermissionRestrictionList',
        323: 'Battlenet::Attribute::ArtId',
        324: 'Battlenet::Attribute::ArtId',
        855: 'Battlenet::u8',
        856: 'Battlenet::Program::Id',
        857: 'Battlenet::u32',
        858: 'Battlenet::u64',
        863: 'Battlenet::u32',
        864: 'Battlenet::u64',
        945: 'Battlenet::u32',
        946: 'Battlenet::u32',
        948: 'Battlenet::S2Map::Label',
        976: 'Battlenet::Client::S2GameDefines::ClientInfo',
        977: 'Battlenet::u32',
        978: 'Battlenet::u32',
        979: 'Battlenet::s32',
        985: 'Battlenet::u8',
        986: 'Battlenet::Program::Id',
        987: 'Battlenet::u32',
        988: 'Battlenet::u16',
        989: 'Battlenet::Client::S2GameDefines::LadderStats',
        990: 'Battlenet::u32',
        991: 'Battlenet::Attribute::Scope::Enum',
        992: 'Battlenet::Toon::Handle',
        993: 'Battlenet::Toon::FullName',
        994: 'Battlenet::Client::ComSat::TalkerInfo',
        995: 'Battlenet::u8',
        996: 'Battlenet::u64',
        997: 'Battlenet::Profile::RecordAddress',
        998: 'Battlenet::Permission::HandleList',
        1004: 'Battlenet::S2Map::ResourceAccessListBits',
        1005: 'Battlenet::S2Game::SharedPlayerInfo',
        1023: 'Battlenet::Ladder::Rating',
        1024: 'Battlenet::Club::ClubTag',
        1025: 'Battlenet::Cache::Handle',
        1026: 'Battlenet::u8',
        1027: 'Battlenet::u32',
        1030: 'Battlenet::Account::Nickname',
        1031: 'Battlenet::s32',
        1032: 'Battlenet::u32',
        1033: 'Battlenet::u8',
        1034: 'Battlenet::u8',
        1035: 'Battlenet::u8',
        1036: 'Battlenet::u8',
        1037: 'Battlenet::u8',
        1038: 'Battlenet::Attribute::Scope::Enum',
        1041: 'Battlenet::u8',
        1042: 'Battlenet::Program::Id',
        1043: 'Battlenet::u32',
        1044: 'Battlenet::Toon::Name',
        1046: 'Battlenet::Client::ComSat::TalkerId',
        1047: 'Battlenet::Permission::Handle',
        1050: 'Battlenet::S2Game::SharedPlayerInfo::InfoS2',
        1051: 'Battlenet::S2Game::SharedPlayerInfo::InfoHero',
        1059: 'Battlenet::Client::ComSat::TalkerId::Id',
        1061: 'Battlenet::u32',
        1062: 'Battlenet::S2Game::PartyAddress',
        1063: 'Battlenet::Client::ComSat::TalkerId::Id::Invalid',
        1064: 'Battlenet::Client::ComSat::TalkerId::Id::DatagramConnectionEndPoint',
        1065: 'Battlenet::Client::ComSat::TalkerId::Id::Stream',
        1067: 'Battlenet::Client::DatagramConnection::EndPoint',
        1068: 'Battlenet::u8',
        1069: 'Battlenet::u32',
        1070: 'Battlenet::u32',
        1073: 'Battlenet::Client::DatagramConnection::EndPoint::Id',
        1075: 'Battlenet::Client::DatagramConnection::EndPoint::Id::PlayerTarget',
        1076: 'Battlenet::Client::Defines::PlayerTarget',
        1078: 'Battlenet::Client::Defines::PlayerTarget::PresenceId',
        1079: 'Battlenet::Client::Defines::PlayerTarget::ToonName',
        1080: 'Battlenet::Client::Defines::PlayerTarget::AccountMail',
        1081: 'Battlenet::Client::Defines::PlayerTarget::AccountId',
        1082: 'Battlenet::Client::Defines::PlayerTarget::ProfileRecordAddress',
        1083: 'Battlenet::Client::Defines::PlayerTarget::ToonHandle',
        1203: 'Battlenet::u32',
        1239: 'Battlenet::u32',
        1240: 'Battlenet::u32',
        2158: 'Battlenet::S2Map::VariantIndex',
        2159: 'Battlenet::Attribute::EntryCode',
        2162: 'Battlenet::S2Map::LinkEntry',
        2164: 'Battlenet::S2Map::Handle',
        2165: 'Battlenet::S2Map::LinkEntryType::Enum',
        3377: 'Battlenet::Cache::Handle',
        3907: 'Battlenet::u8',
        3908: 'Battlenet::u8',
        3944: 'Battlenet::Unlockable::Override',
        3946: 'Battlenet::u32',
        3948: 'Battlenet::u32',
        4010: 'Battlenet::u32',
        4011: 'Battlenet::Unlockable::HandleList',
        4012: 'Battlenet::Unlockable::OverrideList',
        4023: 'Battlenet::S2Map::VariantIndex',
        4024: 'Battlenet::Attribute::EntryCode',
        4037: 'Battlenet::S2Map::LinkEntry',
        4040: 'Battlenet::Unlockable::Handle',
        4043: 'Battlenet::u64',
        4044: 'Battlenet::u64',
        4057: 'Battlenet::Program::Id',
        4058: 'Battlenet::Unlockable::Tag',
        4059: 'Battlenet::u32',
        4060: 'Battlenet::u32',
        4061: 'Battlenet::S2Game::BrutalPlusRetryMutations',
        4062: 'Battlenet::Attribute::EntryCode',
        4063: 'Battlenet::u32',
        4066: 'Battlenet::u32',
        4561: 'Battlenet::Cache::Handle',
        4562: 'Battlenet::BattlePay::LicenseName',
        4564: 'Battlenet::Client::S2GameDefines::ClientUnlockableInfo',
        4565: 'Battlenet::Client::S2GameDefines::ClientLicenses',
        4568: 'Battlenet::u32',
        4569: 'Battlenet::License::IdList',
        7140: 'Battlenet::u16',
        7141: 'Battlenet::u16',
        7143: 'Battlenet::Attribute::VisualFileTable',
        7144: 'Battlenet::Attribute::LocaleTable',
        7145: 'Battlenet::S2Map::ScreenshotList',
        7146: 'Battlenet::S2Map::ScreenshotList',
        7147: 'Battlenet::S2Map::ArcadeDataSection',
        7148: 'Battlenet::S2Map::ArcadeDataSection',
        7152: 'Battlenet::Attribute::LocalizedString',
        7181: 'Battlenet::Attribute::ArtId',
        7182: 'Battlenet::S2Map::ShortLink',
        7198: 'Battlenet::S2Map::Screenshot',
        7204: 'Battlenet::S2Map::SectionHeader',
        7205: 'Battlenet::Attribute::LocalizedString',
        7207: 'Battlenet::u64',
        7208: 'Battlenet::Attribute::ArtId',
        7209: 'Battlenet::Attribute::LocalizedString',
        7213: 'Battlenet::Attribute::LocalizedString',
        7214: 'Battlenet::u32',
        7215: 'Battlenet::S2Map::SectionType::Enum',
        7216: 'Battlenet::Attribute::LocalizedString',
        8068: 'Battlenet::S2Map::ScopeResources',
        8070: 'Battlenet::u16',
        8072: 'Battlenet::S2Map::LocalPathLink',
        8073: 'Battlenet::S2Map::ArchiveCacheHandleList',
        8074: 'Battlenet::Attribute::DefinitionList',
        8075: 'Battlenet::Attribute::WorkingSet',
        8076: 'Battlenet::u64',
        8078: 'Battlenet::Cache::LocalPath',
        8080: 'Battlenet::Event::S2GameEngine::StartRequest',
        8081: 'Battlenet::S2Map::Link',
        8082: 'Battlenet::Event::S2Maps::S2MapInfoList',
        8083: 'Battlenet::S2Map::HeaderCacheHandleList',
        8084: 'Battlenet::S2Map::ResourceMap',
        8085: 'Battlenet::Event::S2GameEngine::ResourceAccessMatrix',
        8087: 'Battlenet::Event::S2Maps::S2MapInfo',
        8089: 'Battlenet::S2Map::Handle',
        8090: 'Battlenet::Event::S2Maps::Version',
        8091: 'Battlenet::Attribute::LocalizedString',
        8092: 'Battlenet::Attribute::LocalizedString',
        8095: 'Battlenet::Attribute::MaxPlayers',
        8096: 'Battlenet::Attribute::VisualFileTable',
        8098: 'Battlenet::Toon::FullName',
        8099: 'Battlenet::Toon::Handle',
        8102: 'Battlenet::S2Map::LabelList',
        8103: 'Battlenet::S2Map::VariantIndex',
        8104: 'Battlenet::Event::S2Maps::S2MapVariantInfoList',
        8116: 'Battlenet::Profile::RecordAddress',
        8120: 'Battlenet::Permission::HandleList',
        8121: 'Battlenet::s32',
        8126: 'Battlenet::Attribute::ArtId',
        8127: 'Battlenet::Attribute::ArtId',
        8128: 'Battlenet::Account::FullName',
        8129: 'Battlenet::S2Map::MapSize',
        8130: 'Battlenet::Attribute::LocalizedString',
        8132: 'Battlenet::u32',
        8133: 'Battlenet::u32',
        8134: 'Battlenet::S2Map::ArcadeGameInfo',
        8135: 'Battlenet::S2Map::Handle',
        8136: 'Battlenet::s32',
        8137: 'Battlenet::u16',
        8138: 'Battlenet::u16',
        8139: 'Battlenet::Event::S2Maps::S2MapVariantInfo',
        8143: 'Battlenet::S2Map::VariantId',
        8144: 'Battlenet::Attribute::LocalizedString',
        8145: 'Battlenet::Attribute::LocalizedString',
        8148: 'Battlenet::Attribute::Visual',
        8149: 'Battlenet::Attribute::MaxPlayers',
        8152: 'Battlenet::S2Map::Handle',
        8153: 'Battlenet::u32',
        8156: 'Battlenet::Attribute::LocalizedString',
        8157: 'Battlenet::Attribute::LocalizedString',
        8158: 'Battlenet::Attribute::MaxPlayers',
        8159: 'Battlenet::Attribute::MaxPlayers',
        8160: 'Battlenet::S2Map::PremiumVariantInfo',
        8161: 'Battlenet::Attribute::LocalizedString',
        8162: 'Battlenet::Event::S2GameEngine::OnlineStartGameRequest',
        8163: 'Battlenet::Event::S2GameEngine::StartGameRequest',
        8164: 'Battlenet::S2Game::RandomSeed',
        8165: 'Battlenet::u32',
        8166: 'Battlenet::Client::S2GameDefines::ClientInfoList',
        8167: 'Battlenet::ComSat::SessionIdUnion',
        8175: 'Battlenet::S2Master::InstanceHandle',
        8178: 'Battlenet::Client::S2GameDefines::ClientUnlockableInfoList',
        8180: 'Battlenet::Client::S2GameDefines::ClientLicensesList',
        8181: 'Battlenet::u32',
        8182: 'Battlenet::u32',
        8183: 'Battlenet::u32',
        8186: 'Battlenet::MatchMaker::Handle',
        8187: 'Battlenet::Client::S2GameDefines::LadderStatsList',
        8190: 'Battlenet::Client::S2GameDefines::TournamentInfo',
        8191: 'Battlenet::Client::S2GameDefines::BrutalPlusRetryData',
    },
}
