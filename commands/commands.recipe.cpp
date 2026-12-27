// SPDX-License-Identifier: AGPL-3.0-or-later
#include "commands.recipe.hpp"

#include <algorithm>
#include <charconv>
#include <format>

#include "../views.hpp"

namespace {
using namespace PHOTO;
using SHEET::Field;
using SHEET::Values;

auto number(const String &said) -> std::optional<Float> {
  Float value = 0;
  const auto *end = said.data() + said.size();
  const auto [stop, fault] = std::from_chars(said.data(), end, value);
  if (fault != std::errc{} || stop != end) return std::nullopt;
  return value;
}

auto worded(const Field &field, const String &said) -> std::optional<Float> {
  for (Whole word = 0; word < field.words.size(); ++word)
    if (field.words[word] == said) return Float(word);
  return ::number(said);
}

auto room(const Field &field) -> Whole {
  if (field.kind == SHEET::COLOUR) return 4;
  return field.kind <= SHEET::MARKS ? 1 : 0;
}

auto taken(const Field &field) -> String {
  const Whole resting = Whole(std::max(field.resting, 0.0f));
  if (field.kind == SHEET::COLOUR)
    return std::format("red green blue ({:06x})", resting);
  if (field.words.empty())
    return std::format("{}..{} ({})", field.least, field.most, field.resting);
  String words;
  for (const STRING::Hot word : field.words)
    words += (words.empty() ? "" : "|") + String(word);
  return std::format("{} ({})", words, resting);
}

}  // namespace

auto PHOTO::COMMANDS::RECIPES::read(
  const RECIPE::Row &row, const Vector<String> &said, Whole first)
  -> std::optional<Values> {
  Values values = VIEWS::FORM::filled(row.sheet);
  for (Whole at = first; at < said.size();) {
    const Whole found = SHEET::find(row.sheet, said[at++]);
    if (found == PHOTO::NONE) return std::nullopt;
    const Field &field = row.sheet.fields[found];
    const Whole place = SHEET::place(row.sheet, found, 0, values);
    const Whole count = std::min(::room(field), said.size() - at);
    if (count == 0) return std::nullopt;
    for (Whole one = 0; one < count; ++one) {
      const auto value = ::worded(field, said[at]);
      if (!value && one > 0) break;
      if (!value) return std::nullopt;
      values[place + one] = *value;
      ++at;
    }
  }
  return SHEET::held(row.sheet, values);
}

auto PHOTO::COMMANDS::RECIPES::stated(const RECIPE::Row &row) -> String {
  String line = row.sheet.name;
  for (const Field &field : row.sheet.fields)
    line += std::format(" {} {}", field.id, ::taken(field));
  return line;
}
