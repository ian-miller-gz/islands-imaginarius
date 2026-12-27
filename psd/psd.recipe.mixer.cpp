// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "psd.rule.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole COLOURED = 3, UNREAD = 2;
constexpr STRING::Hot FIELDS[] = {"red", "green", "blue"};
constexpr std::int64_t LAST[] = {
  0, 0, 0, 100, 0};

auto stated(const PICTURE::Recipe &recipe, STRING::Hot field, Whole page)
  -> std::int64_t {
  if (PSD::told(recipe, "monochrome") == 0)
    return PSD::told(recipe, field, page);
  return std::llround(
    RECIPE::TONE::luminosity(
      {RECIPE::told(recipe, field, 0), RECIPE::told(recipe, field, 1),
       RECIPE::told(recipe, field, 2)}));
}

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  Block block{.key = "mixr", .body = {}};
  put(block.body, 1, 2);
  put(block.body, PSD::told(recipe, "monochrome"), 2);
  for (Whole page = 0; page < ::COLOURED; ++page) {
    for (const STRING::Hot field : ::FIELDS)
      put(block.body, ::stated(recipe, field, page), 2);
    put(block.body, 0, ::UNREAD);
    put(block.body, ::stated(recipe, "constant", page), 2);
  }
  for (const std::int64_t one : ::LAST) put(block.body, one, 2);
  return {block};
}

void set(Numbers &all, Body &body, Whole page) {
  for (const STRING::Hot field : ::FIELDS)
    PSD::set(all, field, Float(integer(body, 2)), page);
  static_cast<void>(raw(body, ::UNREAD));
  PSD::set(all, "constant", Float(integer(body, 2)), page);
}

auto made(Body body) -> Taken {
  Numbers all = numbers("mixer");
  static_cast<void>(whole(body, 2));
  const Flag grey = whole(body, 2) != 0;
  const Body first = body;
  for (Whole page = 0; page < ::COLOURED; ++page) {
    if (grey) body = first;
    ::set(all, body, page);
  }
  PSD::set(all, "monochrome", grey ? 1 : 0);
  return {body.good ? made(std::move(all)) : nullptr};
}

const Flag filed = offer({"mixer", "mixr", ::told, ::made});

}  // namespace
