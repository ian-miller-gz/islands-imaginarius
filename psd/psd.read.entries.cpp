// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "psd.read.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole NUMBER = 4, SHORT = 2, HEAD = 12;
constexpr STRING::Hot DEEP = "Lr16", OTHER = "Layr";

auto behind(Body body) -> Body {
  static_cast<void>(part(body, whole(body, ::NUMBER)));
  while (left(body) >= ::HEAD) {
    static_cast<void>(raw(body, ::NUMBER));
    const String key = text(body, ::NUMBER);
    const Whole count = whole(body, ::NUMBER);
    const Body one = part(body, count);
    if (key == ::DEEP || key == ::OTHER) return one;
    const Whole over = (::NUMBER - count % ::NUMBER) % ::NUMBER;
    static_cast<void>(raw(body, std::min(over, left(body))));
  }
  return {};
}

}  // namespace

auto PHOTO::PSD::entries(const File &file) -> Entries {
  Body all = file.layers;
  Body body = part(all, whole(all, ::NUMBER));
  if (left(body) < ::SHORT) body = ::behind(all);
  Entries made;
  if (left(body) < ::SHORT) return made;
  const Integer count = integer(body, ::SHORT);
  made.clear = count < 0;
  for (Integer at = 0; at < std::abs(count) && body.good; ++at)
    made.all.push_back(entry(body));
  for (Entry &one : made.all) {
    if (file.mode == GREY) one.rule = greyed(one.rule);
    for (Lane &lane : one.lanes) lane.data = part(body, lane.size);
  }
  made.good = body.good;
  return made;
}

auto PHOTO::PSD::passed(const Entry &entry, PICTURE::Size size) -> Flag {
  const PICTURE::Window &room = entry.room, all = kept(entry, size);
  const Flag none = room.from.x == room.to.x || room.from.y == room.to.y;
  return !none && (room.from.x < all.from.x || room.from.y < all.from.y ||
                   room.to.x > all.to.x || room.to.y > all.to.y);
}

auto PHOTO::PSD::kept(const Entry &entry, PICTURE::Size size)
  -> PICTURE::Window {
  const PICTURE::Window veil = entry.veiled ? entry.veil : PICTURE::Window{};
  return PICTURE::BEYOND::room(PICTURE::BEYOND::joined(entry.room, veil), size);
}

auto PHOTO::PSD::seen(const PICTURE::Window &room, PICTURE::Size size)
  -> PICTURE::Window {
  const Integer wide = Integer(size.w), high = Integer(size.h);
  const PICTURE::Window made{
    {std::clamp<Integer>(room.from.x, 0, wide),
     std::clamp<Integer>(room.from.y, 0, high)},
    {std::clamp<Integer>(room.to.x, 0, wide),
     std::clamp<Integer>(room.to.y, 0, high)}};
  if (made.from.x >= made.to.x || made.from.y >= made.to.y) return {};
  return made;
}
