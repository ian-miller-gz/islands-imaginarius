// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.slots.hpp"

#include <algorithm>
#include <iterator>
#include <tuple>

namespace {
using namespace PHOTO;
using TOOLS::SLOTS::Seat;

constexpr Whole ENDS[] = {5, 12, 15};

auto grouped(Whole slot) -> Whole {
  return Whole(
    std::ranges::count_if(::ENDS, [&](Whole end) { return slot > end; }));
}

auto within(const Vector<Seat> &tools, Whole tool, Whole slot) -> Flag {
  return tool < tools.size() && tools[tool].slot == slot;
}

auto recent(const Vector<Seat> &tools, Whole slot) -> Whole {
  const Vector<Whole> own = TOOLS::SLOTS::members(tools, slot);
  const auto at = std::ranges::min_element(
    own, {}, [&](Whole tool) { return tools[tool].used; });
  return at == own.end() ? NONE : *at;
}

}  // namespace

auto PHOTO::TOOLS::SLOTS::members(const Vector<Seat> &tools, Whole slot)
  -> Vector<Whole> {
  Vector<Whole> own;
  for (Whole tool = 0; tool < tools.size(); ++tool)
    if (tools[tool].slot == slot) own.push_back(tool);
  std::ranges::stable_sort(
    own, {}, [&](Whole tool) { return tools[tool].rank; });
  return own;
}

auto PHOTO::TOOLS::SLOTS::next(
  const Vector<Seat> &tools, Whole hand, Whole slot) -> Whole {
  if (!::within(tools, hand, slot)) return ::recent(tools, slot);
  const Vector<Whole> own = members(tools, slot);
  const auto after = std::next(std::ranges::find(own, hand));
  return after == own.end() ? own.front() : *after;
}

auto PHOTO::TOOLS::SLOTS::shown(
  const Vector<Seat> &tools, Whole hand, Whole slot) -> Whole {
  return ::within(tools, hand, slot) ? hand : ::recent(tools, slot);
}

auto PHOTO::TOOLS::SLOTS::laid(const Vector<Whole> &filled, Whole columns)
  -> Laid {
  Laid laid{.deep = EDGE};
  Whole across = 0, group = NONE;
  for (const Whole slot : filled) {
    const Whole now = ::grouped(slot);
    const Flag begins = group != NONE && now != group;
    if (across == columns || begins) across = 0;
    if (begins) {
      laid.rules.push_back(laid.deep + GAP / 2 - (PITCH - DEEP) / 2);
      laid.deep += GAP;
    }
    group = now;
    if (across == 0) laid.deep += PITCH;
    laid.places.push_back({EDGE + Float(across) * ACROSS, laid.deep - PITCH});
    ++across;
  }
  return laid;
}
