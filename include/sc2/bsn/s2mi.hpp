// SPDX-License-Identifier: MIT
// Information about a published map (.s2mi), for client build 96921. Generated; do not edit.
#pragma once
#include "types.hpp"

namespace sc2::bsn {

struct S2mi {
    S2Map::Info info;
    remarks unknown;    // fields and variants that the schema does not name
    remarks irregular;  // values that were kept although they are not as described
    std::size_t trailing_bytes = 0;
};

// Files of 2012 have one more byte after the value. It is allowed and counted in trailing_bytes.
inline result<S2mi> read_s2mi(std::span<const std::byte> data, const options& o = {}) {
    S2mi out;
    cursor c(data);
    decoder d(c, o, out.unknown, out.irregular);
    if (!d.root(out.info, "info")) return c.err();
    if (c.remaining() > 1) return error{errc::trailing_bytes, c.offset(), "end"};
    out.trailing_bytes = c.remaining();
    return out;
}

}  // namespace sc2::bsn
