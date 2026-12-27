// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2", "no-trapping-math")
#include "tools.stroke.form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::STROKE;

constexpr Whole SIDE = PICTURE::SIDE;

struct Way {
  Float u = 0, w = 0;
  Float by = 0;
};

auto way(const Form &form, const Leg &leg) -> Way {
  const Float x = leg.bx - leg.ax, y = leg.by - leg.ay;
  const Float u = x * form.cosine - y * form.sine;
  const Float w = (x * form.sine + y * form.cosine) * form.flat;
  const Float square = u * u + w * w;
  return {u, w, square > 0.0f ? 1.0f / square : 0.0f};
}

void seat(Line &line, const Form &form, const Way &way, Float x, Float y) {
  const Float cosine = form.cosine, sine = form.sine * form.flat;
  const Float u = -y * form.sine, w = y * form.cosine * form.flat;
  for (Whole each = 0; each < ::SIDE; ++each) {
    const Float at = x + Float(std::int32_t(each));
    const Float one = u + at * cosine, two = w + at * sine;
    Float along = (one * way.u + two * way.w) * way.by;
    along = along < 0.0f ? 0.0f : along;
    along = along > 1.0f ? 1.0f : along;
    line.u[each] = one - along * way.u;
    line.w[each] = two - along * way.w;
  }
}

}  // namespace

void PHOTO::TOOLS::STROKE::press(
  Plane &plane, const Form &form, const Leg &leg, PICTURE::Cell corner) {
  const Way way = ::way(form, leg);
  const Float x = Float(corner.x) - leg.ax + 0.5f;
  const Float y = Float(corner.y) - leg.ay + 0.5f;
  const Float reach = form.radius + 1.0f, deep = leg.by - leg.ay;
  const Float north = (deep < 0.0f ? deep : 0.0f) - reach;
  const Float south = (deep > 0.0f ? deep : 0.0f) + reach;
  Line line;
  for (Whole row = 0; row < ::SIDE; ++row) {
    const Float at = y + Float(row);
    if (at < north || at > south) continue;
    ::seat(line, form, way, x, at);
    weigh(line, form);
    blend(plane.data() + row * ::SIDE, line.part, leg);
  }
}
