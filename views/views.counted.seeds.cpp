// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include "../session.hpp"
#include "views.counted.hpp"
#include "views.foot.hpp"
#include "views.property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot WAIT = "count.wait";

struct Pressed {
  GUI::Handle page = GUI::NONE;
  std::string_view recipe;
  Whole document = 0, layer = 0;
  auto operator==(const Pressed &) const -> Flag = default;
};
Pressed pressed;

const Flag filed = (PROPERTY::seeds(COUNTED::seeds), true);

}  // namespace

auto PHOTO::VIEWS::COUNTED::seeds(
  GUI::Handle page, const RECIPE::Row &row, VALUES::Standing &standing)
  -> VALUES::Told {
  if (row.seed == nullptr) return VALUES::STILL;
  const Whole front = DOCUMENTS::GET::front();
  const Pressed here{
    page, row.sheet.name, front, DOCUMENTS::GET::picture(front).aimed};
  if (standing.acted != NONE) ::pressed = here;
  if (::pressed != here) return VALUES::STILL;
  const Answer answer = input(page);
  if (!answer.exact) {
    FOOT::note(FOOT::TOLD, ::WAIT);
    return VALUES::STILL;
  }
  ::pressed = {};
  standing.values = row.seed(*answer.count);
  return VALUES::SET;
}
