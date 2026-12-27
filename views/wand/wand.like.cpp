// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot MENU = "select";
constexpr Whole GROW = 220, SIMILAR = 230;

auto able() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  return front != 0 && !STEPS::GET::standing() &&
         DOCUMENTS::GET::picture(front).selection;
}

template <TOOLS::WAND::Way WAY>
void liked() {
  if (::able()) WAND::like(DOCUMENTS::GET::front(), WAY);
}

const Flag filed = VIEWS::MENU::offer(
                     VIEWS::MENU::Row{
                       .menu = ::MENU,
                       .id = "act.grow",
                       .rank = ::GROW,
                       .act = ::liked<TOOLS::WAND::GROW>,
                       .able = ::able}) &&
                   VIEWS::MENU::offer(
                     VIEWS::MENU::Row{
                       .menu = ::MENU,
                       .id = "act.similar",
                       .rank = ::SIMILAR,
                       .act = ::liked<TOOLS::WAND::SIMILAR>,
                       .able = ::able});

}  // namespace
