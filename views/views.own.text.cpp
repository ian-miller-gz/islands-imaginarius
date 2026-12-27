// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <limits>
#include <string_view>

#include "../session.hpp"
#include "views.own.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS::OWN;

constexpr std::string_view TIP = ".tip";
constexpr Float FAR = 1e9f;

auto listed(const String &name, const SHEET::Values &values) -> String {
  String text = name + "=";
  for (const Float value : values) text += std::format("{},", value);
  text.back() = ';';
  return text;
}

auto parts(std::string_view text, Char sign) -> Vector<String> {
  Vector<String> made;
  while (!text.empty()) {
    const Whole end = std::min(text.find(sign), text.size());
    if (end > 0) made.emplace_back(text.substr(0, end));
    text.remove_prefix(std::min(end + 1, text.size()));
  }
  return made;
}

auto numbers(std::string_view text) -> SHEET::Values {
  SHEET::Values made;
  for (const String &part : ::parts(text, ',')) {
    const auto number = SESSION::VALUES::held(part, -::FAR, ::FAR);
    if (!number) return {};
    made.push_back(*number);
  }
  return made;
}

void taken(std::string_view name, const SHEET::Values &values) {
  const Flag tip = name.ends_with(::TIP);
  if (tip) name.remove_suffix(::TIP.size());
  const Kept *own = found(name);
  if (own == nullptr) return;
  const STRING::Hot tool = own->sheet->name;
  if (tip && values.size() == 3)
    return shape(tool, Shape{values[0], values[1], values[2]});
  if (!tip && values.size() == own->values.size()) set(tool, values);
}

}  // namespace

auto PHOTO::VIEWS::OWN::written() -> String {
  String text;
  for (const auto &[sheet, values, shape] : kept()) {
    const String name = sheet->name;
    if (values != SHEET::rest(*sheet)) text += ::listed(name, values);
    if (shape != Shape{})
      text += ::listed(
        name + String(::TIP), {shape.spacing, shape.angle, shape.roundness});
  }
  return text;
}

void PHOTO::VIEWS::OWN::read(const String &text) {
  for (Kept &own : kept()) own = {own.sheet, SHEET::rest(*own.sheet), {}};
  for (const String &part : ::parts(text, ';')) {
    const Whole mid = part.find('=');
    if (mid == String::npos) continue;
    ::taken(
      std::string_view(part).substr(0, mid), ::numbers(part.substr(mid + 1)));
  }
}
