// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../composite.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace JOINING = COMPOSITE::JOIN;
namespace JOIN = VIEWS::JOIN;

constexpr STRING::Hot NAME = "joined";

auto said(Flag flag) -> STRING::Hot { return flag ? "yes" : "no"; }

auto idle() -> Flag { return VIEWS::PIECE::GET::idle(DOCUMENTS::GET::front()); }

auto held() -> String {
  const TOOLS::CLIP::Clip &clip = SESSION::CLIPBOARD::GET::clip();
  if (!SESSION::CLIPBOARD::GET::held()) return "nothing";
  return std::format(
    "{}x{} {}", clip.size.w, clip.size.h, clip.whole ? "whole" : "part");
}

void told(SHELL::Session &session) {
  const auto &[layers, altered, frames, seconds] = JOIN::GET::told();
  session.print(
    std::format(
      "joined {} altered {} working {} clip held {}", layers, ::said(altered),
      ::said(!::idle()), ::held()));
}

void worked(SHELL::Session &session) {
  const auto &[layers, altered, frames, seconds] = JOIN::GET::told();
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const auto &[id, origin, picture, history] = DOCUMENTS::GET::document(front);
  session.print(
    std::format(
      "joined work {} stack {} aimed {} edits {} frames {} seconds {:.4f}",
      ::idle() ? "rests" : "stands", picture.layers.size(),
      PICTURE::layer(picture, picture.aimed).facts.name, history.count, frames,
      seconds));
}

void joined(SHELL::Session &session, const JOINING::Answer &answer) {
  const Whole front = DOCUMENTS::GET::front();
  if (!DOCUMENTS::ready(front))
    return COMMANDS::refused(session, "a piece is landing");
  if (answer.layers.empty())
    return COMMANDS::refused(session, "nothing to join");
  if (!JOIN::begin(front, answer))
    COMMANDS::refused(session, "the picture is not free");
}

using Asked = auto (*)(const PICTURE::Picture &) -> JOINING::Answer;

template <Asked ASKED>
void asked(SHELL::Session &session) {
  ::joined(session, ASKED(DOCUMENTS::GET::picture(DOCUMENTS::GET::front())));
}

const Flag filed =
  COMMANDS::offer({::NAME, "", "Prints the last join and the clip", ::told}) &&
  COMMANDS::offer({::NAME, "work", "Prints what the join took", ::worked}) &&
  COMMANDS::offer(
    {::NAME, "down", "Merges the picked layers, or the aimed one down",
     ::asked<JOINING::merged>}) &&
  COMMANDS::offer(
    {::NAME, "visible", "Merges what is shown", ::asked<JOINING::visible>}) &&
  COMMANDS::offer(
    {::NAME, "stamp", "Adds a layer of what is shown",
     ::asked<JOINING::stamped>}) &&
  COMMANDS::offer(
    {::NAME, "flat", "Flattens the picture on white", ::asked<JOINING::flat>});

}  // namespace
