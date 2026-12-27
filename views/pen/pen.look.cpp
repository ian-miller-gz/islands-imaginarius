// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <span>

#include "../views.own.hpp"
#include "pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace COLOURS = SESSION::COLOURS;

constexpr Whole PARTS = 4;
constexpr STRING::Hot LOOKS[] = {"fill", "stroke", "width"};

struct Own {
  Flag set = false;
  PICTURE::Colour foreground;
};
Own own;

auto numbers(PICTURE::Colour colour) -> SHEET::Values {
  return {
    Float(colour.red), Float(colour.green), Float(colour.blue),
    Float(colour.alpha)};
}

auto part(SHEET::Values &values, STRING::Hot id) -> std::span<Float> {
  const SHEET::Sheet &sheet = PEN::sheet();
  const Whole field = SHEET::find(sheet, id);
  return std::span(values).subspan(
    SHEET::place(sheet, field, 0, values),
    sheet.fields[field].kind == SHEET::COLOUR ? ::PARTS : 1);
}

auto next() -> SHEET::Values {
  SHEET::Values values = OWN::values(PEN::PEN);
  const PICTURE::Colour first = COLOURS::GET::first();
  ::own.set = ::own.set && ::own.foreground == first;
  if (!::own.set)
    std::ranges::copy(::numbers(first), ::part(values, "fill").begin());
  return values;
}

auto worn() -> PICTURE::Rule {
  return PEN::act().fresh || !PEN::shapes() ? nullptr : PEN::act().read;
}

auto worn(const PICTURE::Recipe &recipe, STRING::Hot id) -> SHEET::Values {
  if (std::string_view(id) == "width")
    return {RECIPE::VECTOR::number(recipe, id)};
  return ::numbers(RECIPE::VECTOR::colour(recipe, id));
}

}  // namespace

auto PHOTO::VIEWS::PEN::got() -> SHEET::Values {
  SHEET::Values values = ::next();
  if (const PICTURE::Rule rule = ::worn())
    for (const STRING::Hot id : ::LOOKS)
      std::ranges::copy(::worn(*rule, id), ::part(values, id).begin());
  return values;
}

void PHOTO::VIEWS::PEN::set(const SHEET::Values &values) {
  SHEET::Values before = got(), after = values, kept = ::next();
  kept.front() = values.front();
  PICTURE::Rule rule = ::worn();
  for (const STRING::Hot id : ::LOOKS) {
    const std::span<Float> one = ::part(after, id);
    if (std::ranges::equal(one, ::part(before, id))) continue;
    std::ranges::copy(one, ::part(kept, id).begin());
    if (std::string_view(id) == "fill") ::own = {true, COLOURS::GET::first()};
    if (rule) rule = RECIPE::VECTOR::with(rule, id, {one.begin(), one.end()});
  }
  if (rule && rule != ::worn()) wear(rule);
  OWN::set(PEN, kept);
}

auto PHOTO::VIEWS::PEN::shapes() -> Flag { return OWN::value(PEN, "mode") < 1; }

auto PHOTO::VIEWS::PEN::dressed() -> PICTURE::Rule {
  PICTURE::Rule made = RECIPE::made(RECIPE::FIGURE::PATH, {});
  SHEET::Values values = ::next();
  for (const STRING::Hot id : ::LOOKS) {
    const std::span<Float> one = ::part(values, id);
    if (!shapes()) std::ranges::fill(one, 0.0f);
    made = RECIPE::VECTOR::with(made, id, {one.begin(), one.end()});
  }
  return made;
}
