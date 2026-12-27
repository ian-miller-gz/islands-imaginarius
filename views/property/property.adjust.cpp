// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::PICTURE;

constexpr STRING::Hot NEWER = "property.newer";

auto aimed(const Picture &picture) -> const Layer & {
  return PICTURE::layer(picture, picture.aimed);
}

auto row(const Picture &picture) -> const RECIPE::Row * {
  const Rule &rule = ::aimed(picture).rule;
  return rule ? RECIPE::row(rule->name) : nullptr;
}

auto adjusts(const Picture &picture) -> Flag {
  return ::aimed(picture).form == ADJUSTMENT;
}

auto known(const Picture &picture) -> Flag {
  return ::adjusts(picture) && ::row(picture) != nullptr;
}

auto headed(const Picture &picture) -> PROPERTY::Head {
  const RECIPE::Row *row = ::row(picture);
  if (row == nullptr) return {::aimed(picture).facts.name, "mark.adjust"};
  return {
    PHOTO::TEXT::get(row->sheet.title), LAYERS::mark(row->sheet.name)};
}

auto got(const Picture &picture) -> SHEET::Values {
  return ::aimed(picture).rule->values;
}

auto made(const Picture &picture, const SHEET::Values &values) -> Edit {
  const Rule &rule = ::aimed(picture).rule;
  return STACK::ruled(
    picture, picture.aimed, RECIPE::made(rule->name, values, rule->words));
}

const Flag filed =
  PROPERTY::offer(
    PROPERTY::Case{
      .name = "adjustment",
      .rank = 20,
      .suits = ::known,
      .head = ::headed,
      .sheet =
        [](const Picture &picture) { return PROPERTY::pared(*::row(picture)); },
      .got = ::got,
      .made = ::made,
      .footed = true}) &&
  PROPERTY::offer(
    PROPERTY::Case{
      .name = "newer",
      .rank = 21,
      .suits = ::adjusts,
      .head = ::headed,
      .said = [](const Picture &) { return PHOTO::TEXT::get(::NEWER); }});

}  // namespace
