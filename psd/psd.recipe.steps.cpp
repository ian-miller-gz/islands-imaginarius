// SPDX-License-Identifier: AGPL-3.0-or-later
#include "psd.rule.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

auto told(STRING::Hot key, const PICTURE::Recipe &recipe, STRING::Hot field)
  -> Vector<Block> {
  Block block{.key = key, .body = {}};
  put(block.body, PSD::told(recipe, field), 2);
  put(block.body, 0, 2);
  return {block};
}

auto made(Body body, STRING::Hot recipe, STRING::Hot field) -> Taken {
  Numbers all = numbers(recipe);
  set(all, field, Float(whole(body, 2)));
  return {body.good ? made(std::move(all)) : nullptr};
}

const Flag filed =
  offer(
    {"posterize", "post",
     [](const PICTURE::Recipe &recipe) {
       return ::told("post", recipe, "levels");
     },
     [](Body body) { return ::made(body, "posterize", "levels"); }}) &&
  offer(
    {"threshold", "thrs",
     [](const PICTURE::Recipe &recipe) {
       return ::told("thrs", recipe, "level");
     },
     [](Body body) { return ::made(body, "threshold", "level"); }}) &&
  offer(
    {"invert", "nvrt",
     [](const PICTURE::Recipe &) -> Vector<Block> {
       return {{.key = "nvrt", .body = {}}};
     },
     [](Body) -> Taken { return {made(numbers("invert"))}; }});

}  // namespace
