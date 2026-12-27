// SPDX-License-Identifier: AGPL-3.0-or-later
#include "form.seeded.hpp"

#include <algorithm>
#include <string_view>

#include "../../session.hpp"
#include "../../views.hpp"
#include "form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "form.seeded";
constexpr STRING::Hot WAIT = "count.wait", NOTHING = "count.none";

struct Wanted {
  Whole document = 0;
  const RECIPE::Row *row = nullptr;
};
Wanted wanted;

auto empty(const RECIPE::Count &count) -> Flag {
  return std::ranges::all_of(
    count.channels.front(), [](Whole one) { return one == 0; });
}

void turned() {
  const auto [document, row] = ::wanted;
  if (document == 0) return;
  if (document != DOCUMENTS::GET::front()) return void(::wanted = {});
  const COUNTED::Answer answer = COUNTED::count(document, COUNTED::TARGET);
  if (!answer.exact) return FOOT::note(FOOT::TOLD, ::WAIT);
  FOOT::lower(FOOT::TOLD);
  if (::empty(*answer.count))
    FOOT::note(FOOT::TOLD, ::NOTHING);
  else if (!FORM::apply(
             RECIPE::made(row->sheet.name, row->seed(*answer.count)),
             row->sheet.title))
    return;
  ::wanted = {};
}

void pressed(VALUES::Standing &) {}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = TURN, .turn = ::turned}) &&
  FORM::offer(FORM::Press{"levels", "auto", ::pressed}) &&
  FORM::offer(FORM::Press{"curves", "auto", ::pressed});

}  // namespace

void PHOTO::VIEWS::FORM::seeded(const RECIPE::Row &row) {
  ::wanted = {DOCUMENTS::GET::front(), &row};
}

auto PHOTO::VIEWS::FORM::seeds(GUI::Handle page) -> Flag {
  Standing &now = state();
  const RECIPE::Row *row = RECIPE::row(now.form.sheet.name);
  return row != nullptr &&
         COUNTED::seeds(page, *row, now.values) != VALUES::STILL;
}
