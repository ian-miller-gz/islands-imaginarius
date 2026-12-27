// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.own.hpp"

#include <algorithm>
#include <string_view>
#include <utility>

#include "../cartridge.hpp"
#include "views.own.fields.hpp"
#include "views.own.internal.hpp"

namespace {
using namespace PHOTO;
using PHOTO::VIEWS::OWN::Kept;
using PHOTO::VIEWS::OWN::Shape;

auto named(const Kept &kept) -> std::string_view { return kept.sheet->name; }

auto held(const Shape &shape) -> Shape {
  return {
    std::clamp(shape.spacing, 0.0f, 1000.0f),
    std::clamp(shape.angle, -180.0f, 180.0f),
    std::clamp(shape.roundness, 1.0f, 100.0f)};
}

}  // namespace

auto PHOTO::VIEWS::OWN::kept() -> Vector<Kept> & {
  static Vector<Kept> rows;
  return rows;
}

auto PHOTO::VIEWS::OWN::found(std::string_view tool) -> Kept * {
  const auto at = std::ranges::find(kept(), tool, ::named);
  return at == kept().end() ? nullptr : &*at;
}

auto PHOTO::VIEWS::OWN::offer(const SHEET::Sheet &sheet) -> Flag {
  kept().push_back({&sheet, SHEET::rest(sheet), {}});
  std::ranges::sort(kept(), {}, ::named);
  return true;
}

auto PHOTO::VIEWS::OWN::values(STRING::Hot tool) -> const SHEET::Values & {
  static const SHEET::Values none;
  const Kept *own = found(tool);
  return own == nullptr ? none : own->values;
}

auto PHOTO::VIEWS::OWN::value(STRING::Hot tool, STRING::Hot field) -> Float {
  const Kept *own = found(tool);
  const Flag has =
    own != nullptr && SHEET::find(*own->sheet, field) != PHOTO::NONE;
  return has ? SHEET::told(*own->sheet, own->values, field)
             : FIELDS::resting(field);
}

void PHOTO::VIEWS::OWN::set(STRING::Hot tool, SHEET::Values values) {
  Kept *own = found(tool);
  if (own != nullptr) own->values = SHEET::held(*own->sheet, std::move(values));
}

void PHOTO::VIEWS::OWN::set(
  STRING::Hot tool, STRING::Hot field, Float value) {
  const Kept *own = found(tool);
  if (own == nullptr) return;
  const Whole at = SHEET::find(*own->sheet, field);
  if (at == PHOTO::NONE) return;
  SHEET::Values values = own->values;
  values[SHEET::place(*own->sheet, at, 0, values)] = value;
  set(tool, std::move(values));
}

auto PHOTO::VIEWS::OWN::shape(STRING::Hot tool) -> const Shape & {
  static const Shape round;
  const Kept *own = found(tool);
  return own == nullptr ? round : own->shape;
}

void PHOTO::VIEWS::OWN::shape(STRING::Hot tool, const Shape &shape) {
  if (Kept *own = found(tool)) own->shape = ::held(shape);
}
