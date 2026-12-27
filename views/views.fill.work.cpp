// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../disk.hpp"
#include "../session.hpp"
#include "../work.hpp"
#include "views.fill.internal.hpp"
#include "views.foot.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using FILL::asked;
using FILL::Made;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot FILLING = "note.filling";
constexpr STRING::Hot BUCKET = "tool.bucket", FILLED = "edit.fill";

void dropped(Whole document, const Made &work) {
  const auto found = asked().find(document);
  if (found != asked().end() && found->second.work == work)
    asked().erase(found);
}

auto turned(TOOLS::FILL::Work &work) -> Flag {
  const Flag made = TOOLS::FILL::turn(work, FILL::SHARE, WORK::ACTS::share);
  WORK::ACTS::tell(TOOLS::FILL::GET::made(work));
  return made;
}

auto job(Whole document, const Made &work) -> WORK::Job {
  return {
    .turn = [work] { return ::turned(*work); },
    .land = [document, work] { FILL::landed(document, work); },
    .drop = [document, work] { ::dropped(document, work); }};
}

}  // namespace

void PHOTO::VIEWS::FILL::hand(Whole document, const Made &work) {
  if (!WORK::ACTS::ask({document, ::FILLING, ::job(document, work)}))
    asked().at(document).work = nullptr;
}

void PHOTO::VIEWS::FILL::landed(Whole document, const Made &work) {
  const auto found = asked().find(document);
  if (found == asked().end() || found->second.work != work) return;
  const Whole laid = work->laid;
  const STRING::Hot act = found->second.whole ? ::FILLED : ::BUCKET;
  const DOCUMENTS::Answer answer =
    DOCUMENTS::apply(document, TOOLS::FILL::done(*work, act));
  if (answer == DOCUMENTS::STALE || answer == DOCUMENTS::WAIT)
    return void(found->second.work = nullptr);
  FILL::tell(
    {answer == DOCUMENTS::LAID ? laid : 0, found->second.frames,
     DISK::GET::clock() - found->second.since});
  asked().erase(found);
}
