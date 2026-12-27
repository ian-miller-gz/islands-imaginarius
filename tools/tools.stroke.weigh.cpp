// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2", "no-trapping-math")
#include <cmath>

#include "tools.stroke.form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::STROKE;

constexpr Whole SIDE = PICTURE::SIDE;
constexpr Float NOUGHT = 1e-12f;

void measure(Line &line, const Form &form) {
  const Float steep = form.flat * form.flat;
  for (Whole each = 0; each < ::SIDE; ++each) {
    const Float u = line.u[each], w = line.w[each];
    line.u[each] = u * u + w * w + ::NOUGHT;
    line.w[each] = u * u + w * w * steep + ::NOUGHT;
  }
  for (Float &square : line.u) square = sqrtf(square);
  if (form.flat > 1.0f)
    for (Whole each = 0; each < ::SIDE; ++each)
      line.w[each] = sqrtf(line.w[each]) / line.u[each];
  else
    for (Float &slope : line.w) slope = 1.0f;
}

void rim(Line &line, const Form &form) {
  ::measure(line, form);
  for (Whole each = 0; each < ::SIDE; ++each) {
    const Float past = line.u[each] - form.radius, slope = line.w[each];
    const Float thin = form.rim / slope;
    const Float bent = thin > 1.0f ? 1.0f : thin;
    const Float wide = thin > 1.0f ? thin : 1.0f;
    Float t = (1.0f + bent) * 0.5f + past / (slope * wide);
    t = t < 0.0f ? 0.0f : t;
    t = t > 1.0f ? 1.0f : t;
    const Float curve = t * t * (3.0f - 2.0f * t);
    line.part[each] = form.share * (1.0f - t - (curve - t) * bent);
  }
}

void disc(Line &line, const Form &form) {
  const Float most = form.radius * form.radius;
  for (Whole each = 0; each < ::SIDE; ++each) {
    const Float u = line.u[each], w = line.w[each];
    line.part[each] = u * u + w * w <= most ? 1.0f : 0.0f;
  }
}

}  // namespace

void PHOTO::TOOLS::STROKE::weigh(Line &line, const Form &form) {
  form.hard ? ::disc(line, form) : ::rim(line, form);
}
