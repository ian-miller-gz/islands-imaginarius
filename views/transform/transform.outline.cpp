// SPDX-License-Identifier: AGPL-3.0-or-later
#include "transform.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole RANK = 310;

auto front() -> Whole { return DOCUMENTS::GET::front(); }

auto able() -> Flag {
  return ::front() != 0 && !STEPS::GET::standing() &&
         DOCUMENTS::GET::picture(::front()).selection;
}

const Flag filed = MENU::offer(
  MENU::Row{
    .menu = "select",
    .id = "select.outline",
    .rank = ::RANK,
    .act = [] { TRANSFORM::outline(::front()); },
    .able = ::able});

}  // namespace

void PHOTO::VIEWS::TRANSFORM::outline(Whole document) {
  if (!GET::standing(document)) begin({.document = document, .outline = true});
}
