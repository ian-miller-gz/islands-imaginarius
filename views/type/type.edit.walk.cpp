// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "type.edit.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS::TYPING;
using namespace INPUT::KEYS;

auto spaced(const String &words, Whole at) -> Flag {
  return std::string_view(" \n\t").contains(words[at]);
}

auto after(const String &words, Whole at, Flag far) -> Whole {
  if (at >= words.size()) return words.size();
  UNICODE::decode(words, at);
  while (far && at < words.size() && !::spaced(words, at)) ++at;
  while (far && at < words.size() && ::spaced(words, at)) ++at;
  return at;
}

auto before(const String &words, Whole at, Flag far) -> Whole {
  if (at == 0) return 0;
  UNICODE::rewind(words, at);
  while (far && at > 0 && ::spaced(words, at)) --at;
  while (far && at > 0 && !::spaced(words, at - 1)) --at;
  return at;
}

auto rowed(const Line &line, const FONTS::Laid &laid) -> Whole {
  const double y = FONTS::stop(laid, line.words, line.at).y;
  const auto far = [y](const FONTS::Row &row) { return std::abs(row.y - y); };
  return Whole(
    std::ranges::min_element(laid.rows, {}, far) - laid.rows.begin());
}

auto ended(const String &words, const FONTS::Laid &laid, Whole row) -> Whole {
  const auto &[from, to, x, y, w] = laid.rows[row];
  const Flag broken =
    row + 1 < laid.rows.size() && laid.rows[row + 1].from == to && to > from;
  return broken ? ::before(words, to, false) : to;
}

auto level(Edit &edit, const FONTS::Laid &laid, Integer way) -> Whole {
  const Line &now = edit.now;
  const Whole row = ::rowed(now, laid);
  const double x = edit.across.value_or(FONTS::stop(laid, now.words, now.at).x);
  edit.across = x;
  if (way < 0 && row == 0) return 0;
  if (way > 0 && row + 1 >= laid.rows.size()) return now.words.size();
  const double middle = (laid.fall - laid.rise) / 2;
  const double y = laid.rows[row + Whole(way)].y + middle;
  return FONTS::nearest(laid, now.words, {x, y});
}

auto sideways(const Line &line, const Event &event) -> Whole {
  const auto [first, last] = chosen(line);
  const Flag back = event.action == LEFT;
  if (first != last && !event.shift) return back ? first : last;
  return back ? ::before(line.words, line.at, event.control)
              : ::after(line.words, line.at, event.control);
}

auto placed(Edit &edit, const Event &event, const FONTS::Laid &laid) -> Whole {
  const Line &now = edit.now;
  if (event.action == UP) return ::level(edit, laid, -1);
  if (event.action == DOWN) return ::level(edit, laid, 1);
  if (event.action == LEFT || event.action == RIGHT)
    return ::sideways(now, event);
  const Flag home = event.action == HOME;
  if (event.control) return home ? 0 : now.words.size();
  const Whole row = ::rowed(now, laid);
  return home ? laid.rows[row].from : ::ended(now.words, laid, row);
}

}  // namespace

void PHOTO::VIEWS::TYPING::walk(
  Edit &edit, const Event &event, const FONTS::Laid &laid) {
  const Flag level = event.action == UP || event.action == DOWN;
  const Whole at = ::placed(edit, event, laid);
  const std::optional<double> across = level ? edit.across : std::nullopt;
  seat(edit, at, event.shift ? edit.now.mark : at);
  edit.across = across;
}
