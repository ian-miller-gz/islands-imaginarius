// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "../../text.hpp"
#include "colour.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::PALETTE::Swatch;

constexpr STRING::Hot FIELD = "colour.name", SAME = "note.same";
constexpr STRING::Hot PLACE = "note.swatch";

void taken(GUI::Handle page) {
  if (COLOUR::typed(page, ::FIELD))
    COLOUR::call(PICTURE::STACK::typed(String(GUI::GET::text(page, ::FIELD))));
}

auto twin(const COLOUR::Subject &subject) -> Whole {
  if (subject.kind != COLOUR::SWATCH) return NONE;
  PHOTO::PALETTE::Palette palette = COLOUR::GET::worn(subject.document);
  const PHOTO::PALETTE::Colour trial = COLOUR::GET::trial();
  for (Whole at = 0; at < palette.swatches.size(); ++at)
    if (
      at != subject.swatch &&
      PHOTO::PALETTE::colour(palette.swatches[at]) == trial)
      return at;
  return NONE;
}

void noted(const COLOUR::Subject &subject) {
  static String ours;
  const Whole same = ::twin(subject);
  if (same == NONE) {
    if (!ours.empty() && FOOT::GET::note() == ours) FOOT::lower(FOOT::TOLD);
    ours.clear();
    return;
  }
  const String &name = SESSION::DOCUMENTS::GET::picture(subject.document)
                         .palette.swatches[same]
                         .name;
  const String told =
    name.empty() ? PHOTO::TEXT::fill(::PLACE, {std::to_string(same + 1)})
                 : name;
  FOOT::note(FOOT::TOLD, ::SAME, {told});
  ours = PHOTO::TEXT::fill(::SAME, {told});
}

void shown(GUI::Handle page) {
  const COLOUR::Subject subject = COLOUR::GET::subject();
  GUI::set(page, ::FIELD, GUI::Visibility{subject.kind == COLOUR::SWATCH});
  if (!GUI::GET::seated(page) || GUI::GET::editing(page) != ::FIELD)
    GUI::set(page, ::FIELD, GUI::Text{COLOUR::GET::now().name});
  ::noted(subject);
}

}  // namespace

auto PHOTO::VIEWS::COLOUR::name() -> Part { return {::taken, ::shown}; }
