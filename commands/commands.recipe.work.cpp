// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include "../views.hpp"
#include "../work.hpp"
#include "commands.recipe.hpp"

auto PHOTO::COMMANDS::RECIPES::apply(PICTURE::Rule rule, const String &act)
  -> Flag {
  return VIEWS::FORM::apply(std::move(rule), act);
}

auto PHOTO::COMMANDS::RECIPES::work(const String &name) -> String {
  const Whole percent = Whole(WORK::ACTS::GET::done() * 100);
  const String now =
    VIEWS::FORM::GET::applying() ? std::format("{}%", percent) : "none";
  return std::format(
    "{} {} last {:.3f} s", name, now, VIEWS::FORM::GET::took());
}
