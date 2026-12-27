// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../../session.hpp"
#include "layers.copies.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace TAKING = TOOLS::CLIP;

constexpr STRING::Hot COPYING = "note.copying", UNDRAWN = "note.undrawn";
constexpr Whole LIVE = 64;

struct Made {
  PICTURE::Picture picture;
  TAKING::Work work;
  Flag cut = false, drawn = false;
  PICTURE::Edit edit;
};

auto turned(Made &made) -> Flag {
  if (!TAKING::turn(made.work, ::LIVE)) return false;
  const TAKING::Clip clip = TAKING::done(made.work);
  made.drawn = clip.tiles.table != nullptr;
  if (made.drawn) made.edit = TAKING::lifted(made.picture, clip, made.cut);
  return true;
}

void landed(Whole document, Made &made) {
  if (!made.drawn) return FOOT::note(FOOT::TOLD, ::UNDRAWN);
  static_cast<void>(DOCUMENTS::apply(document, std::move(made.edit)));
}

auto large(const PICTURE::Picture &picture) -> Flag {
  const PICTURE::Window box = PICTURE::box(*picture.selection);
  return PICTURE::met(picture.size, box).size() > ::LIVE;
}

void begun(Whole document, Flag cut) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (!picture.selection) return;
  if (cut && !DOCUMENTS::free(document)) return;
  const auto made = std::make_shared<Made>(Made{
    .picture = picture, .work = TAKING::begin(picture, false), .cut = cut});
  static_cast<void>(MAKING::begin(
    document, {.note = ::COPYING,
               .large = cut && ::large(picture),
               .turn = [made] { return ::turned(*made); },
               .land = [made, document] { ::landed(document, *made); }}));
}

auto single(const PICTURE::Picture &picture) -> Flag {
  const PICTURE::Form form = PICTURE::layer(picture, picture.aimed).form;
  return picture.chosen.empty() && form != PICTURE::GROUP &&
         form != PICTURE::ADJUSTMENT;
}

}  // namespace

void PHOTO::VIEWS::LAYERS::copied(Whole document) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (!::single(picture) || (!picture.selection && !picture.piece))
    return duplicate(document);
  if (!roomy(document)) return;
  static_cast<void>(act(document, [document] { ::begun(document, false); }));
}

void PHOTO::VIEWS::LAYERS::cut(Whole document) {
  if (!GET::cuts(document) || !roomy(document)) return;
  static_cast<void>(act(document, [document] { ::begun(document, true); }));
}

auto PHOTO::VIEWS::LAYERS::GET::cuts(Whole document) -> Flag {
  if (!DOCUMENTS::GET::stands(document) || !PIECE::GET::idle(document))
    return false;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  return ::single(picture) && (picture.selection || picture.piece);
}
