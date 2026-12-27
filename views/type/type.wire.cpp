// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../../disk.hpp"
#include "type.box.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TYPING::act;
namespace LETTERS = RECIPE::LETTERS;

constexpr Whole AFTER = 950;
constexpr Float BEAT = 0.53f;
constexpr Float STEADY = 1.0f;
constexpr Float RIM = 3.0f, CORE = 1.0f, UNDER = 1.0f;

auto placed(PATH::Point at) -> VIEWPORT::Point {
  const PATH::Point to = TYPING::turned(LETTERS::turn(*act().rule), at);
  return {Float(to.x), Float(to.y)};
}

auto crisp(PATH::Point at) -> VIEWPORT::Point {
  const auto [x, y] = ::placed(at);
  const Float scale = VIEWPORTS::GET::standing(SPLIT::GET::focus()).scale;
  if (scale <= 0.0f) return {x, y};
  return {
    (std::floor(x * scale) + 0.5f) / scale,
    (std::floor(y * scale) + 0.5f) / scale};
}

void washed(Vector<WIRE::Piece> &pieces, const FONTS::Row &row) {
  const TYPING::Line &now = act().edit.now;
  const FONTS::Laid &laid = act().laid;
  const auto [first, last] = TYPING::chosen(now);
  if (first >= last || first > row.to || last <= row.from) return;
  const Flag on = last > row.to;
  const double from =
    first <= row.from ? row.x : FONTS::stop(laid, now.words, first).x;
  const double to = on ? row.x + row.w + (laid.rise + laid.fall) / 5
                       : FONTS::stop(laid, now.words, last).x;
  const double y = row.y + (laid.fall - laid.rise) / 2;
  pieces.push_back(
    {::placed({from, y}), ::placed({std::max(from, to), y}),
     Float(laid.rise + laid.fall), WIRE::WASH, true});
}

void barred(Vector<WIRE::Piece> &pieces) {
  const FONTS::Laid &laid = act().laid;
  const Float since = DISK::GET::clock() - act().struck - ::STEADY;
  if (since > 0 && Whole(since / ::BEAT) % 2 == 0) return;
  const PATH::Point at =
    FONTS::stop(laid, act().edit.now.words, act().edit.now.at);
  const VIEWPORT::Point from = ::crisp({at.x, at.y - laid.rise});
  const VIEWPORT::Point to = ::crisp({at.x, at.y + laid.fall});
  pieces.push_back({from, to, ::RIM, WIRE::DARK});
  pieces.push_back({from, to, ::CORE, WIRE::LIGHT});
}

void framed(Vector<WIRE::Piece> &pieces) {
  const Vector<PATH::Point> box = TYPING::corners();
  if (box.empty()) return;
  WIRE::line(
    pieces, {{box, true}},
    VIEWPORTS::GET::standing(SPLIT::GET::focus()).scale);
  for (const Whole one : {Whole{0}, Whole{1}}) {
    const PATH::Point &from = box[one], &to = box[3 - one];
    WIRE::handle(
      pieces, {Float((from.x + to.x) / 2), Float((from.y + to.y) / 2)}, false);
  }
}

void turned() {
  if (!TYPING::stands()) return;
  Vector<WIRE::Piece> pieces;
  ::framed(pieces);
  for (const FONTS::Row &row : act().laid.rows) {
    ::washed(pieces, row);
    if (row.w > 0)
      pieces.push_back(
        {::crisp({row.x, row.y}), ::crisp({row.x + row.w, row.y}), ::UNDER,
         WIRE::ACCENT});
  }
  ::barred(pieces);
  WIRE::show(act().document, TYPING::NAME, std::move(pieces));
}

const Flag filed = VIEWS::offer(
  Turn{.name = "type.wire", .stage = TURN, .rank = ::AFTER, .turn = ::turned});

}  // namespace
