// SPDX-License-Identifier: AGPL-3.0-or-later
#include <bit>

#include "psd.rule.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr STRING::Hot FIELDS[] = {"exposure", "offset", "gamma"};

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  Block block{.key = "expA", .body = {}};
  put(block.body, 1, 2);
  for (const STRING::Hot field : ::FIELDS)
    put(
      block.body, std::bit_cast<std::int32_t>(RECIPE::told(recipe, field)), 4);
  put(block.body, 0, 2);
  return {block};
}

auto made(Body body) -> Taken {
  Numbers all = numbers("exposure");
  static_cast<void>(whole(body, 2));
  for (const STRING::Hot field : ::FIELDS)
    set(all, field, std::bit_cast<Float>(std::uint32_t(whole(body, 4))));
  return {body.good ? made(std::move(all)) : nullptr};
}

const Flag filed = offer({"exposure", "expA", ::told, ::made});

}  // namespace
