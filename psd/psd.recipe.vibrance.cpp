// SPDX-License-Identifier: AGPL-3.0-or-later
#include "psd.rule.hpp"
#include "psd.terms.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole BARE = 24;

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  Block block{.key = "vibA", .body = {}};
  begin(block.body, 2);
  number(block.body, "vibrance", PSD::told(recipe, "vibrance"));
  number(block.body, "Strt", PSD::told(recipe, "saturation"));
  return {block};
}

auto made(Body body) -> Taken {
  const Terms terms = PSD::terms(body);
  if (terms.empty() && left(body) > ::BARE) return {};
  Numbers all = numbers("vibrance");
  set(all, "vibrance", Float(number(terms, "vibrance")));
  set(all, "saturation", Float(number(terms, "Strt")));
  return {made(std::move(all))};
}

const Flag filed = offer({"vibrance", "vibA", ::told, ::made});

}  // namespace
