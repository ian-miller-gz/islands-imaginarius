// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../composite.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "piece";

auto yes(Flag so) -> STRING::Hot { return so ? "yes" : "no"; }

auto lying(Whole document) -> String {
  const auto piece = DOCUMENTS::GET::picture(document).piece;
  String said = "none";
  if (piece) {
    const auto [w, h] = PICTURE::PIECE::size(*piece);
    const auto [x, y] = PICTURE::PIECE::corner(*piece);
    said = std::format("{}x{} at {},{}", w, h, x, y);
  }
  if (!POSED::GET::standing()) return said;
  const auto [x, y] = POSED::GET::by();
  return std::format("{} by {},{}", said, x, y);
}

auto working(Whole document) -> Flag {
  return POSED::GET::standing() || !PIECE::GET::idle(document);
}

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const auto &[document, origin, picture, history] =
    DOCUMENTS::GET::document(front);
  session.print(
    std::format(
      "piece {} edits {} digest {:08x} shown {:08x} working {}", ::lying(front),
      history.count, PICTURE::digest(picture),
      COMPOSITE::digest(SURFACE::GET::shown(front)), ::yes(::working(front))));
}

void worked(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  session.print(
    std::format(
      "piece work {} {}", ::working(front) ? "stands" : "rests",
      ::lying(front)));
}

void late(SHELL::Session &session) {
  session.print(std::format("piece late {}", SURFACE::GET::behind()));
}

const Flag filed =
  COMMANDS::offer({::NAME, "", "Prints how the piece lies", ::told}) &&
  COMMANDS::offer({::NAME, "work", "The same without a digest", ::worked}) &&
  COMMANDS::offer(
    {::NAME, "late", "Prints how many steps its pixels were behind", ::late});

}  // namespace
