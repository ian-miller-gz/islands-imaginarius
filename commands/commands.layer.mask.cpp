// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>

#include "commands.layer.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr STRING::Hot TOLD =
  "layer mask <all | none | selection | rest | off | apply>";
constexpr STRING::Hot REST_OF = "rest", APPLY = "apply";
constexpr STRING::Hot ALL = "all", NONE = "none", OFF = "off";
constexpr STRING::Hot CHOSEN = "selection";
constexpr Whole VALUE = 2, ALL_TILES = TILES;

auto even(Size size, Channel value) -> Selection {
  return std::make_shared<const Cover>(Cover{size, value, nullptr});
}

auto known(const String &word) -> Flag {
  for (const STRING::Hot one : {"", ALL, NONE, OFF, CHOSEN, REST_OF, APPLY})
    if (word == one) return true;
  return false;
}

auto applied(const Picture &picture) -> Edit {
  STACK::Applied work{picture, picture.aimed};
  while (!STACK::turn(work, ALL_TILES)) {
  }
  return STACK::done(work);
}

void masked(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const String word = said.size() > ::VALUE ? said[::VALUE] : "";
  if (!::known(word)) return COMMANDS::refused(session, ::TOLD);
  COMMANDS::applied(session, [&word](const Picture &picture) {
    if (word == ::APPLY) return ::applied(picture);
    if (word == ::CHOSEN || word == ::REST_OF)
      return STACK::veiled(
        picture, picture.aimed, word == ::CHOSEN ? STACK::CHOSEN : STACK::REST);
    Selection mask = picture.selection;
    if (word == ::ALL || (word.empty() && !mask))
      mask = ::even(picture.size, PALETTE::WHOLE);
    if (word == ::NONE) mask = ::even(picture.size, 0);
    if (word == ::OFF) mask = nullptr;
    return STACK::masked(picture, picture.aimed, mask);
  });
}

const Flag filed = COMMANDS::offer({"layer", "mask", ::TOLD, ::masked});

}  // namespace
