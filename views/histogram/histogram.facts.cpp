// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <cmath>
#include <format>
#include <numeric>

#include "../../text.hpp"
#include "histogram.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

struct Fact {
  STRING::Hot name = "";
  String number;
};
using Facts = std::array<Fact, 4>;
constexpr double FULL = 255.0;
constexpr STRING::Hot INK = "ink", MUTED = "muted";

auto parts(HISTOGRAM::View view) -> double {
  return view < HISTOGRAM::RED ? 3.0 : 1.0;
}

auto counted(double pixels) -> String {
  String made = std::format("{:.0f}", pixels);
  for (Integer at = Integer(made.size()) - 3; at > 0; at -= 3)
    made.insert(Whole(at), ",");
  return made;
}

auto whole(const std::array<Whole, 256> &channel, double parts) -> Facts {
  const RECIPE::Read read = RECIPE::read(channel);
  return {
    {{"histogram.mean", std::format("{:.1f}", read.mean)},
     {"histogram.median", std::to_string(read.median)},
     {"histogram.deviation", std::format("{:.1f}", read.deviation)},
     {"histogram.pixels", ::counted(double(read.pixels) / parts)}}};
}

auto pointed(const std::array<Whole, 256> &channel, double parts, Whole level)
  -> Facts {
  const auto end = channel.begin() + Integer(level) + 1;
  const double below = double(std::accumulate(channel.begin(), end, Whole{0}));
  const double all =
    double(std::accumulate(channel.begin(), channel.end(), Whole{0}));
  const double part = all > 0.0 ? below / all * 100.0 : 0.0;
  return {
    {{"histogram.level", std::to_string(level)},
     {"histogram.count", ::counted(double(channel[level]) / ::FULL / parts)},
     {"histogram.percentile", std::format("{:.1f} %", part)},
     {}}};
}

}  // namespace

void PHOTO::VIEWS::HISTOGRAM::facts(GUI::Handle page, View view) {
  const COUNTED::Answer now =
    COUNTED::count(SESSION::DOCUMENTS::GET::front(), COUNTED::SHOWN);
  Facts facts;
  if (now.count) {
    const auto channel = HISTOGRAM::channel(*now.count, view);
    const Whole level = HISTOGRAM::level();
    facts = level == NONE ? ::whole(channel, ::parts(view))
                          : ::pointed(channel, ::parts(view), level);
  }
  for (Whole one = 0; one < facts.size(); ++one) {
    const auto &[name, number] = facts[one];
    const String said = std::format("histogram.fact.{}", one);
    const String told = std::format("histogram.number.{}", one);
    GUI::set(
      page, said.c_str(),
      GUI::Text{*name == '\0' ? String() : PHOTO::TEXT::get(name)});
    GUI::set(page, told.c_str(), GUI::Text{number});
    GUI::set(page, told.c_str(), GUI::Style{now.exact ? ::INK : ::MUTED});
  }
}
