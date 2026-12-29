// SPDX-License-Identifier: MIT
// Game summary (.s2gs): what was played, players, results, statistics, for client build 96921. Generated; do not edit.
#pragma once
#include "types.hpp"

namespace sc2::bsn {

struct S2gs {
    S2Game::Summary::Data summary;
    Result::DefinitionListContainer definitions;
    Result::PlayerListContainer players;
    std::vector<Result::InstanceListContainer> instances;
    remarks unknown;    // fields and variants that the schema does not name
    remarks irregular;  // values that were kept although they are not as described
};

// instances: as stored. A handle can repeat: as a continuation in files of 2012 and 2013, or because the result is there twice; lists after an
// empty list are such a second copy (s2gs.md, "Repeated handles").
// data: the unpacked bytes. A .s2gs file is compressed; unpack() in inflate.hpp takes the container off.
// Data that was cut between two of the last roots reads as a shorter file; the size in the container rules that out.
inline result<S2gs> read_s2gs(std::span<const std::byte> data, const options& o = {}) {
    S2gs out;
    cursor c(data);
    decoder d(c, o, out.unknown, out.irregular);
    if (is_compressed(data)) return error{errc::bad_magic, 0, "compressed: call unpack() first"};
    if (!d.root(out.summary, "summary") || !d.root(out.definitions, "definitions") || !d.root(out.players, "players")) return c.err();
    while (c.remaining() != 0) {
        if (!d.next_root(out.instances, "instances")) return c.err();
    }
    return out;
}

}  // namespace sc2::bsn
