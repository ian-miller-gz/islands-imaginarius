// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>
#include <memory>

#include "recipe.vector.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;

struct Paint {
  Float red = 0, green = 0, blue = 0, alpha = 0;
};

struct Drawing {
  PATH::Edges fill, edge;
  PICTURE::Window box, border;
  Paint body, ink;
  PATH::Side side = PATH::INSIDE;
  Flag smooth = true;
};

auto paint(PICTURE::Colour colour) -> Paint {
  return {
    Float(colour.red) / 255, Float(colour.green) / 255,
    Float(colour.blue) / 255, Float(colour.alpha) / 255};
}

auto ended(const PATH::Path &path) -> Flag {
  return std::ranges::any_of(
    path.lines, [](const PATH::Line &line) { return !line.closed; });
}

auto drawn(const PICTURE::Recipe &recipe, Whole level) -> Drawing {
  const VECTOR::Look look = VECTOR::look(recipe);
  const double scale = std::ldexp(1.0, -int(level));
  const PATH::Path path =
    PATH::turned(VECTOR::path(recipe), PATH::Turn{.a = scale, .d = scale});
  Drawing drawing{.body = ::paint(look.fill), .ink = ::paint(look.ink)};
  drawing.smooth = look.smooth;
  drawing.side = ::ended(path) ? PATH::MIDDLE : look.side;
  const PATH::Flat flat = PATH::flat(path);
  drawing.fill = PATH::edges(flat);
  drawing.box = PATH::box(flat);
  if (look.ink.alpha == 0 || look.wide <= 0) return drawing;
  const double sides = drawing.side == PATH::MIDDLE ? 1 : 2;
  const PATH::Flat edge =
    PATH::stroked(path, PATH::Pen{look.wide * scale * sides});
  drawing.edge = PATH::edges(edge);
  drawing.border = PATH::box(edge);
  return drawing;
}

auto meet(const PICTURE::Window &one, const PICTURE::Window &other) -> Flag {
  return one.from.x < other.to.x && other.from.x < one.to.x &&
         one.from.y < other.to.y && other.from.y < one.to.y;
}

auto kept(PATH::Side side, Float edge, Float fill) -> Float {
  if (side == PATH::MIDDLE) return edge;
  return side == PATH::INSIDE ? std::min(edge, fill) : edge * (1 - fill);
}

void lay(const Drawing &drawing, Field &to) {
  Vector<Float> fill(to.alpha.size(), 0.0f), edge = fill;
  if (::meet(drawing.box, to.window))
    PATH::cover(drawing.fill, PATH::NONZERO, to.window, drawing.smooth, fill);
  if (::meet(drawing.border, to.window))
    PATH::cover(drawing.edge, PATH::NONZERO, to.window, drawing.smooth, edge);
  const Paint &body = drawing.body, &ink = drawing.ink;
  for (Whole at = 0; at < fill.size(); ++at) {
    const Float top = ink.alpha * ::kept(drawing.side, edge[at], fill[at]);
    const Float under = body.alpha * fill[at] * (1 - top);
    to.red[at] = ink.red * top + body.red * under;
    to.green[at] = ink.green * top + body.green * under;
    to.blue[at] = ink.blue * top + body.blue * under;
    to.alpha[at] = top + under;
  }
}

}  // namespace

auto PHOTO::RECIPE::VECTOR::kernel(
  const PICTURE::Recipe &recipe, const Place &place) -> Kernel {
  const auto drawing =
    std::make_shared<const ::Drawing>(::drawn(recipe, place.level));
  return [drawing](const Field &, Field &to) { ::lay(*drawing, to); };
}
