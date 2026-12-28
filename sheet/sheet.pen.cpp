// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "sheet.pen.hpp"
#include "sheet.steps.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SHEET;

constexpr Float CELL = 36, WIDER = 8, FINEST = 99.9999f;
constexpr Whole PLAIN = 4;
constexpr Float AROUND = 12, DOOR = 20, WIDEST = 160;

auto plain(String text) -> String {
  std::ranges::replace(text, '"', '\'');
  std::ranges::replace(text, '\n', ' ');
  return text;
}

auto longest(const PHOTO::SHEET::Field &field) -> Whole {
  Whole longest = 0;
  for (const Float one : {-::FINEST, ::FINEST, field.least, field.most}) {
    const Float held = std::min(std::max(one, field.least), field.most);
    const double cut = field.places == 0 ? Float(Wide(held)) : held;
    longest =
      std::max(longest, PHOTO::SHEET::written(field, Float(cut)).size());
  }
  return longest;
}

}  // namespace

auto PHOTO::SHEET::id(const Pen &pen, const Field &field) -> String {
  return String(pen.sheet.name) + "." + field.id;
}

auto PHOTO::SHEET::shown(const Pen &pen, const Field &field) -> String {
  const String found = name(pen.sheet, field, pen.text);
  return found.empty() ? field.id : found;
}

auto PHOTO::SHEET::cell(const Pen &pen, const Field &field) -> Float {
  const auto wide = [&pen](const Field &one) {
    return ::longest(one) + signs(unit(pen.sheet, one, pen.text));
  };
  Whole most = std::max(wide(field), ::PLAIN);
  if (!pen.frame.line)
    for (const Field &one : pen.sheet.fields)
      if (one.kind == NUMBER) most = std::max(most, wide(one));
  return ::CELL + ::WIDER * Float(most - ::PLAIN);
}

auto PHOTO::SHEET::shares(const Pen &pen, const Field &field, Float room)
  -> Vector<Float> {
  Vector<Float> made;
  Float used = 0;
  for (Whole one = 0; one < field.words.size(); ++one) {
    const Whole count = signs(word(pen.sheet, field, one, pen.text));
    made.push_back(Float(count) * SIGN + ::AROUND);
    used += made.back();
  }
  if (room <= 0 || made.empty()) return made;
  const Float share = std::floor((room - used) / Float(made.size()));
  for (Float &one : made) one += share;
  made.back() += room - used - share * Float(made.size());
  return made;
}

auto PHOTO::SHEET::closest(const Pen &pen, const Field &field) -> Float {
  Float made = 0;
  for (const Float one : shares(pen, field, 0)) made = std::max(made, one);
  return std::min(made + ::DOOR, ::WIDEST);
}

void PHOTO::SHEET::node(
  Pen &pen, const String &head, const Box &box, const String &text,
  Flag inner) {
  pen.made += std::format(
    "{}{} x={:g} y={:g} w={:g} h={:g}", inner ? "    " : "  ", head, box.x,
    box.y, box.w, box.h);
  if (!text.empty()) pen.made += std::format(" text=\"{}\"", ::plain(text));
  pen.made += '\n';
}

void PHOTO::SHEET::label(
  Pen &pen, const String &id, const String &text, const Box &box) {
  node(
    pen, "label " + id + " style=ink size=14", {box.x, box.y + 7, box.w, 16},
    text);
}

void PHOTO::SHEET::hint(Pen &pen, const String &id, const String &text) {
  if (!text.empty())
    pen.made += std::format(
      "  label {}.hint visible=false text=\"{}\"\n", id, ::plain(text));
}
