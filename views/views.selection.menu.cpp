// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../session.hpp"
#include "raised/raised.menu.hpp"
#include "views.selection.layer.hpp"
#include "views.steps.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MENU::Row;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SELECT = "select";

auto front() -> const PICTURE::Picture & {
  return DOCUMENTS::GET::picture(DOCUMENTS::GET::front());
}

auto layer() -> const PICTURE::Layer & {
  return PICTURE::layer(::front(), ::front().aimed);
}

template <void (*ACT)(Whole)>
void acted() {
  ACT(DOCUMENTS::GET::front());
}

void loaded() {
  SELECTION::load(
    DOCUMENTS::GET::front(), ::front().aimed, SELECTION::PIXELS,
    TOOLS::SELECT::NEW);
}

auto idle() -> Flag {
  return DOCUMENTS::GET::front() != 0 && !STEPS::GET::standing();
}

auto selected() -> Flag { return ::idle() && ::front().selection; }

auto kept() -> Flag {
  return ::idle() && !::front().selection &&
         SELECTION::GET::last(DOCUMENTS::GET::front());
}

auto drawn() -> Flag { return ::idle() && ::layer().tiles.table; }

const Row ROWS[] = {
  {::SELECT, "select.all", 10, ::acted<SELECTION::all>, ::idle, nullptr, "All"},
  {::SELECT, "select.none", 20, ::acted<SELECTION::none>, ::selected, nullptr,
   "Deselect"},
  {::SELECT, "select.last", 30, ::acted<SELECTION::last>, ::kept, nullptr,
   "Reselect"},
  {::SELECT, "select.rest", 40, ::acted<SELECTION::rest>, ::idle, nullptr,
   "Inverse"},
  {::SELECT, "select.pixels", 110, ::loaded, ::drawn}};

const Flag filed =
  std::ranges::all_of(::ROWS, [](const Row &row) { return MENU::offer(row); });

}  // namespace
