// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "../disk.hpp"
#include "../session.hpp"
#include "../work.hpp"
#include "views.foot.hpp"
#include "views.wand.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using WAND::Asked;
using WAND::asked;
using Made = std::shared_ptr<TOOLS::WAND::Work>;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SELECTING = "note.selecting", HIDDEN = "note.hidden";
constexpr Whole FRAME = 64;
constexpr Whole SLICE = 512;
constexpr STRING::Hot ACTS[] = {"act.wand", "act.grow", "act.similar"};

auto stale(Whole document, const Asked &now) -> Flag {
  return !PICTURE::none(
    {PICTURE::SELECTED, DOCUMENTS::GET::picture(document), now.read});
}

void landed(Whole document, const Made &work) {
  const auto found = asked().find(document);
  if (found == asked().end() || found->second.work != work) return;
  if (::stale(document, found->second))
    return void(found->second.work = nullptr);
  const Asked now = std::move(asked().extract(found).mapped());
  SELECTION::take(
    document, TOOLS::WAND::done(*work), now.join, ::ACTS[now.way]);
  WAND::tell({now.frames, DISK::GET::clock() - now.since});
}

void dropped(Whole document, const Made &work) {
  const auto found = asked().find(document);
  if (found != asked().end() && found->second.work == work)
    asked().erase(found);
}

auto job(Whole document, const Made &work) -> WORK::Job {
  return {
    .turn =
      [work] { return TOOLS::WAND::turn(*work, ::SLICE, WORK::ACTS::share); },
    .land = [document, work] { ::landed(document, work); },
    .drop = [document, work] { ::dropped(document, work); }};
}

auto seen(const PICTURE::Picture &picture, const Asked &now) -> Flag {
  if (now.way != TOOLS::WAND::PRESS && !picture.selection) return false;
  if (PICTURE::seat(picture.size, now.at) == NONE) return false;
  if (now.choice.shown || !PICTURE::barred(picture, now.layer).hidden)
    return true;
  FOOT::note(FOOT::TOLD, ::HIDDEN);
  return false;
}

auto made(const Asked &now) -> TOOLS::WAND::Work {
  if (now.way == TOOLS::WAND::PRESS)
    return TOOLS::WAND::begin(now.read, now.at, now.choice);
  return TOOLS::WAND::begin(now.read, now.choice, now.way);
}

}  // namespace

void PHOTO::VIEWS::WAND::begin(Whole document) {
  Asked &now = asked().at(document);
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (now.grey) SELECTION::none(document);
  if (now.grey || !::seen(picture, now)) return void(asked().erase(document));
  now.read = picture;
  now.read.aimed = now.layer;
  now.work = std::make_shared<TOOLS::WAND::Work>(::made(now));
  const Made work = now.work;
  const Flag brief =
    now.way == TOOLS::WAND::PRESS || PICTURE::tiles(picture.size) <= ::FRAME;
  if (brief && TOOLS::WAND::turn(*work, ::FRAME))
    return ::landed(document, work);
  if (!WORK::ACTS::ask({document, ::SELECTING, ::job(document, work)}))
    now.work = nullptr;
}

auto PHOTO::VIEWS::WAND::withdraw(Whole document) -> Flag {
  const auto found = asked().extract(document);
  if (found.empty()) return false;
  if (found.mapped().work) static_cast<void>(WORK::ACTS::halt(document));
  return true;
}
