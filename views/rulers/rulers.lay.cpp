// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <island/graphics/text/text.hpp>

#include "rulers.lay.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RULERS::Ruler;
using PHOTO::RULER::Tick;
using WIRE::Piece;

constexpr Whole OVER = 900;
constexpr Float SIZE = 10.0f, AIR = 2.0f;

void numbered(const Ruler &ruler, const Tick &tick, GFX::Pass &pass) {
  const String said = std::to_string(tick.number);
  const Float scale = ::SIZE / GFX::TEXT::EM;
  const Float wide = GFX::TEXT::GET::advance(scale) * ruler.unit;
  const Float line = (::SIZE - 1.0f) * ruler.unit;
  const Float air = ::AIR * ruler.unit;
  const Float each = ruler.upright ? line : wide;
  if (tick.at + air + each * Float(said.size()) > ruler.length) return;
  const GFX::Color ink = RULERS::inks()[WIRE::DARK];
  Float at = tick.at + air;
  if (at < 0.0f && !ruler.upright) return;
  for (const Char sign : said) {
    const VIEWPORT::Point where = RULERS::placed(ruler, at, air / 2);
    if (at >= 0.0f) GFX::TEXT::draw(pass, {sign}, where.x, where.y, scale, ink);
    at += each;
  }
}

void ruled(const Ruler &ruler, Whole region, GFX::Pass &pass) {
  const Vector<Tick> ticks = PHOTO::RULER::ticks(
    ruler.from, ruler.length, ruler.scale, RULERS::apart());
  Vector<Piece> made = RULERS::pieces(ruler, ticks);
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  const Float at = ruler.upright ? hover.at.y : hover.at.x;
  if (hover.region == region && hover.document != 0)
    made.push_back(RULERS::mark(
      ruler, (at - ruler.from) * ruler.scale, ruler.deep, WIRE::ACCENT));
  const VIEWPORT::Point from = RULERS::placed(ruler, ruler.upright ? 0.0f : -ruler.deep, 0.0f);
  const VIEWPORT::Point to = RULERS::placed(ruler, ruler.length, ruler.deep);
  WIRE::lay(made, {0.0f, 0.0f, 1.0f, {from, to}}, RULERS::inks(), pass);
  for (const Tick &tick : ticks)
    if (tick.deep == 2) ::numbered(ruler, tick, pass);
}

void laid(Whole region, const SURFACE::Look &look, GFX::Pass &pass) {
  if (!RULERS::GET::shown()) return;
  const auto &[x, y, w, h] = look.crop;
  const auto [from, to] = VIEWPORTS::GET::window(region);
  const Float unit = GFX::TEXT::GET::scale();
  const Float deep = std::round(PHOTO::RULER::DEEP * unit);
  ::ruled({false, x, y - deep, w, deep, from.x, look.scale, unit}, region, pass);
  ::ruled({true, y, x - deep, h, deep, from.y, look.scale, unit}, region, pass);
}

const Flag filed =
  SURFACE::offer({.name = "rulers", .rank = ::OVER, .lay = ::laid});

}  // namespace

auto PHOTO::VIEWS::RULERS::apart() -> Float {
  return PHOTO::RULER::APART * GFX::TEXT::GET::scale();
}
