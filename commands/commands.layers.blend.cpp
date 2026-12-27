// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../composite.hpp"
#include "../session.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot BLENDED = "layer blend <name>";
constexpr Whole COUNT = 3, VALUE = 2;

void blended(SHELL::Session &session) {
  if (session.arguments.size() != ::COUNT)
    return COMMANDS::refused(session, ::BLENDED);
  const auto &modes = COMPOSITE::modes();
  const auto found = std::ranges::find(
    modes, "blend." + session.arguments[::VALUE],
    [](const COMPOSITE::Mode &one) { return String(one.name); });
  if (found == modes.end()) return COMMANDS::refused(session, ::BLENDED);
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  if (!DOCUMENTS::ready(front))
    return COMMANDS::refused(session, "a piece is landing");
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  PICTURE::Facts facts = PICTURE::layer(picture, picture.aimed).facts;
  facts.blend = PICTURE::Blend(found - modes.begin());
  static_cast<void>(DOCUMENTS::apply(
    front,
    PICTURE::STACK::changed(picture, {{picture.aimed, std::move(facts)}})));
}

const Flag offered = COMMANDS::offer({"layer", "blend", ::BLENDED, ::blended});

}  // namespace
