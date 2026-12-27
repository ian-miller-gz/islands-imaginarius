// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../recipe.hpp"
#include "../session.hpp"
#include "../text.hpp"
#include "commands.layer.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "layer", ADJUSTED = "layer adjust <recipe>";
constexpr STRING::Hot FACED = "layer face <body | mask | quick>";
constexpr STRING::Hot FACES[] = {"body", "mask", "quick"};
constexpr Whole COUNT = 3, VALUE = 2;

void adjusted(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::COUNT || !RECIPE::row(said[::VALUE]))
    return COMMANDS::refused(session, ::ADJUSTED);
  COMMANDS::applied(session, [&](const Picture &picture) {
    return STACK::made(
      picture, ADJUSTMENT, RECIPE::made(said[::VALUE], {}),
      TEXT::get(said[::VALUE] + ".title"));
  });
}

void grouped(SHELL::Session &session) {
  COMMANDS::applied(session, [](const Picture &picture) {
    return STACK::grouped(picture, TREE::chosen(picture));
  });
}

void faced(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const auto *found =
    said.size() == ::COUNT
      ? std::ranges::find(
          ::FACES, said[::VALUE], [](STRING::Hot one) { return String(one); })
      : std::end(::FACES);
  const Whole front = DOCUMENTS::GET::front();
  if (found == std::end(::FACES) || front == 0)
    return COMMANDS::refused(session, ::FACED);
  const Picture &picture = DOCUMENTS::GET::picture(front);
  DOCUMENTS::choose(
    front, picture.aimed, picture.chosen, Face(found - std::begin(::FACES)));
}

const Flag filed =
  COMMANDS::offer({::NAME, "adjust", ::ADJUSTED, ::adjusted}) &&
  COMMANDS::offer({::NAME, "group", "Groups the chosen layers", ::grouped}) &&
  COMMANDS::offer({::NAME, "face", ::FACED, ::faced});

}  // namespace
