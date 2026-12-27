// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.copies.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

auto front() -> Whole { return DOCUMENTS::GET::front(); }

template <void (*ACT)(Whole)>
void acted() {
  if (::front() != 0) ACT(::front());
}

auto idle() -> Flag { return ::front() != 0 && PIECE::GET::idle(::front()); }

auto cuts() -> Flag { return LAYERS::GET::cuts(::front()); }

const MENU::Row ROWS[] = {
  {.menu = LAYERS::ROW,
   .id = "layer.duplicate",
   .rank = 20,
   .act = ::acted<LAYERS::duplicate>,
   .able = ::idle},
  {.menu = LAYERS::ROW,
   .id = "layer.copy",
   .rank = 30,
   .act = ::acted<LAYERS::copy>,
   .able = ::idle},
  {.menu = "layer",
   .id = "act.layer.via.copy",
   .rank = 20,
   .act = ::acted<LAYERS::copied>,
   .able = ::idle,
   .key = LAYERS::VIA_COPY},
  {.menu = "layer",
   .id = "act.layer.via.cut",
   .rank = 30,
   .act = ::acted<LAYERS::cut>,
   .able = ::cuts,
   .key = LAYERS::VIA_CUT}};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); });

}  // namespace
