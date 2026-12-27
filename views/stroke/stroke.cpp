// SPDX-License-Identifier: AGPL-3.0-or-later
#include "stroke.hpp"

#include <algorithm>
#include <string_view>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using STROKE::Way;
namespace PAINTED = TOOLS::STROKE;

constexpr Float CENT = 100.0f;

auto filed() -> Vector<Way> & {
  static Vector<Way> rows;
  return rows;
}

auto tipped(const Way &way) -> PAINTED::Tip {
  return way.tip == nullptr ? STROKE::tip(way.tool) : way.tip();
}

}  // namespace

auto PHOTO::VIEWS::STROKE::offer(const Way &way) -> Flag {
  ::filed().push_back(way);
  return true;
}

auto PHOTO::VIEWS::STROKE::way(STRING::Hot tool) -> const Way * {
  const auto at = std::ranges::find(
    ::filed(), std::string_view(tool),
    [](const Way &one) { return std::string_view(one.tool); });
  return at == ::filed().end() ? nullptr : &*at;
}

auto PHOTO::VIEWS::STROKE::part(Float cent) -> PICTURE::Channel {
  const Float share = std::clamp(cent / ::CENT, 0.0f, 1.0f);
  return PICTURE::Channel(share * Float(PHOTO::PALETTE::WHOLE) + 0.5f);
}

auto PHOTO::VIEWS::STROKE::tip(STRING::Hot tool, Flag hard) -> PAINTED::Tip {
  const auto &[spacing, angle, roundness] = OWN::shape(tool);
  return {
    .size = OWN::value(tool, "size"),
    .hardness = OWN::value(tool, "hardness"),
    .spacing = spacing,
    .angle = angle,
    .roundness = roundness,
    .hard = hard};
}

auto PHOTO::VIEWS::STROKE::engine(
  const Press &press, const TOOLS::Paint &paint, Float flow) -> Engine {
  return engine(
    PAINTED::begin(press.picture, ::tipped(act().way), paint, part(flow)));
}

auto PHOTO::VIEWS::STROKE::engine(std::shared_ptr<PAINTED::Stroke> stroke)
  -> Engine {
  return {
    .reach = [stroke](const PAINTED::Place &at) { reach(*stroke, at); },
    .turn = [stroke](const WORK::Share &share) -> const PICTURE::Picture & {
      return PAINTED::turn(*stroke, share);
    },
    .owed = [stroke] { return PAINTED::owed(*stroke); },
    .look = [stroke](const PICTURE::Window &seen) { look(*stroke, seen); }};
}

auto PHOTO::VIEWS::STROKE::GET::tip() -> PAINTED::Tip {
  const Way *way = STROKE::way(ROSTER::GET::options().name);
  return way == nullptr ? PAINTED::Tip{.size = 0} : ::tipped(*way);
}
