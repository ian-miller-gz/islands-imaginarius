// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "shape.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace COLOURS = SESSION::COLOURS;

constexpr STRING::Hot FILL = "fill";

struct Kept {
  SHEET::Values values;
  Flag own = false;
  PICTURE::Colour foreground;
};

auto state(std::string_view tool) -> Kept & {
  static Map<String, Kept> all;
  const auto [at, fresh] = all.try_emplace(String(tool));
  if (fresh) at->second.values = SHEET::rest(SHAPE::sheet(tool));
  return at->second;
}

auto next() -> SHEET::Values {
  Kept &now = ::state(SHAPE::hand());
  const PICTURE::Colour first = COLOURS::GET::first();
  now.own = now.own && now.foreground == first;
  const Whole field = SHEET::find(SHAPE::sheet(SHAPE::hand()), ::FILL);
  if (!now.own) SHAPE::lay(now.values, field, SHAPE::numbers(first));
  return now.values;
}

auto changed(const SHEET::Values &values) -> PICTURE::Rule {
  const SHEET::Sheet &own = SHAPE::sheet(SHAPE::hand());
  return SHEET::told(own, values, "mode") > 0 ? nullptr : SHAPE::current();
}

}  // namespace

auto PHOTO::VIEWS::SHAPE::kept(std::string_view tool) -> SHEET::Values & {
  return ::state(tool).values;
}

auto PHOTO::VIEWS::SHAPE::got() -> SHEET::Values {
  SHEET::Values values = ::next();
  const PICTURE::Rule rule = ::changed(values);
  if (!rule) return values;
  const SHEET::Sheet &own = sheet(hand());
  for (Whole field = 0; field < own.fields.size(); ++field)
    if (const SHEET::Values worn = SHAPE::worn(*rule, own.fields[field].id);
        !worn.empty())
      SHAPE::lay(values, field, worn);
  return values;
}

void PHOTO::VIEWS::SHAPE::set(const SHEET::Values &values) {
  const SHEET::Values before = got();
  const PICTURE::Rule old = ::changed(before);
  PICTURE::Rule rule = old;
  Kept &now = ::state(hand());
  const SHEET::Sheet &own = sheet(hand());
  for (Whole field = 0; field < own.fields.size(); ++field) {
    const SHEET::Values one = SHAPE::part(values, field);
    if (one == SHAPE::part(before, field)) continue;
    SHAPE::lay(now.values, field, one);
    if (rule) rule = RECIPE::VECTOR::with(rule, own.fields[field].id, one);
    if (own.fields[field].id == std::string_view(::FILL))
      now.own = true, now.foreground = COLOURS::GET::first();
  }
  if (rule && *rule != *old) give(rule);
}

auto PHOTO::VIEWS::SHAPE::told(STRING::Hot field) -> Float {
  return SHEET::told(sheet(hand()), got(), field);
}

auto PHOTO::VIEWS::SHAPE::rule() -> PICTURE::Rule {
  const SHEET::Values values = ::next();
  const SHEET::Sheet &own = sheet(hand());
  PICTURE::Rule rule = RECIPE::made(hand(), {});
  for (Whole at = 0; at < own.fields.size(); ++at)
    rule = RECIPE::VECTOR::with(rule, own.fields[at].id, SHAPE::part(values, at));
  return rule;
}
