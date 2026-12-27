// SPDX-License-Identifier: AGPL-3.0-or-later
#include <optional>
#include <utility>

#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using Effects = Vector<PICTURE::Rule>;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot PASTED = "act.style.paste", CLEARED = "act.style.clear";

std::optional<Effects> kept;

void given(const Effects &effects, STRING::Hot act) {
  const Whole front = DOCUMENTS::GET::front();
  if (!PIECE::GET::idle(front) || !DOCUMENTS::ready(front)) return;
  const PICTURE::Picture &before = DOCUMENTS::GET::picture(front);
  PICTURE::Picture after = before;
  for (const Whole one : PICTURE::TREE::chosen(before)) {
    PICTURE::Layer &layer = after.layers[PICTURE::place(before, one)];
    if (STYLE::GET::able(layer)) layer.effects = effects;
  }
  static_cast<void>(DOCUMENTS::apply(
    front, PICTURE::edit(PICTURE::STACKED, before, std::move(after), act)));
}

}  // namespace

void PHOTO::VIEWS::STYLE::copy() {
  const PICTURE::Picture &picture =
    DOCUMENTS::GET::picture(DOCUMENTS::GET::front());
  ::kept = PICTURE::layer(picture, picture.aimed).effects;
}

void PHOTO::VIEWS::STYLE::paste() {
  if (::kept) ::given(*::kept, ::PASTED);
}

void PHOTO::VIEWS::STYLE::clear() { ::given({}, ::CLEARED); }

auto PHOTO::VIEWS::STYLE::GET::copied() -> Flag { return ::kept.has_value(); }
