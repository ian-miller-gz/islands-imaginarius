// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.piece.hpp"

#include <utility>

#include "../session.hpp"
#include "../work.hpp"
#include "views.steps.hpp"
#include "views.surface.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

template <auto (*ACT)(Whole)->Flag>
auto fronted() -> Flag {
  return ACT(DOCUMENTS::GET::front());
}

const Flag filed = STEPS::offer(
  STEPS::Step{
    .name = "piece",
    .rank = STEPS::PIECE,
    .escape = ::fronted<PIECE::back>,
    .enter = ::fronted<PIECE::land>});

}  // namespace

auto PHOTO::VIEWS::PIECE::back(Whole document) -> Flag {
  if (!GET::standing(document) || !GET::idle(document)) return false;
  PICTURE::Edit edit = PICTURE::PIECE::back(DOCUMENTS::GET::picture(document));
  edit.act = "act.piece.back";
  return DOCUMENTS::apply(document, std::move(edit)) == DOCUMENTS::LAID;
}

auto PHOTO::VIEWS::PIECE::GET::standing(Whole document) -> Flag {
  return DOCUMENTS::GET::picture(document).piece != nullptr;
}

auto PHOTO::VIEWS::PIECE::GET::idle(Whole document) -> Flag {
  return *SURFACE::GET::trial(document) == '\0' &&
         !WORK::ACTS::GET::busy(document);
}
