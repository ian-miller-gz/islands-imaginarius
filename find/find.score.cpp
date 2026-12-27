// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <utility>

#include "find.internal.hpp"

namespace {
using namespace PHOTO::FIND;

constexpr Char BLANK = ' ';
constexpr std::string_view AND = "and ";
constexpr Whole ALL = 1000, FRONT = 800, WORD = 600, LETTERS = 500, PART = 400;
constexpr Whole OTHER = 100, ROAD = 200;

constexpr std::array<std::pair<STRING::Hot, STRING::Hot>, 3> SPELLED = {
  {{"color", "colour"}, {"gray", "grey"}, {"center", "centre"}}};

auto initials(const String &text) -> String {
  String letters;
  for (Whole at = 0; at < text.size(); ++at)
    if (
      (at == 0 || text[at - 1] == ::BLANK) &&
      !std::string_view(text).substr(at).starts_with(::AND))
      letters += text[at];
  return letters;
}

auto rated(const String &text, const String &sought) -> Whole {
  if (sought.empty() || text.empty()) return 0;
  if (text == sought) return ::ALL;
  if (text.starts_with(sought)) return ::FRONT;
  if (text.contains(::BLANK + sought)) return ::WORD;
  if (sought.size() > 1 && ::initials(text).starts_with(sought))
    return ::LETTERS;
  return text.contains(sought) ? ::PART : 0;
}

struct Names {
  String text, also, path;
};

auto rated(const Names &names, const String &sought) -> Whole {
  const Whole other = ::rated(names.also, sought);
  const Whole road = ::rated(names.path, sought);
  return std::max(
    {::rated(names.text, sought), other > 0 ? other - ::OTHER : 0,
     road > 0 ? road - ::ROAD : 0});
}

auto apart(const Names &names, const String &sought) -> Whole {
  Whole least = ::ALL;
  for (const String &word : STRING::split(sought, ::BLANK))
    if (word + ::BLANK != ::AND || sought.size() < ::AND.size())
      least = std::min(least, ::rated(names, word));
  return least;
}

}  // namespace

auto PHOTO::FIND::spellings(const String &sought) -> Vector<String> {
  Vector<String> all = {folded(sought)};
  String other = all.front();
  for (const auto &[one, another] : ::SPELLED)
    for (Whole at = other.find(one); at != String::npos;
         at = other.find(one, at + String(another).size()))
      other.replace(at, String(one).size(), another);
  if (other != all.front()) all.push_back(other);
  return all;
}

auto PHOTO::FIND::score(const Entry &entry, const Vector<String> &spellings)
  -> Whole {
  const Names names = {
    folded(entry.text), folded(entry.also), folded(entry.path)};
  Whole best = 0;
  for (const String &sought : spellings)
    best = std::max({best, ::rated(names, sought), ::apart(names, sought)});
  return best;
}

auto PHOTO::FIND::score(const Entry &entry, const String &sought) -> Whole {
  return score(entry, spellings(sought));
}
