// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.order.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::STACK::Way;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace STACK = PICTURE::STACK;

constexpr STRING::Hot ARRANGE = "layer.arrange";
constexpr Whole LEADS = 300;

template <Way WAY>
void acted() {
  LAYERS::move(DOCUMENTS::GET::front(), WAY);
}

template <Way WAY>
auto able() -> Flag {
  return LAYERS::moves(DOCUMENTS::GET::front(), WAY);
}

template <Way WAY>
auto row(STRING::Hot id, Whole rank, STRING::Hot key) -> MENU::Row {
  return {
    .menu = ::ARRANGE,
    .id = id,
    .rank = rank,
    .act = ::acted<WAY>,
    .able = ::able<WAY>,
    .key = key};
}

const MENU::Row ROWS[] = {
  ::row<STACK::FRONT>("layer.top", 10, LAYERS::TOP),
  ::row<STACK::FORWARD>("layer.up", 20, LAYERS::RISE),
  ::row<STACK::BACKWARD>("layer.down", 30, LAYERS::SINK),
  ::row<STACK::BACK>("layer.bottom", 40, LAYERS::BOTTOM),
  {.menu = LAYERS::ROW,
   .id = "leads.layer.arrange",
   .rank = ::LEADS,
   .leads = ::ARRANGE}};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); });

}  // namespace

auto PHOTO::VIEWS::LAYERS::moves(Whole document, Way way) -> Flag {
  if (!DOCUMENTS::GET::stands(document) || !PIECE::GET::idle(document))
    return false;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  return !PICTURE::none(
    STACK::arranged(picture, PICTURE::TREE::chosen(picture), way));
}

void PHOTO::VIEWS::LAYERS::move(Whole document, Way way) {
  if (!moves(document, way)) return;
  static_cast<void>(edit(document, [way](const PICTURE::Picture &picture) {
    return STACK::arranged(picture, PICTURE::TREE::chosen(picture), way);
  }));
}
