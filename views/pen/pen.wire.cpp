// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PATH::Knot;
using PATH::Point;
using PEN::act;
namespace POINTS = TOOLS::PEN;

constexpr Whole SHOWN = 966;
constexpr Whole MANY = 60;
constexpr Float ARM = 1.0f, END = 5.0f;

auto point(Point at) -> VIEWPORT::Point { return {Float(at.x), Float(at.y)}; }

auto drawn() -> PATH::Path {
  const PEN::Hand &hand = act().hand;
  PATH::Path path = hand.path;
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  const Flag follows = PEN::grows() && !act().pulls && hover.over &&
                       hover.document == act().document;
  if (!follows) return path;
  const Point at = PEN::placed(hover.at);
  const POINTS::Deed deed =
    POINTS::deed(hand, at, PEN::within(hover.region), {});
  Vector<Knot> &knots = path.lines[hand.line].knots;
  if (deed == POINTS::CLOSED)
    path.lines[hand.line].closed = true;
  else if (deed == POINTS::ADDED)
    knots.push_back(PATH::corner(POINTS::placed(hand, at, {})));
  return path;
}

void armed(Vector<WIRE::Piece> &pieces, const Knot &knot) {
  for (const Point &end : {knot.in, knot.out}) {
    if (end == knot.at) continue;
    const VIEWPORT::Point from = ::point(knot.at), to = ::point(end);
    pieces.push_back({from, to, 3 * ::ARM, WIRE::DARK});
    pieces.push_back({from, to, ::ARM, WIRE::ACCENT});
    pieces.push_back({to, to, ::END + 2, WIRE::DARK});
    pieces.push_back({to, to, ::END, WIRE::ACCENT});
  }
}

void dotted(Vector<WIRE::Piece> &pieces, Point at, Flag chosen, Flag crowded) {
  const VIEWPORT::Point one = ::point(at);
  if (chosen || !crowded) return WIRE::handle(pieces, one, chosen);
  pieces.push_back({one, one, ::END, WIRE::DARK});
  pieces.push_back({one, one, ::END - 2, WIRE::LIGHT});
}

void knotted(Vector<WIRE::Piece> &pieces) {
  const PEN::Hand &hand = act().hand;
  for (const auto &[line, knot] : hand.chosen)
    ::armed(pieces, hand.path.lines[line].knots[knot]);
  Whole count = 0;
  for (const PATH::Line &line : hand.path.lines) count += line.knots.size();
  for (Whole line = 0; line < hand.path.lines.size(); ++line)
    for (Whole knot = 0; knot < hand.path.lines[line].knots.size(); ++knot)
      ::dotted(
        pieces, hand.path.lines[line].knots[knot].at,
        std::ranges::contains(hand.chosen, PATH::Seat{line, knot}),
        count > ::MANY);
}

void framed(Vector<WIRE::Piece> &pieces) {
  const auto &[x, y] = act().from;
  const auto &[east, south] = act().to;
  WIRE::line(
    pieces, {{{{x, y}, {east, y}, {east, south}, {x, south}}, true}},
    VIEWPORTS::GET::standing(SPLIT::GET::focus()).scale);
}

void shown() {
  if (*PEN::hand() == '\0' || act().document == 0 || ROSTER::GET::lent())
    return WIRE::hide(PEN::NAME);
  Vector<WIRE::Piece> pieces;
  WIRE::line(
    pieces, PATH::flat(::drawn()),
    VIEWPORTS::GET::standing(SPLIT::GET::focus()).scale);
  ::knotted(pieces);
  if (act().framing) ::framed(pieces);
  WIRE::show(act().document, PEN::NAME, std::move(pieces));
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = "points.wire", .stage = TURN, .rank = ::SHOWN, .turn = ::shown});

}  // namespace
