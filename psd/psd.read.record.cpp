// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../composite.hpp"
#include "psd.read.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole NUMBER = 4, SHORT = 2, LANES = 56, HEAD = 12, REAL = 18;
constexpr Integer FAR = Integer{1} << 20, WIDE = 300000;

auto window(Body &body) -> PICTURE::Window {
  std::array<Integer, 4> sides{};
  for (Integer &one : sides) {
    one = integer(body, ::NUMBER);
    if (one < -::FAR || one > ::FAR) refuse(body);
  }
  const auto [top, west, bottom, east] = sides;
  if (
    bottom < top || east < west || bottom - top > ::WIDE ||
    east - west > ::WIDE)
    refuse(body);
  return {{west, top}, {east, bottom}};
}

void veiled(Entry &entry, Body body) {
  if (left(body) < ::REAL) return;
  entry.veil = ::window(body);
  entry.rest = whole(body, 1) > PALETTE::WHOLE / 2 ? PALETTE::WHOLE : 0;
  const Whole marks = whole(body, 1);
  if (left(body) >= ::REAL) static_cast<void>(raw(body, ::REAL));
  entry.veiled = body.good;
  entry.facts.masked = (marks & IDLE) == 0;
  entry.turned = (marks & TURNED) != 0;
  const Whole told = (marks & THINNED) != 0 ? whole(body, 1) : 0;
  if ((told & 1) != 0) entry.facts.density = PICTURE::Channel(whole(body, 1));
  if ((told & 2) != 0 && real(body) != 0) entry.lost = true;
}

void blocks(Entry &entry, Body body) {
  while (left(body) >= ::HEAD) {
    Body ahead = body;
    const String mark = text(ahead, ::NUMBER);
    if (mark != MARK && mark != "8B64") {
      static_cast<void>(raw(body, 1));
      continue;
    }
    const String key = text(ahead, ::NUMBER);
    const Body own = part(ahead, whole(ahead, ::NUMBER));
    if (own.good) blocked(entry, key, own);
    body = ahead;
  }
}

void extra(Entry &entry, Body body) {
  ::veiled(entry, part(body, whole(body, ::NUMBER)));
  static_cast<void>(part(body, whole(body, ::NUMBER)));
  const Whole count = whole(body, 1);
  for (const Byte one : text(body, count))
    entry.facts.name += UNICODE::encode(std::uint8_t(one));
  static_cast<void>(raw(body, (::NUMBER - (count + 1) % ::NUMBER) % ::NUMBER));
  ::blocks(entry, body);
}

}  // namespace

auto PHOTO::PSD::entry(Body &body) -> Entry {
  Entry entry{.room = ::window(body)};
  Whole count = whole(body, ::SHORT);
  if (count > ::LANES) refuse(body);
  for (; count > 0 && body.good; --count) {
    const Integer id = integer(body, ::SHORT);
    entry.lanes.push_back({id, whole(body, ::NUMBER), {}});
  }
  if (text(body, ::NUMBER) != MARK) refuse(body);
  const String key = text(body, ::NUMBER);
  const auto &modes = COMPOSITE::modes();
  const auto *mode = std::ranges::find(modes, key, &COMPOSITE::Mode::key);
  entry.lost = mode == modes.end();
  if (!entry.lost && mode->blend != PICTURE::PASS)
    entry.facts.blend = mode->blend;
  entry.facts.opacity = PICTURE::Channel(whole(body, 1));
  entry.facts.clipped = whole(body, 1) != 0;
  const Whole marks = whole(body, 1);
  entry.facts.clear = (marks & KEPT) != 0;
  entry.facts.shown = (marks & HIDDEN) == 0;
  static_cast<void>(raw(body, 1));
  const Body rest = part(body, whole(body, ::NUMBER));
  if (body.good) ::extra(entry, rest);
  return entry;
}
