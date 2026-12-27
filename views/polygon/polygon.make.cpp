// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../work.hpp"
#include "polygon.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using POLYGON::act;
using POLYGON::Making;
using POLYGON::Work;
namespace SELECT = TOOLS::SELECT;

constexpr STRING::Hot SELECTING = "note.selecting";
constexpr Whole SHARE = 2'000'000;

auto made(const Making &work, const WORK::Share &share) -> PICTURE::Selection {
  return std::make_shared<const PICTURE::Cover>(
    SELECT::made(work.figure, work.size, share));
}

auto job(const Work &work) -> WORK::Job {
  return {
    .turn =
      [work] {
        work->made = ::made(*work, WORK::ACTS::share);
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
        static_cast<void>(POLYGON::drop());
      }};
}

}  // namespace

void PHOTO::VIEWS::POLYGON::make(Act &act) {
  const auto &[smooth, feather] = choice();
  const Work work = std::make_shared<Making>(
    SELECT::Figure{
      .kind = SELECT::FREEHAND,
      .spots = act.corners,
      .smooth = smooth,
      .feather = feather},
    SESSION::DOCUMENTS::GET::picture(act.document).size);
  if (SELECT::cost(work->figure, work->size) <= ::SHARE)
    act.made = ::made(*work, WORK::CREW::share(0.0f));
  else if (WORK::ACTS::ask({act.document, ::SELECTING, ::job(work)}))
    act.work = work;
}
