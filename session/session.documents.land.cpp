// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "../work.hpp"
#include "session.documents.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION::DOCUMENTS;
namespace PIECE = PICTURE::PIECE;

constexpr STRING::Hot NOTE = "note.pasting";

auto landed(Whole document, PIECE::Work &work) -> Flag {
  PICTURE::Edit edit = PIECE::done(work);
  edit.act = "act.piece.land";
  return apply(document, std::move(edit)) == LAID;
}

auto asked(Whole document, PIECE::Work begun) -> Flag {
  const auto work = std::make_shared<PIECE::Work>(std::move(begun));
  return WORK::ACTS::ask(
    {document,
     ::NOTE,
     {.turn = [work] { return PIECE::turn(*work, PIECE::LIVE); },
      .land = [work,
               document] { static_cast<void>(::landed(document, *work)); },
      .drop = nullptr}});
}

}  // namespace

auto PHOTO::SESSION::DOCUMENTS::ready(Whole document) -> Flag {
  const PICTURE::Picture &picture = GET::picture(document);
  if (!picture.piece) return true;
  if (WORK::ACTS::GET::busy(document)) return false;
  PIECE::Work work = PIECE::begin(picture);
  if (work.reached.size() > PIECE::LIVE) {
    static_cast<void>(::asked(document, std::move(work)));
    return false;
  }
  static_cast<void>(PIECE::turn(work, PIECE::LIVE));
  return ::landed(document, work);
}

auto PHOTO::SESSION::DOCUMENTS::free(Whole document) -> Flag {
  if (!GET::stands(document)) return false;
  const PICTURE::Picture &picture = GET::picture(document);
  const PICTURE::Bar bar = PICTURE::barred(picture, picture.aimed);
  if (bar.layer == NONE) return true;
  refuse(document, bar);
  return false;
}

void PHOTO::SESSION::DOCUMENTS::refuse(
  Whole document, const PICTURE::Bar &bar) {
  tell(hearers(), &Hearer::refused, document, bar);
}
