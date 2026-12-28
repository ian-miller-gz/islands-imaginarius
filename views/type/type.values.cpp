// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <optional>

#include "../../session.hpp"
#include "type.kept.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SESSION::VALUES::parted;
namespace LETTERS = RECIPE::LETTERS;

constexpr Float TENTH = 10;
constexpr Char BETWEEN = '|';

struct Part {
  STRING::Hot id = "";
  Float least = 0, most = 0;
};
constexpr Part PARTS[] = {
  {"size", 1, 1296},
  {"align", 0, 2},
  {"leading", 0, 5000},
  {"tracking", -200, 1000}};

struct Numbers {
  static auto get() -> PICTURE::Rule { return TYPING::rested(); }
  static void set(const PICTURE::Rule &rule) { TYPING::rest(rule); }
  static void parts(PICTURE::Rule &rule, auto &visit) {
    for (const auto &[id, least, most] : ::PARTS) {
      const Float now = RECIPE::VECTOR::number(*rule, id);
      Whole number = Whole(std::llround((now - least) * ::TENTH));
      visit(
        id, number, Whole{0}, Whole(std::llround((most - least) * ::TENTH)));
      rule = RECIPE::VECTOR::with(rule, id, {Float(number) / ::TENTH + least});
    }
  }
};

auto told(Whole) -> String {
  if (!TYPING::faced()) return "";
  const PICTURE::Recipe &rule = *TYPING::next();
  return TYPING::word(rule, LETTERS::FAMILY) + ::BETWEEN +
         TYPING::word(rule, LETTERS::STYLE) + ::BETWEEN +
         TYPING::word(rule, LETTERS::PLACE);
}

auto taken(Whole, const String &text) -> Flag {
  const Whole one = text.find(::BETWEEN), two = text.find(::BETWEEN, one + 1);
  TYPING::faced() = one != String::npos && two != String::npos;
  if (!TYPING::faced()) return text.empty();
  PICTURE::Rule &rule = TYPING::next();
  rule = LETTERS::said(rule, LETTERS::FAMILY, text.substr(0, one));
  rule =
    LETTERS::said(rule, LETTERS::STYLE, text.substr(one + 1, two - one - 1));
  rule = LETTERS::said(rule, LETTERS::PLACE, text.substr(two + 1));
  return true;
}

const Flag filed = SESSION::VALUES::offer(parted<Numbers>("tool.type")) &&
                   SESSION::VALUES::offer(
                     SESSION::VALUES::Row{
                       .key = "tool.type.font", .get = ::told, .set = ::taken});

}  // namespace
