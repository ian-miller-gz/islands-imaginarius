// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>
#include <cmath>
#include <utility>

#include "tools.clone.hpp"
#include "tools.smudge.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS;
using STROKE::Place;
using Clock = std::chrono::steady_clock;

constexpr Float CENT = 100.0f;
constexpr Float NEAR = 0.03f;
constexpr Whole ROOM = 3;

void went(SMUDGE::Smudge &smudge, const Place &from, const Place &to) {
  const Place way = sum(to, from, -1.0f);
  const Float whole = length(way);
  Float done = smudge.step - smudge.gone;
  for (; done <= whole; done += smudge.step)
    smudge.dabs.push_back(sum(from, way, whole > 0.0f ? done / whole : 0.0f));
  smudge.gone = whole - (done - smudge.step);
}

void dried(SMUDGE::Smudge &smudge, const WORK::Share &share) {
  Vector<PICTURE::Patch> patches;
  for (const auto &[tile, wet] : smudge.wets)
    if (std::exchange(wet->stale, false)) patches.push_back({tile, nullptr});
  static_cast<void>(share(patches.size(), [&](Whole part) {
    patches[part].laid = SMUDGE::dried(smudge, patches[part].tile);
    return true;
  }));
  smudge.drawn = put(smudge.drawn, patches);
}

}  // namespace

auto PHOTO::TOOLS::SMUDGE::begin(
  const PICTURE::Picture &picture, const STROKE::Tip &tip, Float strength,
  Flag all) -> std::shared_ptr<Smudge> {
  auto made = std::make_shared<Smudge>();
  STROKE::Tip held = STROKE::held(tip);
  held.size = std::min(held.size, Float(MOST));
  const Float near = held.spacing > 0 ? held.spacing / ::CENT : ::NEAR;
  made->before = made->drawn = picture;
  made->all = all;
  made->reader = CLONE::reader(picture, all ? CLONE::ALL : CLONE::CURRENT);
  made->form = STROKE::form(held);
  made->step = std::max(1.0f, near * held.size);
  made->kept = std::clamp(strength, 0.0f, 1.0f);
  made->side = Whole(std::ceil(held.size)) + ::ROOM;
  made->carried.resize(made->side * made->side);
  return made;
}

void PHOTO::TOOLS::SMUDGE::reach(Smudge &smudge, const STROKE::Place &place) {
  if (smudge.last.empty()) {
    smudge.last = {place};
    return smudge.dabs.push_back(place);
  }
  const Place from = smudge.last.back();
  if (place == from) return;
  Place last = from;
  for (const Place &next : STROKE::bent(smudge.last.front(), from, place)) {
    ::went(smudge, last, next);
    last = next;
  }
  smudge.last = {from, place};
}

auto PHOTO::TOOLS::SMUDGE::owed(const Smudge &smudge) -> Whole {
  return smudge.dabs.size();
}

auto PHOTO::TOOLS::SMUDGE::turn(
  Smudge &smudge, const WORK::Share &share, Float seconds)
  -> const PICTURE::Picture & {
  const Clock::time_point since = Clock::now();
  const std::chrono::duration<Float> most(seconds);
  Whole laid = 0;
  while (laid < smudge.dabs.size()) {
    if (seconds > 0 && laid > 0 && Clock::now() - since > most) break;
    dab(smudge, smudge.dabs[laid++], share);
  }
  smudge.dabs.erase(smudge.dabs.begin(), smudge.dabs.begin() + Integer(laid));
  ::dried(smudge, share);
  return smudge.drawn;
}
