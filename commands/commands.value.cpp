// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <optional>
#include <string_view>

#include "../sheet.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SHEET::Field;

constexpr STRING::Hot NAME = "value", USE = "value <field> <number or word>";
constexpr Whole WANTED = 3;

auto told(const Field &field, Float value) -> String {
  const Whole word = Whole(value);
  const Flag worded = word < field.words.size();
  return std::format(
    " {} {}", field.id,
    worded ? field.words[word] : SHEET::written(field, value));
}

void listed(SHELL::Session &session, const ROSTER::Tool &tool) {
  const SHEET::Values values = tool.got();
  String line = std::format("value {}", tool.options->name);
  for (Whole one = 0; one < tool.options->fields.size(); ++one) {
    const Whole at = SHEET::place(*tool.options, one, 0, values);
    if (at < values.size())
      line += ::told(tool.options->fields[one], values[at]);
  }
  line += OPTIONS::GET::barred() ? " bars yes" : " bars no";
  session.print(line);
}

auto taken(const Field &field, const String &said) -> std::optional<Float> {
  const auto at = std::ranges::find(field.words, std::string_view(said));
  if (at != field.words.end()) return Float(at - field.words.begin());
  return SHEET::read(field, said);
}

void turned(SHELL::Session &session) {
  const ROSTER::Tool &tool = ROSTER::GET::options();
  if (tool.options == nullptr)
    return COMMANDS::refused(session, "the tool in hand has no options");
  const Vector<String> &said = session.arguments;
  if (said.size() == 1) return ::listed(session, tool);
  const Whole field =
    said.size() == ::WANTED ? SHEET::find(*tool.options, said[1]) : NONE;
  if (field == NONE) return COMMANDS::refused(session, ::USE);
  const auto number = ::taken(tool.options->fields[field], said.back());
  if (!number) return COMMANDS::refused(session, ::USE);
  SHEET::Values values = tool.got();
  values[SHEET::place(*tool.options, field, 0, values)] = *number;
  tool.set(SHEET::held(*tool.options, values));
  ::listed(session, tool);
}

const Flag filed = COMMANDS::offer({::NAME, "", ::USE, ::turned});

}  // namespace
