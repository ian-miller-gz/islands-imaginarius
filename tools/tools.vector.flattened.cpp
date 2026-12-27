// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.vector.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto ruled(const Layer &layer) -> Flag {
  return layer.form == PICTURE::TYPE || layer.form == PICTURE::SHAPE;
}

}  // namespace

auto PHOTO::TOOLS::VECTOR::flattened(const Edit &edit) -> Flag {
  return std::ranges::any_of(edit.before.layers, [&edit](const Layer &one) {
    const Whole at = place(edit.after, one.number);
    return ::ruled(one) && at != NONE && !::ruled(edit.after.layers[at]);
  });
}
