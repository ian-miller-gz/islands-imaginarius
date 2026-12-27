// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.number.hpp"

#include <algorithm>
#include <cmath>

namespace {

constexpr Whole SHORT = 16, LONG = 128;
constexpr Integer STEPS = 2;

}  // namespace

auto PHOTO::VIEWS::NUMBER::given(
  GUI::Handle page, STRING::Hot id, Integer standing) -> Integer {
  const Flag ended = GUI::GET::committed(page, id);
  String typed = ended ? String(GUI::GET::text(page, id)) : String();
  const String left = walked(page, id, standing, ended);
  if (!ended) typed = left;
  if (!typed.empty())
    return STRING::number<Integer>(STRING::trim(typed), standing);
  if (GUI::GET::dialled(page, id))
    return Integer(std::lround(GUI::GET::value(page, id)));
  return standing;
}

void PHOTO::VIEWS::NUMBER::write(GUI::Handle page, const Cell &cell) {
  const auto &[id, value, least, most] = cell;
  GUI::Dial dial = GUI::GET::dial(page, id);
  const Integer end = std::max(most, least + ::STEPS);
  dial.least = Float(least);
  dial.most = Float(end);
  dial.steps = Whole(end - least);
  dial.resting = Float(value);
  if (!GUI::GET::held(page)) GUI::set(page, id, dial);
  GUI::set(page, id, GUI::Value{Float(value)});
  if (!GUI::GET::seated(page) || GUI::GET::editing(page) != id)
    GUI::set(page, id, GUI::Text{std::to_string(value)});
}

void PHOTO::VIEWS::NUMBER::type(
  GUI::Handle page, STRING::Hot id, Integer value) {
  const String number = std::to_string(value);
  GUI::set(page, id, GUI::Text{number});
  GUI::edit(page, id);
  GUI::set(page, id, GUI::Caret{number.size(), 0});
}

auto PHOTO::VIEWS::NUMBER::reached(Whole side, Whole standing) -> Whole {
  return std::max(standing, std::clamp(side, ::SHORT, ::LONG));
}
