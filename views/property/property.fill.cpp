// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../recipe.hpp"
#include "../../text.hpp"
#include "property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::PICTURE;

constexpr STRING::Hot MARKS[] = {"mark.gradient", "mark.bucket"};

auto rule(const Picture &picture) -> const Rule & {
  return PICTURE::layer(picture, picture.aimed).rule;
}

auto fills(const Picture &picture) -> Flag {
  const Layer &layer = PICTURE::layer(picture, picture.aimed);
  return layer.form == PICTURE::FILL && layer.rule;
}

auto known(const Picture &picture) -> Flag {
  return ::fills(picture) && RECIPE::row(::rule(picture)->name) != nullptr;
}

auto plain(const Picture &picture) -> Flag {
  return ::rule(picture)->name == RECIPE::FILLS::SOLID;
}

auto headed(const Picture &picture) -> PROPERTY::Head {
  const RECIPE::Row *row = RECIPE::row(::rule(picture)->name);
  if (row == nullptr)
    return {PICTURE::layer(picture, picture.aimed).facts.name, ::MARKS[0]};
  return {PHOTO::TEXT::get(row->sheet.title), ::MARKS[Whole(::plain(picture))]};
}

auto made(const Picture &picture, const SHEET::Values &values) -> Edit {
  const Rule rule = RECIPE::made(::rule(picture)->name, values);
  return PICTURE::edit(
    STACKED, picture, TOOLS::COAT::remade(picture, rule, WORK::alone()),
    "fill.solid.title");
}

auto want(const Picture &picture, const SHEET::Values &values) -> BAKE::Want {
  if (::plain(picture)) return {};
  return {.rule = RECIPE::made(::rule(picture)->name, values), .kept = true};
}

const Flag filed =
  PROPERTY::offer(
    PROPERTY::Case{
      .name = "fill",
      .rank = 30,
      .suits = ::known,
      .head = ::headed,
      .sheet =
        [](const Picture &picture) {
          return &RECIPE::row(::rule(picture)->name)->sheet;
        },
      .got = [](const Picture &picture) { return ::rule(picture)->values; },
      .made = ::made,
      .want = ::want,
      .worked = "fill.gradient.title",
      .footed = true}) &&
  PROPERTY::offer(
    PROPERTY::Case{
      .name = "fill.newer",
      .rank = 31,
      .suits = ::fills,
      .head = ::headed,
      .said =
        [](const Picture &) { return PHOTO::TEXT::get("property.newer"); }});

}  // namespace
