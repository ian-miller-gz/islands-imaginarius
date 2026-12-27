// SPDX-License-Identifier: AGPL-3.0-or-later
#include "psd.rule.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole TONES = 3;
constexpr STRING::Hot FIELDS[] = {"red", "green", "blue"};

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  Block block{.key = "blnc", .body = {}};
  for (Whole tone = 0; tone < ::TONES; ++tone)
    for (const STRING::Hot field : ::FIELDS)
      put(block.body, PSD::told(recipe, field, tone), 2);
  put(block.body, PSD::told(recipe, "keep"), 1);
  put(block.body, 0, 1);
  return {block};
}

auto made(Body body) -> Taken {
  Numbers all = numbers("balance");
  for (Whole tone = 0; tone < ::TONES; ++tone)
    for (const STRING::Hot field : ::FIELDS)
      set(all, field, Float(integer(body, 2)), tone);
  set(all, "keep", whole(body, 1) != 0 ? 1 : 0);
  return {body.good ? made(std::move(all)) : nullptr};
}

const Flag filed = offer({"balance", "blnc", ::told, ::made});

}  // namespace
