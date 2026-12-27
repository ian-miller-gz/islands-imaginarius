// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.copies.hpp"
#include "layers.tree.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

auto front() -> Whole { return DOCUMENTS::GET::front(); }

auto idle() -> Flag { return ::front() != 0 && PIECE::GET::idle(::front()); }

template <void (*ACT)(Whole)>
void acted() {
  if (::front() != 0) ACT(::front());
}

void renamed(Whole document) {
  DOCK::show(LAYERS::PAGE);
  LAYERS::rename(document, DOCUMENTS::GET::picture(document).aimed);
}

const MENU::Row ROWS[] = {
  {LAYERS::WORD, "layer.new", 10, ::acted<LAYERS::add>, ::idle, nullptr,
   "New layer"},
  {LAYERS::WORD, "layer.duplicate", 40, ::acted<LAYERS::duplicate>, ::idle},
  {LAYERS::WORD, "layer.rename", 60, ::acted<::renamed>, ::idle, nullptr,
   "Rename"}};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); });

}  // namespace
