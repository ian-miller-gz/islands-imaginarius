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

constexpr STRING::Hot OUTSIDE = "note.outside";
constexpr Float FRAME = 0.006f;
constexpr Whole FULL = 100;

auto allowed(Whole document, const FILL::Asked &now) -> Flag {
  if (!DOCUMENTS::free(document)) return false;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const auto &selection = picture.selection;
  if (now.whole || !selection || picture.face == PICTURE::QUICK) return true;
  if (PICTURE::coverage(*selection, now.at) > 0) return true;
  FOOT::note(FOOT::TOLD, ::OUTSIDE);
  return false;
}

auto paint(const FILL::All &all) -> TOOLS::Paint {
  const Whole full = PHOTO::PALETTE::WHOLE;
  const Whole part = (all.way.opacity * full + ::FULL / 2) / ::FULL;
  return {
    .source = TOOLS::plain(all.colour),
    .blend = all.way.blend,
    .opacity = PICTURE::Channel(part)};
}

auto begun(const PICTURE::Picture &picture, const FILL::Asked &now) -> Made {
  namespace FILLS = TOOLS::FILL;
  const TOOLS::Paint paint = ::paint(now.all);
  return std::make_shared<FILLS::Work>(
    now.whole ? FILLS::begin(picture, paint, now.all.keep)
              : FILLS::begin(picture, now.at, now.where, paint));
}

auto soon(TOOLS::FILL::Work &work) -> Flag {
  const Float since = DISK::GET::clock();
  const WORK::Share share = WORK::CREW::share(0.0f);
  while (DISK::GET::clock() - since < ::FRAME)
    if (TOOLS::FILL::turn(work, FILL::SHARE, share)) return true;
  return false;
}

}  // namespace

void PHOTO::VIEWS::FILL::begin(Whole document) {
  Asked &now = asked().at(document);
  if (!::allowed(document, now)) return void(asked().erase(document));
  const Made work = ::begun(DOCUMENTS::GET::picture(document), now);
  now.work = work;
  if (::soon(*work)) return landed(document, work);
  hand(document, work);
}
