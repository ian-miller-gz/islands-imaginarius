// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.stroke.form.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace {
using namespace PHOTO;

constexpr Float CENT = 100.0f, TURN = 180.0f;
constexpr Float LEAST = 0.5f;
constexpr Float FINE = 3.0f;
constexpr Float SHARP = 1e-6f;
constexpr Float EVEN = 0.25f;
constexpr Float DENSE = 0.05f, LOOSE = 0.10f;

}  // namespace

auto PHOTO::TOOLS::STROKE::held(const Tip &tip) -> Tip {
  Tip made = tip;
  made.size = std::clamp(tip.size, 1.0f, Float(MOST));
  made.hardness = std::clamp(tip.hardness, 0.0f, ::CENT);
  made.roundness = std::clamp(tip.roundness, 1.0f, ::CENT);
  made.spacing = std::clamp(tip.spacing, 0.0f, 10.0f * ::CENT);
  return made;
}

auto PHOTO::TOOLS::STROKE::form(const Tip &tip) -> Form {
  constexpr Float PI = std::numbers::pi_v<Float>;
  const Float radius = tip.size / 2.0f, angle = tip.angle * PI / ::TURN;
  const Float thin = std::min(1.0f, ::LEAST / radius);
  Form form;
  form.radius = radius;
  form.rim = std::max((1.0f - tip.hardness / ::CENT) * radius, ::SHARP);
  form.cosine = std::cos(angle);
  form.sine = std::sin(angle);
  form.flat = 1.0f / std::max(tip.roundness / ::CENT, thin);
  form.share = std::min(1.0f, PI * radius * radius);
  form.hard = tip.hard;
  return form;
}

auto PHOTO::TOOLS::STROKE::core(const Form &form) -> Float {
  if (form.flat > 1.0f || form.share < 1.0f) return 0.0f;
  if (form.hard) return form.radius;
  return form.radius - std::max(form.rim, (1.0f + form.rim) / 2.0f);
}

auto PHOTO::TOOLS::STROKE::pace(const Trail &trail) -> Pace {
  const Tip &tip = trail.tip;
  if (tip.spacing > 0.0f)
    return {
      std::max(::LEAST, tip.size * tip.spacing / ::CENT), trail.flow, false};
  if (tip.hard) return {0, trail.flow, true};
  if (tip.hardness >= ::CENT && trail.flow >= 1.0f) return {0, 1, true};
  const Float soft = 1.0f - tip.hardness / ::CENT;
  const Float thin = std::max(tip.size * tip.roundness / ::CENT, 1.0f);
  const Float step = std::max(::LEAST, thin * (::DENSE + ::LOOSE * soft));
  const Float dabs = step / thin / ::EVEN;
  return {step, 1.0f - std::pow(1.0f - trail.flow, dabs), false};
}

auto PHOTO::TOOLS::STROKE::fine(const Tip &tip) -> Flag {
  return tip.hard && tip.size < ::FINE;
}
