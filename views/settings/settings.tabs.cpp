// SPDX-License-Identifier: AGPL-3.0-or-later
#include "settings.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot WINDOW = "settings.ask", RESET = "settings.reset";
constexpr Float FOOT = 36.0f;
constexpr STRING::Hot TAB = ".tab", CHOSEN = "selected", REST = "word";

auto panel(const SETTINGS::Page &one) -> String {
  return String(SETTINGS::NAME) + "." + one.name;
}

void deepened(GUI::Handle page, GUI::Extent size) {
  const Float x = GUI::GET::position(page, ::RESET).x;
  GUI::set(page, ::WINDOW, size);
  GUI::set(page, ::RESET, GUI::Position{x, size.h - ::FOOT});
}

}  // namespace

void PHOTO::VIEWS::SETTINGS::press(GUI::Handle page) {
  for (const Page &one : GET::pages())
    if (GUI::GET::clicked(page, (::panel(one) + ::TAB).c_str()))
      raise(one.rank);
}

void PHOTO::VIEWS::SETTINGS::show(GUI::Handle page) {
  const Flag many = GET::pages().size() > 1;
  for (const Page &one : GET::pages()) {
    const Flag front = one.rank == GET::page().rank;
    const String name = ::panel(one), tab = name + ::TAB;
    GUI::set(page, name.c_str(), GUI::Visibility{front});
    GUI::set(page, tab.c_str(), GUI::Visibility{many});
    GUI::set(page, tab.c_str(), GUI::Style{front ? ::CHOSEN : ::REST});
    if (front) ::deepened(page, GUI::GET::extent(page, name.c_str()));
  }
}
