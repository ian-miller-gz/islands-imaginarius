// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "growing.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using GROWING::act;
using GROWING::Act;
using GROWING::Made;
using PICTURE::Cover;
using PICTURE::Selection;
namespace SELECT = TOOLS::SELECT;

constexpr STRING::Hot SELECTING = "note.selecting";

auto held(Cover cover) -> Selection {
  return std::make_shared<const Cover>(std::move(cover));
}

void turned(Made &made, const Act &now, const Selection &before) {
  const Cover grown = TOOLS::QUICK::grown(
    *now.levels, made.all, now.stroke, now.shown, WORK::ACTS::share);
  made.own = ::held(PICTURE::added(*made.own, grown));
  made.all = ::held(
    SELECT::joined(before ? *before : Cover{grown.size}, *made.own, now.join));
}

auto job(const Act &now) -> WORK::Job {
  const auto made = std::make_shared<Made>(now.made);
  const auto ours = [number = now.number] { return act().number == number; };
  const Selection before = now.levels->pictures.front().selection;
  return {
    .turn =
      [made, now, before] {
        ::turned(*made, now, before);
        return true;
      },
    .land =
      [made, ours] {
        if (!ours()) return;
        act().works = false;
        act().made = *made;
      },
    .drop =
      [ours] {
        if (ours()) static_cast<void>(GROWING::drop());
      }};
}

}  // namespace

auto PHOTO::VIEWS::GROWING::ask() -> Flag {
  Act &now = act();
  const PICTURE::Size size =
    SESSION::DOCUMENTS::GET::picture(now.document).size;
  const auto *levels =
    SURFACE::followed(now.document, GROWN::level(now.stroke, size));
  if (levels == nullptr) return false;
  now.levels = std::make_shared<const COMPOSITE::Levels>(*levels);
  if (!WORK::ACTS::ask({now.document, ::SELECTING, ::job(now)})) return false;
  now.works = true;
  now.stroke.spots.clear();
  return true;
}
