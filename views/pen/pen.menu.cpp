// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot MENU = "layer.path";

auto able() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0 || !PIECE::GET::idle(front)) return false;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  const PICTURE::Form form = PICTURE::layer(picture, picture.aimed).form;
  return form == PICTURE::TYPE || form == PICTURE::SHAPE;
}

const MENU::Row ROWS[] = {
  {.menu = "layer.row",
   .id = "leads.layer.path",
   .rank = 130,
   .leads = ::MENU},
  {::MENU, "act.path.fill", 10, [] { PEN::acted("paint"); }, ::able},
  {::MENU, "act.path.stroke", 20, [] { PEN::acted("along"); }, ::able},
  {::MENU, "path.select", 110, [] { PEN::acted("selection"); }, ::able}};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); });

}  // namespace
