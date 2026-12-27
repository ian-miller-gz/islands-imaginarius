// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "../session.hpp"
#include "commands.layer.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "layer", CLIPPED = "layer clip <on | off>";
constexpr STRING::Hot INTO = "layer into <row of a group>";
constexpr STRING::Hot CHOSEN = "layer choose <row>...";
constexpr STRING::Hot REMOVED = "layer remove [group]";
constexpr STRING::Hot ARRANGED =
  "layer arrange <front | forward | backward | back>";
constexpr STRING::Hot WAYS[] = {"front", "forward", "backward", "back"};
constexpr Whole VALUE = 2;

auto said(SHELL::Session &session) -> String {
  const Vector<String> &words = session.arguments;
  return words.size() > ::VALUE ? words[::VALUE] : "";
}

void clipped(SHELL::Session &session) {
  const String state = ::said(session);
  if (state != "on" && state != "off")
    return COMMANDS::refused(session, ::CLIPPED);
  COMMANDS::applied(session, [&](const Picture &picture) {
    return STACK::clipped(picture, TREE::chosen(picture), state == "on");
  });
}

void entered(SHELL::Session &session) {
  COMMANDS::applied(session, [&](const Picture &picture) {
    const auto rows = COMMANDS::rows(picture, session.arguments, ::VALUE);
    return STACK::into(
      picture, TREE::chosen(picture), rows.empty() ? 0 : rows.front());
  });
}

void chosen(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const Picture &picture = DOCUMENTS::GET::picture(front);
  const auto rows = COMMANDS::rows(picture, session.arguments, ::VALUE);
  if (rows.empty()) return COMMANDS::refused(session, ::CHOSEN);
  DOCUMENTS::choose(front, rows.front(), rows, BODY);
}

void arranged(SHELL::Session &session) {
  const auto *found = std::ranges::find(
    ::WAYS, ::said(session), [](STRING::Hot one) { return String(one); });
  if (found == std::end(::WAYS)) return COMMANDS::refused(session, ::ARRANGED);
  const auto way = STACK::Way(found - std::begin(::WAYS));
  COMMANDS::applied(session, [way](const Picture &picture) {
    return STACK::arranged(picture, TREE::chosen(picture), way);
  });
}

void removed(SHELL::Session &session) {
  const Flag members = ::said(session) != "group";
  COMMANDS::applied(session, [members](const Picture &picture) {
    return STACK::removed(picture, TREE::chosen(picture), members);
  });
}

void ungrouped(SHELL::Session &session) {
  COMMANDS::applied(session, [](const Picture &picture) {
    return STACK::ungrouped(picture, picture.aimed);
  });
}

void doubled(SHELL::Session &session) {
  COMMANDS::applied(session, [](const Picture &picture) {
    return STACK::twins(picture, TREE::chosen(picture));
  });
}

const Flag filed =
  COMMANDS::offer({::NAME, "clip", ::CLIPPED, ::clipped}) &&
  COMMANDS::offer({::NAME, "into", ::INTO, ::entered}) &&
  COMMANDS::offer({::NAME, "choose", ::CHOSEN, ::chosen}) &&
  COMMANDS::offer({::NAME, "arrange", ::ARRANGED, ::arranged}) &&
  COMMANDS::offer({::NAME, "remove", ::REMOVED, ::removed}) &&
  COMMANDS::offer({::NAME, "ungroup", "Ungroups the group", ::ungrouped}) &&
  COMMANDS::offer({::NAME, "twin", "Doubles the chosen layers", ::doubled});

}  // namespace
