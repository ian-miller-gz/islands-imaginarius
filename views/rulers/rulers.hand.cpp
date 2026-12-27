// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>
#include <utility>

#include "../../session.hpp"
#include "../../text.hpp"
#include "rulers.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Guide;
using RULERS::hand;
using RULERS::Hand;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot ADDED = "act.guide", MOVED = "act.guide.move";
constexpr STRING::Hot GONE = "act.guide.gone";
constexpr STRING::Hot ACROSS = "guide.across", DOWN = "guide.down";

auto stepped(Float at, Float scale) -> Float {
  const Float by = Float(
    PHOTO::RULER::step(PHOTO::RULER::pace(scale, RULERS::apart())));
  return std::round(at / by) * by;
}

auto act(const Hand &one) -> STRING::Hot {
  if (one.place == NONE) return ::ADDED;
  return one.inside ? ::MOVED : ::GONE;
}

}  // namespace

auto PHOTO::VIEWS::RULERS::hand() -> Hand & {
  static Hand one;
  return one;
}

void PHOTO::VIEWS::RULERS::carry(
  VIEWPORT::Point at, const INPUT::Chord &held) {
  Hand &now = hand();
  now.guide.upright = now.upright != held.alt;
  const auto [from, to] = VIEWPORTS::GET::window(now.region);
  now.inside = at.x >= from.x && at.y >= from.y && at.x < to.x && at.y < to.y;
  const Float scale = VIEWPORTS::GET::standing(now.region).scale;
  const VIEWPORT::Point caught = SNAP::guided(now.region, at, now.guide.upright);
  const Float raw = now.guide.upright ? caught.x : caught.y;
  now.guide.at = held.shift ? ::stepped(raw, scale) : std::round(raw);
  hint(now.document, now.guide, now.place);
  FOOT::say(
    FOOT::PULL, PHOTO::TEXT::fill(
                  now.guide.upright ? ::ACROSS : ::DOWN,
                  {std::format("{:g}", now.guide.at)}));
}

void PHOTO::VIEWS::RULERS::drop() {
  const Hand last = std::exchange(hand(), {});
  if (!DOCUMENTS::GET::stands(last.document)) return;
  Vector<Guide> guides = DOCUMENTS::GET::picture(last.document).guides;
  const Flag stood = last.place < guides.size();
  if (!stood && !last.inside) return;
  if (stood && last.inside)
    guides[last.place] = last.guide;
  else if (stood)
    guides.erase(guides.begin() + std::ptrdiff_t(last.place));
  else
    guides.push_back(last.guide);
  guide(true);
  land(last.document, std::move(guides), ::act(last));
}
