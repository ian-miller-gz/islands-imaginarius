// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../text.hpp"
#include "property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::PICTURE;

constexpr STRING::Hot SHOWN[] = {"x",       "y",        "angle",   "size",
                                 "leading", "tracking", "stretch", "slant",
                                 "align",   "fill",     "smooth"};

auto aimed(const Picture &picture) -> const Layer & {
  return PICTURE::layer(picture, picture.aimed);
}

auto drawn(const Picture &picture) -> Flag {
  const Layer &layer = ::aimed(picture);
  return layer.form == PICTURE::TYPE && layer.rule;
}

auto made(const SHEET::Sheet &from) -> SHEET::Sheet {
  SHEET::Sheet sheet{.name = from.name, .title = from.title};
  for (const STRING::Hot id : ::SHOWN)
    if (const Whole at = SHEET::find(from, id); at != NONE)
      sheet.fields.push_back(from.fields[at]);
  for (SHEET::Field &field : sheet.fields) field.role = SHEET::NONE;
  return sheet;
}

auto sheet(const Picture &picture) -> const SHEET::Sheet * {
  static Map<String, SHEET::Sheet> kept;
  const String &name = ::aimed(picture).rule->name;
  const auto at = kept.find(name);
  if (at != kept.end()) return &at->second;
  return &kept.emplace(name, ::made(RECIPE::row(name)->sheet)).first->second;
}

auto wide(const SHEET::Field &field) -> Whole {
  return field.kind == SHEET::COLOUR ? 4 : 1;
}

auto got(const Picture &picture) -> SHEET::Values {
  const Rule &rule = ::aimed(picture).rule;
  const SHEET::Sheet &whole = RECIPE::row(rule->name)->sheet;
  SHEET::Values values;
  for (const SHEET::Field &field : ::sheet(picture)->fields) {
    const Whole at =
      SHEET::place(whole, SHEET::find(whole, field.id), 0, rule->values);
    for (Whole part = 0; part < ::wide(field); ++part)
      values.push_back(rule->values[at + part]);
  }
  return values;
}

auto made(const Picture &picture, const SHEET::Values &values) -> Edit {
  Rule rule = ::aimed(picture).rule;
  auto from = values.begin();
  for (const SHEET::Field &field : ::sheet(picture)->fields) {
    const auto to = from + Integer(::wide(field));
    rule = RECIPE::VECTOR::with(rule, field.id, {from, to});
    from = to;
  }
  return edit(
    STACKED, picture,
    TOOLS::VECTOR::remade(picture, rule, WORK::CREW::share(0.0f)),
    "act.type.changed");
}

const Flag filed = PROPERTY::offer(
  PROPERTY::Case{
    .name = "type",
    .rank = 30,
    .suits = ::drawn,
    .head =
      [](const Picture &picture) {
        return PROPERTY::Head{::aimed(picture).facts.name, "mark.type"};
      },
    .sheet = ::sheet,
    .got = ::got,
    .made = ::made});

}  // namespace
