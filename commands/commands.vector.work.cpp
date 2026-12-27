// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <optional>

#include "commands.ink.hpp"
#include "commands.vector.hpp"

namespace {
using namespace PHOTO;

auto coloured(const String &said) -> std::optional<SHEET::Values> {
  const auto ink = COMMANDS::inked(said);
  if (!ink) return std::nullopt;
  return SHEET::Values{
    Float(ink->red), Float(ink->green), Float(ink->blue), Float(ink->alpha)};
}

auto valued(const SHEET::Field &field, const String &said)
  -> std::optional<SHEET::Values> {
  if (field.kind == SHEET::COLOUR) return ::coloured(said);
  for (Whole word = 0; word < field.words.size(); ++word)
    if (said == field.words[word]) return SHEET::Values{Float(word)};
  if (said.empty()) return std::nullopt;
  return SHEET::Values{STRING::number<Float>(said)};
}

}  // namespace

auto PHOTO::COMMANDS::paired(const Vector<String> &said, Whole first)
  -> Fields {
  Fields fields;
  for (Whole at = first; at < said.size(); at += 2)
    fields.emplace_back(said[at], at + 1 < said.size() ? said[at + 1] : "");
  return fields;
}

auto PHOTO::COMMANDS::told(PICTURE::Rule rule, const Fields &fields)
  -> PICTURE::Rule {
  const SHEET::Sheet &sheet = RECIPE::VECTOR::figure(rule->name)->sheet;
  for (const auto &[name, said] : fields) {
    const Whole at = SHEET::find(sheet, name);
    if (at == NONE) return nullptr;
    const auto values = ::valued(sheet.fields[at], said);
    if (!values) return nullptr;
    rule = RECIPE::VECTOR::with(rule, sheet.fields[at].id, *values);
  }
  return rule;
}

auto PHOTO::COMMANDS::stated(
  const PICTURE::Recipe &recipe, const SHEET::Field &field) -> String {
  if (field.kind != SHEET::COLOUR) {
    const Float value = RECIPE::VECTOR::number(recipe, field.id);
    if (field.words.empty()) return std::format("{:g}", value);
    return field.words[Whole(value) % field.words.size()];
  }
  const auto [red, green, blue, alpha] =
    RECIPE::VECTOR::colour(recipe, field.id);
  return std::format(
    "#{:02x}{:02x}{:02x}{:02x}", Word(red), Word(green), Word(blue),
    Word(alpha));
}
