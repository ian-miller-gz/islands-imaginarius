// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.quick.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::QUICK;

constexpr Integer ROUND = 2;
constexpr Whole SEEN = 2;

auto hole(const Field &field, Vector<Byte> &seen, Whole from) -> Vector<Whole> {
  Vector<Whole> cells = {from};
  seen[from] = SEEN;
  const auto go = [&](Whole to) {
    if (seen[to] != 0) return;
    seen[to] = SEEN;
    cells.push_back(to);
  };
  for (Whole one = 0; one < cells.size(); ++one) {
    const Whole at = cells[one], x = at % field.wide, y = at / field.wide;
    if (x > 0) go(at - 1);
    if (x + 1 < field.wide) go(at + 1);
    if (y > 0) go(at - field.wide);
    if (y + 1 < field.high) go(at + field.wide);
  }
  return cells;
}

void filled(Field &field) {
  const Whole most = Whole(std::max(field.tip * field.tip / 2, 8.0f));
  Vector<Byte> seen = field.found;
  for (Whole at = 0; at < seen.size(); ++at)
    if (seen[at] == 0)
      if (const auto cells = ::hole(field, seen, at); cells.size() <= most)
        for (const Whole one : cells) field.found[one] = 1;
}

void rounded(Field &field) {
  const Vector<Byte> before = field.found;
  const Integer wide = Integer(field.wide), high = Integer(field.high);
  for (Integer y = 0; y < high; ++y)
    for (Integer x = 0; x < wide; ++x) {
      Whole sum = 0, all = 0;
      for (Integer down = -::ROUND; down <= ::ROUND; ++down)
        for (Integer across = -::ROUND; across <= ::ROUND; ++across) {
          const Integer east = x + across, south = y + down;
          if (east < 0 || south < 0 || east >= wide || south >= high) continue;
          sum += before[Whole(south * wide + east)];
          ++all;
        }
      field.found[Whole(y * wide + x)] = Byte(sum * 2 > all);
    }
}

}  // namespace

void PHOTO::TOOLS::QUICK::mend(Field &field) {
  ::filled(field);
  ::rounded(field);
  for (Whole at = 0; at < field.found.size(); ++at)
    if ((field.lies[at] & CORE) != 0) field.found[at] = 1;
}
