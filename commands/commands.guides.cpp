// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../align.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Guide;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot TOLD = "guides x|y <place>", ACT = "act.guide";
constexpr Whole SIDED = 3;

void told(SHELL::Session &session) {
  String said = "guides";
  for (const auto &[upright, at] :
       DOCUMENTS::GET::picture(DOCUMENTS::GET::front()).guides)
    said += std::format(" {}{:g}", upright ? "x" : "y", at);
  session.print(said);
}

template <Flag UPRIGHT>
void added(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (session.arguments.size() != ::SIDED || !DOCUMENTS::ready(front))
    return COMMANDS::refused(session, ::TOLD);
  const PICTURE::Picture &before = DOCUMENTS::GET::picture(front);
  PICTURE::Picture after = before;
  after.guides.push_back(
    {UPRIGHT, Float(STRING::number<Integer>(session.arguments.back()))});
  static_cast<void>(DOCUMENTS::apply(
    front, PICTURE::edit(PICTURE::NOTED, before, std::move(after), ::ACT)));
}

void boxed(SHELL::Session &session) {
  const PICTURE::Picture &picture =
    DOCUMENTS::GET::picture(DOCUMENTS::GET::front());
  const Vector<ALIGN::Box> boxes = ALIGN::boxes(
    picture, PICTURE::TREE::chosen(picture), [](const PICTURE::Layer &layer) {
      return ALIGN::box(layer, WORK::alone());
    });
  for (const auto &[layer, window, held] : boxes)
    session.print(
      std::format(
        "layer {} box {} {} {} {}", layer, window.from.x, window.from.y,
        window.to.x, window.to.y));
}

void grids(SHELL::Session &session) {
  for (Whole region = 0; region < VIEWS::SPLIT::REGIONS; ++region) {
    if (!VIEWS::PRESS::GET::shown(region)) continue;
    const auto [pixels, cells] = VIEWS::GRID::GET::drawn(region);
    session.print(
      std::format("region {} pixels {} cells {}", region, pixels, cells));
  }
}

const Flag filed =
  COMMANDS::offer({"guides", "", "Prints the guides of the picture", ::told}) &&
  COMMANDS::offer({"guides", "x", ::TOLD, ::added<true>}) &&
  COMMANDS::offer({"guides", "y", ::TOLD, ::added<false>}) &&
  COMMANDS::offer(
    {"layer", "boxes", "Prints what the picked layers draw", ::boxed}) &&
  COMMANDS::offer({"grid", "", "Prints which grids are drawn", ::grids});

}  // namespace
