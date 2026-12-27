// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cctype>

#include "../../text.hpp"
#include "strip.hpp"

using namespace PHOTO;
using namespace PHOTO::VIEWS;

auto PHOTO::VIEWS::STRIP::hint(const ROSTER::Tool &tool, Flag more) -> String {
  const String id = String("tool.") + tool.name;
  if (!PHOTO::TEXT::stated(id + ".hint")) return {};
  String does = VIEWS::TEXT::told(id + ".hint", HEARING::spelled(tool.key));
  does.front() = Char(std::tolower(does.front()));
  if (more) does.insert(std::min(does.rfind(" ("), does.size()), ". " + PHOTO::TEXT::get("strip.more"));
  return PHOTO::TEXT::get(id) + ": " + does;
}
