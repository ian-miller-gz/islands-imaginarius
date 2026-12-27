// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "tools.dodge.hpp"

#include <cmath>

#include "../recipe.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using PHOTO::RECIPE::TONE::Three;
using TOOLS::DODGE::Curve;
namespace DODGE = TOOLS::DODGE;
namespace PIXEL = RECIPE::PIXEL;

constexpr Float FULL = PALETTE::WHOLE;

template <typename Act>
auto each(const Tile &tile, const Act &act) -> Tile {
  if (!tile) return tile;
  auto made = std::make_shared<Pixels>();
  Colour *to = made->data();
  const auto byte = [](Float value) { return Channel(value * ::FULL + 0.5f); };
  for (const auto &[red, green, blue, alpha] : *tile) {
    const Three from{
      Float(red) / ::FULL, Float(green) / ::FULL, Float(blue) / ::FULL};
    const Three one = PIXEL::held(act(from));
    if (alpha > 0)
      *to = {byte(one.red), byte(one.green), byte(one.blue), alpha};
    ++to;
  }
  return made;
}

auto through(const Curve &curve, Float tone) -> Float {
  const Float at = tone * Float(curve.size() - 1);
  const Whole low = Whole(at) < curve.size() - 2 ? Whole(at) : curve.size() - 2;
  return curve[low] + (curve[low + 1] - curve[low]) * (at - Float(low));
}

auto relit(const Three &one, Float from, Float to) -> Three {
  const Float part = from > 0.0f ? sqrtf(to / from) : 1.0f;
  return PIXEL::clipped(PIXEL::scaled(one, part, to - from * part), to);
}

auto weight(DODGE::Range range, Float tone) -> Float {
  if (range == DODGE::SHADOWS) return (1.0f - tone) * (1.0f - tone);
  return range == DODGE::HIGHLIGHTS ? tone * tone : 1.0f;
}

}  // namespace

auto PHOTO::TOOLS::DODGE::curve(Range range, Float exposure, Flag burns)
  -> Curve {
  const Float power = std::exp2(burns ? exposure : -exposure);
  Curve made;
  for (Whole at = 0; at < made.size(); ++at) {
    const Float tone = Float(at) / Float(made.size() - 1);
    made[at] = tone + ::weight(range, tone) * (std::pow(tone, power) - tone);
  }
  return made;
}

auto PHOTO::TOOLS::DODGE::source(const Curve &curve, Flag keeps) -> Source {
  if (keeps)
    return [curve](Whole, const Tile &before) {
      return ::each(before, [&](const Three &one) {
        const Float light = PIXEL::light(one);
        return ::relit(one, light, ::through(curve, light));
      });
    };
  return [curve](Whole, const Tile &before) {
    return ::each(before, [&](const Three &one) {
      return Three{
        ::through(curve, one.red), ::through(curve, one.green),
        ::through(curve, one.blue)};
    });
  };
}

auto PHOTO::TOOLS::DODGE::sponge(Float flow, Flag saturates) -> Source {
  return [flow, saturates](Whole, const Tile &before) {
    return ::each(before, [&](const Three &one) {
      const Float light = PIXEL::light(one);
      const Float dull = 1.0f - PIXEL::most(one) + PIXEL::least(one);
      const Float part = saturates ? 1.0f + flow * dull : 1.0f - flow;
      const Three far = PIXEL::scaled(one, part, light - light * part);
      return PIXEL::clipped(far, light);
    });
  };
}
