// SPDX-License-Identifier: AGPL-3.0-or-later
#include "type.edit.hpp"

#include <algorithm>
#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS::TYPING;

constexpr std::string_view SPACES = " \n\t";
constexpr Whole SIGNS = 40;

auto begins(const Line &line, Whole first, const String &words) -> Flag {
  if (first == 0 || words.empty()) return false;
  return SPACES.contains(line.words[first - 1]) &&
         !SPACES.contains(words.front());
}

auto stepped(Edit &edit, Vector<Line> &from, Vector<Line> &to) -> Flag {
  if (from.empty()) return false;
  to.push_back(std::exchange(edit.now, from.back()));
  from.pop_back();
  edit.run = APART;
  edit.across.reset();
  return true;
}

}  // namespace

auto PHOTO::VIEWS::TYPING::chosen(const Line &line) -> std::pair<Whole, Whole> {
  return std::minmax(line.at, line.mark);
}

void PHOTO::VIEWS::TYPING::put(Edit &edit, const String &words, Run run) {
  const auto [first, last] = chosen(edit.now);
  if (first == last && words.empty()) return;
  const Flag parted = run == LETTERS && ::begins(edit.now, first, words);
  if (run == APART || run != edit.run || parted) edit.past.push_back(edit.now);
  edit.next.clear();
  edit.run = run;
  edit.across.reset();
  edit.now.words.replace(first, last - first, words);
  edit.now.at = edit.now.mark = first + words.size();
}

void PHOTO::VIEWS::TYPING::seat(Edit &edit, Whole at, Whole mark) {
  const Whole size = edit.now.words.size();
  edit.now.at = std::min(at, size);
  edit.now.mark = std::min(mark, size);
  edit.run = APART;
  edit.across.reset();
}

auto PHOTO::VIEWS::TYPING::undo(Edit &edit) -> Flag {
  return ::stepped(edit, edit.past, edit.next);
}

auto PHOTO::VIEWS::TYPING::redo(Edit &edit) -> Flag {
  return ::stepped(edit, edit.next, edit.past);
}

auto PHOTO::VIEWS::TYPING::blank(const String &words) -> Flag {
  return words.find_first_not_of(::SPACES) == String::npos;
}

auto PHOTO::VIEWS::TYPING::headed(const String &words) -> String {
  const Whole from = words.find_first_not_of(::SPACES);
  if (from == String::npos) return "";
  Whole at = from;
  for (Whole sign = 0; sign < ::SIGNS && at < words.size(); ++sign) {
    if (words[at] == '\n') break;
    UNICODE::decode(words, at);
  }
  const String name = words.substr(from, at - from);
  return name.substr(0, name.find_last_not_of(::SPACES) + 1);
}
