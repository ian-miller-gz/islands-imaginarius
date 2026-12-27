// SPDX-License-Identifier: AGPL-3.0-or-later
#include "quick.hpp"

#include <algorithm>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Picture;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SHOWN = 900;

Vector<Whole> standing;
Whole waiting = 0;

auto covered(const Picture &picture) -> PICTURE::Selection {
  return picture.selection;
}

void faced(Whole document, PICTURE::Face face) {
  const Picture &picture = DOCUMENTS::GET::picture(document);
  DOCUMENTS::choose(document, picture.aimed, picture.chosen, face);
}

void turned() {
  if (::waiting == 0) return;
  if (!DOCUMENTS::GET::stands(::waiting)) return void(::waiting = 0);
  if (!SELECTION::vacant(::waiting)) return;
  const Flag quick = QUICK::GET::standing(::waiting);
  ::faced(::waiting, quick ? PICTURE::BODY : PICTURE::QUICK);
  ::waiting = 0;
}

void followed(Whole document) {
  if (DOCUMENTS::GET::picture(document).piece && QUICK::GET::standing(document))
    ::faced(document, PICTURE::BODY);
  const Flag quick = QUICK::GET::standing(document);
  const Flag stood = std::ranges::find(::standing, document) != end(::standing);
  if (quick == stood) return;
  if (quick) {
    ::standing.push_back(document);
    return LENS::show(document, {LENS::FILM, ::covered});
  }
  std::erase(::standing, document);
  if (LENS::GET::sight(document).cover == ::covered) LENS::show(document, {});
  QUICK::settle(document);
}

void blackened(Whole document) {
  if (QUICK::blank(DOCUMENTS::GET::picture(document)))
    ::faced(document, PICTURE::QUICK);
}

const Flag filed = VIEWS::offer(
                     Turn{
                       .name = "quick",
                       .stage = TURN,
                       .rank = ::SHOWN,
                       .turn =
                         [] {
                           ::turned();
                           std::ranges::for_each(
                             DOCUMENTS::GET::all(), ::followed);
                           QUICK::hands();
                         }}) &&
                   DOCUMENTS::offer(
                     {.name = "quick",
                      .opened = ::blackened,
                      .told =
                        [](const DOCUMENTS::Told &told) {
                          if (told.way != DOCUMENTS::DONE)
                            ::blackened(told.document);
                        },
                      .closed =
                        [](Whole document) {
                          std::erase(::standing, document);
                        }});

}  // namespace

void PHOTO::VIEWS::QUICK::turn(Whole document) { ::waiting = document; }

auto PHOTO::VIEWS::QUICK::GET::standing(Whole document) -> Flag {
  return document != 0 &&
         DOCUMENTS::GET::picture(document).face == PICTURE::QUICK;
}
