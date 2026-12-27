// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "layers.lines.hpp"
#include "layers.mask.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Picture;
namespace DOCUMENTS = SESSION::DOCUMENTS;

Map<Whole, Whole> looked;

auto covered(const Picture &picture) -> PICTURE::Selection {
  return PICTURE::layer(picture, picture.aimed).mask;
}

auto ours(Whole document) -> Flag {
  return LENS::GET::sight(document).cover == ::covered;
}

void settled(Whole document) {
  if (!::ours(document)) return;
  const Picture &picture = DOCUMENTS::GET::picture(document);
  const Flag grey = LENS::GET::sight(document).kind == LENS::GREY;
  const Flag stays = picture.aimed == ::looked[document] &&
                     ::covered(picture) &&
                     (!grey || picture.face == PICTURE::MASK);
  if (!stays) LENS::show(document, {});
}

auto filmed() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (front != 0) LAYERS::MASK::look(front, LENS::FILM);
  return front != 0;
}

const Flag struck = HEARING::offer(
  HEARING::Act{
    {.area = "Layers", .act = LAYERS::MASK::FILM, .chord = {.code = '\\'}},
    ::filmed});

const Flag filed = DOCUMENTS::offer(
  {.name = "layers.look",
   .told = [](const DOCUMENTS::Told &told) { ::settled(told.document); },
   .aimed = ::settled,
   .closed = [](Whole document) { ::looked.erase(document); }});

}  // namespace

void PHOTO::VIEWS::LAYERS::MASK::look(Whole document, LENS::Kind kind) {
  const Picture &picture = DOCUMENTS::GET::picture(document);
  const Flag filmed = picture.face == PICTURE::QUICK && kind == LENS::FILM;
  if (!::covered(picture) || filmed) return;
  if (::ours(document) && LENS::GET::sight(document).kind == kind)
    return LENS::show(document, {});
  if (kind == LENS::GREY)
    choose(document, picture.aimed, picture.chosen, PICTURE::MASK);
  ::looked[document] = picture.aimed;
  LENS::show(document, {kind, ::covered});
}
