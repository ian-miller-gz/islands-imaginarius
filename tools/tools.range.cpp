// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "tools.range.hpp"

#include <algorithm>
#include <array>

#include "../composite.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using TOOLS::RANGE::Rule;

constexpr Whole LEVELS = 256;
constexpr Integer FULL = PALETTE::WHOLE;
using Table = std::array<Channel, LEVELS>;

struct Likeness {
  Table red, green, blue, worth;
};

auto beyond(Channel low, Channel high) -> Table {
  Table table;
  for (Whole at = 0; at < LEVELS; ++at) {
    const Integer level = Integer(at);
    table[at] = Channel(
      std::max({Integer(low) - level, level - Integer(high), Integer{0}}));
  }
  return table;
}

auto worth(Float fuzziness) -> Table {
  Table table;
  for (Whole at = 0; at < LEVELS; ++at) {
    const Float part = 1.0f - Float(at) / (fuzziness + 1.0f);
    table[at] = Channel(std::max(part, 0.0f) * Float(FULL) + 0.5f);
  }
  return table;
}

auto likeness(const Vector<Colour> &samples, Float fuzziness) -> Likeness {
  const auto [red, most] = std::ranges::minmax(samples, {}, &Colour::red);
  const auto [green, more] = std::ranges::minmax(samples, {}, &Colour::green);
  const auto [blue, much] = std::ranges::minmax(samples, {}, &Colour::blue);
  return {
    ::beyond(red.red, most.red), ::beyond(green.green, more.green),
    ::beyond(blue.blue, much.blue), ::worth(fuzziness)};
}

auto told(const Likeness &like, Colour one) -> Channel {
  return like.worth[std::max(
    {like.red[one.red], like.green[one.green], like.blue[one.blue]})];
}

struct Asked {
  Vector<Likeness> in, out;
};

auto asked(const Rule &rule) -> Asked {
  Asked made;
  if (!rule.samples.in.empty())
    made.in = {::likeness(rule.samples.in, rule.fuzziness)};
  for (const Colour one : rule.samples.out)
    made.out.push_back(::likeness({one}, rule.fuzziness / 2.0f));
  return made;
}

auto shaded(const Tile &tile, const Asked &asked) -> Shade {
  if (!tile) return nullptr;
  Cells cells;
  for (Whole at = 0; at < cells.size(); ++at) {
    const Colour one = (*tile)[at];
    Whole level = Whole(::told(asked.in.front(), one));
    for (const Likeness &out : asked.out)
      level = std::min(level, Whole(FULL) - ::told(out, one));
    cells[at] = Channel((level * one.alpha + LEVELS / 2 - 1) / Whole(FULL));
  }
  return shade(cells);
}

}  // namespace

auto PHOTO::TOOLS::RANGE::covered(
  const Picture &picture, const Rule &rule, const WORK::Share &share) -> Cover {
  const Asked wanted = ::asked(rule);
  Vector<Dab> dabs(wanted.in.empty() ? 0 : tiles(picture.size));
  const Flag made = share(dabs.size(), [&](Whole tile) {
    dabs[tile] = {tile, ::shaded(COMPOSITE::tile(picture, tile), wanted)};
    return true;
  });
  const Cover like = with(Cover{picture.size}, made ? dabs : Vector<Dab>{});
  return rule.invert ? rest(like) : like;
}
