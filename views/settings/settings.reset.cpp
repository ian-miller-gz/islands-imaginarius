// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../text.hpp"
#include "settings.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace VALUES = SESSION::VALUES;

constexpr STRING::Hot BUTTON = "settings.reset";
constexpr STRING::Hot REST = "place", IDLE = "idle";
enum Answer { RESET, CANCEL };

void asked() {
  QUESTION::raise(
    ::BUTTON,
    {.text = PHOTO::TEXT::get("settings.reset.question"),
     .answers =
       {PHOTO::TEXT::get("settings.reset.first"),
        PHOTO::TEXT::get("settings.reset.cancel")},
     .enter = ::CANCEL},
    {SETTINGS::NAME, ::BUTTON});
}

void reset() {
  Vector<String> keys;
  for (const VALUES::Row &row : VALUES::GET::rows())
    if (row.whose == VALUES::SETTING) keys.push_back(row.key);
  VALUES::first(keys);
}

}  // namespace

void PHOTO::VIEWS::SETTINGS::reset(GUI::Handle page) {
  if (QUESTION::taken(::BUTTON) == ::RESET) ::reset();
  const Flag settled = SESSION::VALUES::GET::settled();
  if (GUI::GET::clicked(page, ::BUTTON) && !settled) ::asked();
  GUI::set(page, ::BUTTON, GUI::Style{settled ? ::IDLE : ::REST});
}
