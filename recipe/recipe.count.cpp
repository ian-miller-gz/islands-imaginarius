// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.count.hpp"

#include <algorithm>
#include <cmath>
#include <ranges>

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Whole FULL = PALETTE::WHOLE;

auto light(Colour one) -> Whole {
  return (one.red * 77 + one.green * 150 + one.blue * 29 + 128) / 256;
}

void weighed(RECIPE::Count &sum, const Pixels &pixels, const Cells &by) {
  auto &[red, green, blue, all] = sum.channels;
  for (Whole at = 0; at < pixels.size(); ++at) {
    const Colour one = pixels[at];
    const Whole weight = one.alpha == 0 ? 0 : by[at];
    red[one.red] += weight;
    green[one.green] += weight;
    blue[one.blue] += weight;
    all[::light(one)] += weight;
  }
}

auto passed(const std::array<Whole, 256> &channel, Whole part) -> Whole {
  Whole sum = 0;
  for (Whole level = 0; level < channel.size(); ++level)
    if ((sum += channel[level]) * 2 >= part && sum > 0) return level;
  return 0;
}

}  // namespace

void PHOTO::RECIPE::count(Count &sum, const Tile &tile, const Shade &by) {
  if (tile && by) ::weighed(sum, *tile, *by);
}

void PHOTO::RECIPE::add(Count &sum, const Count &part) {
  for (Whole one = 0; one < sum.channels.size(); ++one)
    for (Whole level = 0; level < sum.channels[one].size(); ++level)
      sum.channels[one][level] += part.channels[one][level];
}

auto PHOTO::RECIPE::read(const std::array<Whole, 256> &channel) -> Read {
  double all = 0, sum = 0, squares = 0;
  for (Whole level = 0; level < channel.size(); ++level) {
    all += double(channel[level]);
    sum += double(level) * double(channel[level]);
    squares += double(level * level) * double(channel[level]);
  }
  if (all == 0) return {};
  const double mean = sum / all;
  const auto stands = [](Whole one) { return one > 0; };
  const auto low = std::ranges::find_if(channel, stands);
  const auto high = std::ranges::find_if(channel | std::views::reverse, stands);
  return {
    .mean = Float(mean),
    .deviation = Float(std::sqrt(std::max(squares / all - mean * mean, 0.0))),
    .median = ::passed(channel, Whole(all)),
    .pixels = Whole(std::llround(all / double(::FULL))),
    .darkest = Whole(low - channel.begin()),
    .lightest = Whole(high.base() - channel.begin()) - 1};
}

auto PHOTO::RECIPE::heights(const std::array<Whole, 256> &channel)
  -> std::array<Float, 256> {
  std::array<Float, 256> made{};
  Whole most = 0;
  for (Whole level = 1; level + 1 < channel.size(); ++level)
    most = std::max(most, channel[level]);
  if (most == 0) most = std::max<Whole>({channel.front(), channel.back(), 1});
  for (Whole level = 0; level < channel.size(); ++level)
    made[level] = std::min(Float(channel[level]) / Float(most), 1.0f);
  return made;
}
