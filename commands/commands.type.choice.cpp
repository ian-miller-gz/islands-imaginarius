// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>

#include "../recipe.hpp"
#include "commands.hpp"
#include "commands.type.hpp"

namespace {
using namespace PHOTO;
using COMMANDS::chosen;
namespace LETTERS = RECIPE::LETTERS;

constexpr STRING::Hot NAME = "write";
constexpr STRING::Hot SET =
  "write set <size | leading | tracking | wide | angle | align | smooth> <n>";
constexpr STRING::Hot FACED = "write font <family>[, <style>]";
constexpr std::array<STRING::Hot, 7> FIELDS = {
  "size", "leading", "tracking", "wide", "angle", "align", "smooth"};
constexpr Whole FIELD = 2, VALUE = 3;

void set(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::VALUE) return COMMANDS::refused(session, ::SET);
  for (const STRING::Hot field : ::FIELDS) {
    if (said[::FIELD] != field) continue;
    const Float value = STRING::number<Float>(said[::VALUE]);
    chosen() = RECIPE::VECTOR::with(chosen(), field, {value});
    return;
  }
  COMMANDS::refused(session, ::SET);
}

void faced(SHELL::Session &session) {
  const String said = COMMANDS::joined(session.arguments, ::FIELD);
  const Whole comma = said.find(", ");
  const String style = comma == String::npos ? "" : said.substr(comma + 2);
  const std::shared_ptr<const FONTS::Book> book = COMMANDS::shelved();
  const FONTS::Face *face = FONTS::face(*book, said.substr(0, comma), style);
  if (face == nullptr) return COMMANDS::refused(session, "no such font");
  chosen() = LETTERS::faced(chosen(), *face);
  session.print(face->family + ", " + face->style);
}

const Flag filed = COMMANDS::offer({::NAME, "set", ::SET, ::set}) &&
                   COMMANDS::offer({::NAME, "font", ::FACED, ::faced});

}  // namespace

auto PHOTO::COMMANDS::chosen() -> PICTURE::Rule & {
  static PICTURE::Rule rule = LETTERS::rule("", FONTS::first(*shelved()), 0, 0);
  return rule;
}

auto PHOTO::COMMANDS::dressed(const PICTURE::Rule &rule) -> PICTURE::Rule {
  PICTURE::Rule made = rule;
  for (const STRING::Hot field : ::FIELDS)
    made = RECIPE::VECTOR::with(
      made, field, {RECIPE::VECTOR::number(*chosen(), field)});
  for (const auto word : {LETTERS::FAMILY, LETTERS::STYLE, LETTERS::PLACE})
    made = LETTERS::said(made, word, chosen()->words[word]);
  return made;
}
