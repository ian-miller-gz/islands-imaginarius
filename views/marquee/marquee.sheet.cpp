// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "marquee.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SHEET::Field;
using SHEET::Sheet;
using SHEET::Values;
namespace SELECT = MARQUEE::SELECT;

constexpr Float WIDEST = PICTURE::MOST, SOFTEST = 1000.0f;

auto side(STRING::Hot id) -> Field {
  return {.id = id, .least = 1, .most = ::WIDEST, .resting = 1, .bend = 3};
}

auto offered(STRING::Hot tool, Flag smooth, Flag boxed) -> Sheet {
  Sheet sheet{
    tool,
    "",
    {{.id = "join",
      .kind = SHEET::MARKS,
      .words = {"replace", "add", "subtract", "intersect"}},
     {.id = "feather", .most = ::SOFTEST, .bend = 3}}};
  Vector<Field> &fields = sheet.fields;
  if (smooth)
    fields.push_back(
      {.id = "smooth", .kind = SHEET::TICK, .most = 1, .resting = 1});
  if (!boxed) return sheet;
  fields.push_back(
    {.id = "style",
     .kind = SHEET::CHOICE,
     .words = {"normal", "ratio", "fixed"}});
  fields.push_back(::side("width"));
  fields.push_back(::side("height"));
  return sheet;
}

auto number(const MARQUEE::Choice &choice, std::string_view id) -> Float {
  if (id == "join") return Float(SELECTION::GET::join());
  if (id == "feather") return choice.feather;
  if (id == "smooth") return Float(choice.smooth);
  if (id == "style") return Float(choice.rule.style);
  return id == "width" ? choice.rule.wide : choice.rule.high;
}

void restyled(MARQUEE::Choice &choice, SELECT::Style style) {
  choice.rests[choice.rule.style] = choice.rule;
  choice.rule = choice.rests[style];
}

}  // namespace

auto PHOTO::VIEWS::MARQUEE::sheet(STRING::Hot tool) -> const Sheet & {
  static const Sheet sheets[] = {
    ::offered(BOX, false, true), ::offered(ELLIPSE, true, true),
    ::offered(LASSO, true, false)};
  return *std::ranges::find(sheets, std::string_view(tool), &Sheet::name);
}

auto PHOTO::VIEWS::MARQUEE::got(STRING::Hot tool) -> Values {
  Values values;
  for (const Field &field : sheet(tool).fields)
    values.push_back(::number(choice(tool), field.id));
  return values;
}

void PHOTO::VIEWS::MARQUEE::set(STRING::Hot tool, const Values &values) {
  Choice &now = choice(tool);
  const Sheet &own = sheet(tool);
  const auto told = [&](STRING::Hot id) {
    return SHEET::told(own, values, id);
  };
  SELECTION::choose(SELECT::Join(Whole(told("join"))));
  now.feather = told("feather");
  if (SHEET::find(own, "smooth") != NONE) now.smooth = told("smooth") > 0.5f;
  if (!boxed(tool)) return;
  const SELECT::Style style = SELECT::Style(Whole(told("style")));
  if (style != now.rule.style) return ::restyled(now, style);
  now.rule.wide = told("width");
  now.rule.high = told("height");
}
