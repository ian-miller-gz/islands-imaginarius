// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.liquify.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::LIQUIFY;

const Nodes REST;

auto held(const Mesh &mesh, Whole knot) -> const Nodes & {
  const Knot &one = mesh.knots[knot];
  return one ? *one : ::REST;
}

struct Seat {
  Whole knot = 0, at = 0;
};
auto seat(Integer node, Whole knots) -> Seat {
  const Whole last = knots * KNOTS - 1;
  const Whole inside = Whole(std::clamp<Integer>(node, 0, Integer(last)));
  return {inside / KNOTS, inside % KNOTS};
}

auto down(const Mesh &mesh) -> Whole {
  return mesh.size.h / PICTURE::SIDE + 1;
}

}  // namespace

static_assert(PITCH * KNOTS == PHOTO::PICTURE::SIDE);

auto PHOTO::TOOLS::LIQUIFY::across(const Mesh &mesh) -> Whole {
  return mesh.size.w / PICTURE::SIDE + 1;
}

auto PHOTO::TOOLS::LIQUIFY::mesh(PICTURE::Size size) -> Mesh {
  Mesh made{size, {}};
  made.knots.resize(across(made) * ::down(made));
  return made;
}

auto PHOTO::TOOLS::LIQUIFY::shift(const Mesh &mesh, Float x, Float y) -> Shift {
  const Float wide = x / Float(PITCH), deep = y / Float(PITCH);
  const Float left = std::floor(wide), top = std::floor(deep);
  const Float east = wide - left, south = deep - top;
  const Whole row = across(mesh);
  Shift sum;
  for (Integer at = 0; at < 4; ++at) {
    const ::Seat i = ::seat(Integer(left) + at % 2, row);
    const ::Seat j = ::seat(Integer(top) + at / 2, ::down(mesh));
    const Float part = (at % 2 == 0 ? 1.0f - east : east) *
                       (at / 2 == 0 ? 1.0f - south : south);
    const Nodes &nodes = ::held(mesh, j.knot * row + i.knot);
    const Whole node = j.at * KNOTS + i.at;
    sum.x += nodes.x[node] * part;
    sum.y += nodes.y[node] * part;
    sum.frozen += nodes.frozen[node] * part;
  }
  return sum;
}

void PHOTO::TOOLS::LIQUIFY::read(const Mesh &mesh, Plane &plane) {
  const Whole count = plane.w * plane.h, row = across(mesh);
  for (Vector<Float> *one : {&plane.x, &plane.y, &plane.frozen})
    one->resize(count);
  Vector<::Seat> seats(plane.w);
  for (Whole x = 0; x < plane.w; ++x)
    seats[x] = ::seat(plane.from.x + Integer(x * plane.step), row);
  Whole to = 0;
  for (Whole y = 0; y < plane.h; ++y) {
    const auto [knot, line] =
      ::seat(plane.from.y + Integer(y * plane.step), ::down(mesh));
    for (const auto &[beside, node] : seats) {
      const Nodes &nodes = ::held(mesh, knot * row + beside);
      const Whole from = line * KNOTS + node;
      plane.x[to] = nodes.x[from];
      plane.y[to] = nodes.y[from];
      plane.frozen[to++] = nodes.frozen[from];
    }
  }
}
