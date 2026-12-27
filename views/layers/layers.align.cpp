// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../../session.hpp"
#include "../views.align.hpp"
#include "../views.bounds.hpp"
#include "layers.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace ALIGN = PHOTO::ALIGN;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot ALIGNED = "act.align", SPREAD = "act.distribute";
constexpr STRING::Hot EMPTY = "note.empty", FEW = "note.few";
constexpr Whole FEWEST = 3;

void landed(Whole document, Vector<ALIGN::Shift> shifts, STRING::Hot act) {
  if (shifts.empty()) return;
  const auto picture =
    std::make_shared<PICTURE::Picture>(DOCUMENTS::GET::picture(document));
  const auto edit = std::make_shared<PICTURE::Edit>();
  static_cast<void>(MAKING::begin(
    document,
    {.large = true,
     .turn =
       [picture, edit, shifts = std::move(shifts), act] {
         *edit = ALIGN::shifted(*picture, shifts, act, WORK::ACTS::share);
         return true;
       },
     .land =
       [document, edit] {
         static_cast<void>(DOCUMENTS::apply(document, std::move(*edit)));
       }}));
}

void aligned(Whole document, ALIGN::Edge edge) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const Vector<ALIGN::Box> boxes = BOUNDS::picked(picture);
  if (boxes.empty()) return FOOT::note(FOOT::TOLD, ::EMPTY);
  ::landed(
    document, ALIGN::aligned(boxes, ALIGN::frame(picture, boxes), edge),
    ::ALIGNED);
}

void spread(Whole document, ALIGN::Axis axis) {
  const Vector<ALIGN::Box> boxes =
    BOUNDS::picked(DOCUMENTS::GET::picture(document));
  if (boxes.size() < ::FEWEST) return FOOT::note(FOOT::TOLD, ::FEW);
  ::landed(document, ALIGN::distributed(boxes, axis), ::SPREAD);
}

}  // namespace

void PHOTO::VIEWS::LAYERS::align(Whole document, ALIGN::Edge edge) {
  static_cast<void>(act(document, [=] { ::aligned(document, edge); }));
}

void PHOTO::VIEWS::LAYERS::distribute(Whole document, ALIGN::Axis axis) {
  static_cast<void>(act(document, [=] { ::spread(document, axis); }));
}

auto PHOTO::VIEWS::LAYERS::GET::picked(Whole document) -> Whole {
  if (!DOCUMENTS::GET::stands(document)) return 0;
  return PICTURE::TREE::chosen(DOCUMENTS::GET::picture(document)).size();
}
