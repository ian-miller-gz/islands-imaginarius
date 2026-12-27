// SPDX-License-Identifier: AGPL-3.0-or-later
#include "psd.rule.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole RANGES = 9, INKS = 4;
constexpr STRING::Hot FIELDS[INKS] = {"cyan", "magenta", "yellow", "black"};

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  Block block{.key = "selc", .body = {}};
  put(block.body, 1, 2);
  put(block.body, PSD::told(recipe, "method"), 2);
  put(block.body, 0, 2 * ::INKS);
  for (Whole range = 0; range < ::RANGES; ++range)
    for (const STRING::Hot field : ::FIELDS)
      put(block.body, PSD::told(recipe, field, range), 2);
  return {block};
}

auto made(Body body) -> Taken {
  Numbers all = numbers("selective");
  static_cast<void>(whole(body, 2));
  set(all, "method", whole(body, 2) != 0 ? 1 : 0);
  static_cast<void>(raw(body, 2 * ::INKS));
  for (Whole range = 0; range < ::RANGES; ++range)
    for (const STRING::Hot field : ::FIELDS)
      set(all, field, Float(integer(body, 2)), range);
  return {body.good ? made(std::move(all)) : nullptr};
}

const Flag filed = offer({"selective", "selc", ::told, ::made});

}  // namespace
