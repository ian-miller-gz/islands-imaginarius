// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.clip.hpp"

#include <memory>
#include <utility>

#include "../session.hpp"
#include "views.foot.hpp"
#include "views.making.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace TAKING = TOOLS::CLIP;

constexpr STRING::Hot COPYING = "note.copying", DELETING = "note.deleting";
constexpr STRING::Hot UNDRAWN = "note.undrawn";
constexpr Whole LIVE = 64;

struct Act {
  Flag shown = false, keeps = false, clears = false;
};

struct Made {
  Act act;
  PICTURE::Picture picture;
  TAKING::Work work;
  TAKING::Clip clip;
  PICTURE::Edit edit;
};

auto turned(Made &made) -> Flag {
  if (made.act.keeps) {
    if (!TAKING::turn(made.work, ::LIVE)) return false;
    made.clip = TAKING::done(made.work);
  }
  if (!made.act.clears) return true;
  made.edit = TAKING::cleared(made.picture);
  made.edit.act = made.act.keeps ? "act.cut" : "act.clear";
  return true;
}

void landed(Whole document, Made &made) {
  Flag drawn = !made.act.keeps || made.clip.tiles.table != nullptr;
  if (drawn && made.act.clears) {
    const auto answer = DOCUMENTS::apply(document, std::move(made.edit));
    if (answer == DOCUMENTS::STALE || answer == DOCUMENTS::WAIT) return;
    drawn = answer == DOCUMENTS::LAID;
  }
  if (!drawn) return FOOT::note(FOOT::TOLD, ::UNDRAWN);
  if (made.act.keeps) SESSION::CLIPBOARD::keep(std::move(made.clip));
}

auto large(const PICTURE::Picture &picture, const Act &act) -> Flag {
  return act.clears && !picture.piece &&
         PICTURE::met(picture.size, PICTURE::box(*picture.selection)).size() >
           ::LIVE;
}

void begun(Whole document, const Act &act) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const auto made =
    std::make_shared<Made>(Made{.act = act, .picture = picture});
  if (act.keeps) made->work = TAKING::begin(picture, act.shown);
  static_cast<void>(MAKING::begin(
    document, {.note = act.keeps ? ::COPYING : ::DELETING,
               .large = ::large(picture, act),
               .turn = [made] { return ::turned(*made); },
               .land = [made, document] { ::landed(document, *made); }}));
}

void cleared(Whole document, Flag keeps) {
  if (!DOCUMENTS::GET::stands(document) || CLIP::GET::working(document)) return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const Flag mask = picture.face == PICTURE::QUICK;
  if (!picture.piece && (!picture.selection || mask)) return;
  if (picture.piece || DOCUMENTS::free(document))
    ::begun(document, {.keeps = keeps, .clears = true});
}

void copied(Whole document, Flag shown) {
  if (DOCUMENTS::GET::stands(document) && !CLIP::GET::working(document))
    ::begun(document, {.shown = shown, .keeps = true});
}

}  // namespace

void PHOTO::VIEWS::CLIP::copy(Whole document) { ::copied(document, false); }

void PHOTO::VIEWS::CLIP::visible(Whole document) { ::copied(document, true); }

void PHOTO::VIEWS::CLIP::cut(Whole document) { ::cleared(document, true); }

void PHOTO::VIEWS::CLIP::clear(Whole document) { ::cleared(document, false); }
