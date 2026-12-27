// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "recipe.auto.hpp"

namespace {
using namespace PHOTO;
using RECIPE::AUTO::Ends;
using Line = std::array<Whole, 256>;

auto passed(const Line &line) -> Ends {
  double all = 0;
  for (const Whole one : line) all += double(one);
  const double least = all * double(RECIPE::AUTO::CLIP);
  Whole low = 0, high = 255;
  for (double sum = double(line[0]); sum <= least && low < 255;)
    sum += double(line[++low]);
  for (double sum = double(line[255]); sum <= least && high > 0;)
    sum += double(line[--high]);
  return {low, high};
}

}  // namespace

auto PHOTO::RECIPE::AUTO::ends(const std::array<Whole, 256> &channel) -> Ends {
  return flat(channel) ? Ends{} : ::passed(channel);
}

auto PHOTO::RECIPE::AUTO::flat(const std::array<Whole, 256> &channel) -> Flag {
  const auto [low, high] = ::passed(channel);
  return low + 2 > high;
}

auto PHOTO::RECIPE::AUTO::stretched(
  const std::array<Whole, 256> &channel, const Ends &ends) -> Float {
  double all = 0, sum = 0;
  for (Whole level = 0; level < channel.size(); ++level) {
    const Float part = std::clamp(
      (Float(level) - Float(ends.low)) / Float(ends.high - ends.low), 0.0f,
      1.0f);
    all += double(channel[level]);
    sum += double(channel[level]) * double(part);
  }
  return all == 0 ? 0.0f : Float(sum / all);
}

auto PHOTO::RECIPE::AUTO::middle(Float mean, Float wanted) -> Float {
  const auto inside = [](Float one) { return one > 0.0f && one < 1.0f; };
  if (!inside(mean) || !inside(wanted)) return 1.0f;
  return std::log(mean) / std::log(wanted);
}
