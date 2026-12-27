// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <string_view>
#include <utility>

#include "../../session.hpp"
#include "../../work.hpp"
#include "marquee.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MARQUEE::act;
using MARQUEE::Work;
namespace SELECT = MARQUEE::SELECT;

constexpr STRING::Hot SELECTING = "note.selecting";
constexpr Whole SHARE = 2'000'000;

void filled(MARQUEE::Making &making, const WORK::Share &share) {
  making.made = std::make_shared<const PICTURE::Cover>(
    SELECT::made(making.figure, making.size, share));
}

auto job(const Work &work) -> WORK::Job {
  return {
    .turn =
      [work] {
        ::filled(*work, WORK::ACTS::share);
        return true;
      },
    .land =
      [work] {
        if (act().work != work) return;
        act().made = work->made;
        act().work = nullptr;
      },
    .drop =
      [work] {
        if (act().work != work) return;
        act().work = nullptr;
        static_cast<void>(MARQUEE::drop());
      }};
}

}  // namespace

auto PHOTO::VIEWS::MARQUEE::figure(const Act &act) -> SELECT::Figure {
  const Flag round = std::string_view(act.tool) == ELLIPSE;
  return {
    .kind = !boxed(act.tool) ? SELECT::FREEHAND
            : round          ? SELECT::ELLIPSE
                             : SELECT::RECTANGLE,
    .box = extent(act),
    .spots = act.path.spots,
    .smooth = act.choice.smooth,
    .feather = act.choice.feather};
}

void PHOTO::VIEWS::MARQUEE::make(Act &act) {
  const PICTURE::Size size =
    SESSION::DOCUMENTS::GET::picture(act.document).size;
  const Work work = std::make_shared<Making>(figure(act), size);
  if (SELECT::cost(work->figure, size) <= ::SHARE) {
    ::filled(*work, WORK::CREW::share(0.0f));
    act.made = work->made;
  } else if (WORK::ACTS::ask({act.document, ::SELECTING, ::job(work)}))
    act.work = work;
}
