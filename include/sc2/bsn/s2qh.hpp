// SPDX-License-Identifier: MIT
// Header of a matchmaking queue (.s2qh), for client build 96921. Generated; do not edit.
#pragma once
#include "types.hpp"

namespace sc2::bsn {

struct S2qh {
    MatchMaker::Header header;
    remarks unknown;    // fields and variants that the schema does not name
    remarks irregular;  // values that were kept although they are not as described
};

inline result<S2qh> read_s2qh(std::span<const std::byte> data, const options& o = {}) {
    S2qh out;
    cursor c(data);
    decoder d(c, o, out.unknown, out.irregular);
    if (!d.root(out.header, "header")) return c.err();
    if (c.remaining() > 0) return error{errc::trailing_bytes, c.offset(), "end"};
    return out;
}

}  // namespace sc2::bsn
