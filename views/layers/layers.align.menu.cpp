// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "../views.align.hpp"
#include "layers.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace ALIGN = PHOTO::ALIGN;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot WITHIN = "layer.align";
constexpr Whole FEWEST = 3;

template <ALIGN::Edge EDGE>
void aligned() {
  LAYERS::align(DOCUMENTS::GET::front(), EDGE);
}

template <ALIGN::Axis AXIS>
void spread() {
  LAYERS::distribute(DOCUMENTS::GET::front(), AXIS);
}

auto any() -> Flag {
  return PIECE::GET::idle(DOCUMENTS::GET::front()) &&
         LAYERS::GET::picked(DOCUMENTS::GET::front()) > 0;
}

auto many() -> Flag {
  return ::any() && LAYERS::GET::picked(DOCUMENTS::GET::front()) >= ::FEWEST;
}

const MENU::Row ROWS[] = {
  {::WITHIN, "align.left", 10, ::aligned<ALIGN::LEFT>, ::any},
  {::WITHIN, "align.centre", 20, ::aligned<ALIGN::CENTRE>, ::any},
  {::WITHIN, "align.right", 30, ::aligned<ALIGN::RIGHT>, ::any},
  {::WITHIN, "align.top", 110, ::aligned<ALIGN::TOP>, ::any},
  {::WITHIN, "align.middle", 120, ::aligned<ALIGN::MIDDLE>, ::any},
  {::WITHIN, "align.bottom", 130, ::aligned<ALIGN::BOTTOM>, ::any},
  {::WITHIN, "align.across", 210, ::spread<ALIGN::ACROSS>, ::many},
  {::WITHIN, "align.down", 220, ::spread<ALIGN::DOWN>, ::many}};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); });

}  // namespace
