// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "views.own.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

const Flag filed = SESSION::VALUES::offer(
  {.key = "tools.options",
   .first = "",
   .get = [](Whole) { return OWN::written(); },
   .set = [](Whole, const String &text) {
     OWN::read(text);
     return true;
   }});

}  // namespace
