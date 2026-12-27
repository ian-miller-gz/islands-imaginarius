// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../composite.hpp"
#include "../../session.hpp"
#include "layers.copies.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace JOINING = COMPOSITE::JOIN;
using Asked = auto (*)(const PICTURE::Picture &) -> JOINING::Answer;

constexpr STRING::Hot HIDDEN = "note.hidden", LOCKED = "note.locked";
constexpr STRING::Hot MADE = "note.made";

void refused(Whole document, const JOINING::Answer &answer) {
  if (answer.refusal == JOINING::NOTHING) return;
  if (answer.refusal == JOINING::MADE) return FOOT::note(FOOT::TOLD, ::MADE);
  const Flag locked = answer.refusal == JOINING::LOCKED;
  FOOT::note(FOOT::TOLD, locked ? ::LOCKED : ::HIDDEN);
  LAYERS::light(document, answer.layer, locked);
}

void joined(Whole document, Asked asked) {
  if (!DOCUMENTS::GET::stands(document) || !PIECE::GET::idle(document)) return;
  const auto answer = asked(DOCUMENTS::GET::picture(document));
  if (answer.refusal != JOINING::NONE) return ::refused(document, answer);
  static_cast<void>(LAYERS::act(document, [document, asked] {
    static_cast<void>(
      JOIN::begin(document, asked(DOCUMENTS::GET::picture(document))));
  }));
}

}  // namespace

void PHOTO::VIEWS::LAYERS::merge(Whole document) {
  ::joined(document, JOINING::merged);
}

void PHOTO::VIEWS::LAYERS::visible(Whole document) {
  ::joined(document, JOINING::visible);
}

void PHOTO::VIEWS::LAYERS::stamp(Whole document) {
  if (roomy(document)) ::joined(document, JOINING::stamped);
}

void PHOTO::VIEWS::LAYERS::flat(Whole document) {
  ::joined(document, JOINING::flat);
}
