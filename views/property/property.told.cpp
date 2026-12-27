// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
}  // namespace

auto PHOTO::VIEWS::PROPERTY::put(const String &field, Float value, Whole page)
  -> Flag {
  renew();
  const auto &[held, sheet, wide, deep, told, turn, text] = stands();
  const Whole place = sheet == nullptr ? NONE : SHEET::find(*sheet, field);
  if (place == NONE) return false;
  SHEET::Values values = held->got(seen());
  const Whole at = SHEET::place(*sheet, place, page, values);
  if (at >= values.size()) return false;
  values[at] = value;
  land(SHEET::held(*sheet, std::move(values)));
  return true;
}

auto PHOTO::VIEWS::PROPERTY::GET::told() -> String {
  renew();
  const auto &[held, sheet, wide, deep, told, turn, text] = stands();
  if (held == nullptr) return "properties none";
  const PICTURE::Picture &picture = seen();
  String line = std::format("properties {}", held->name);
  if (sheet != nullptr) line += std::format(" {}", sheet->name);
  if (held->said != nullptr) line += " " + held->said(picture);
  if (held->got == nullptr) return line;
  for (const Float value : held->got(picture))
    line += std::format(" {:g}", value);
  return line;
}
