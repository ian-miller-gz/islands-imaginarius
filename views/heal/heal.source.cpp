// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "heal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SOURCE::Chosen;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "source", WANTED = "note.source";

Chosen chosen;
Whole changes = 0;

auto apart(VIEWPORT::Point from, VIEWPORT::Point to) -> PICTURE::Cell {
  const PICTURE::Cell here = VIEWPORT::cell(from), there = VIEWPORT::cell(to);
  return {there.x - here.x, there.y - here.y};
}

auto begun(Whole document, VIEWPORT::Point at, Flag aligned) -> PICTURE::Cell {
  const Flag kept = ::chosen.by && ::chosen.onto == document;
  return kept && aligned ? *::chosen.by : ::apart(at, ::chosen.at);
}

void told(const DOCUMENTS::Told &told) {
  ++::changes;
  if (told.edit.kind != PICTURE::FRAMED) return;
  const Flag read = told.document == ::chosen.document;
  if (read != (told.document == ::chosen.onto)) ::chosen.by.reset();
  if (!read) return;
  const Float sign = told.way == DOCUMENTS::UNDONE ? 1.0f : -1.0f;
  ::chosen.at.x += sign * Float(told.edit.corner.x);
  ::chosen.at.y += sign * Float(told.edit.corner.y);
}

void closed(Whole document) {
  ++::changes;
  if (document == ::chosen.document) ::chosen = {};
}

const Flag filed =
  PRESS::offer(
    {.name = ::NAME,
     .rank = PRESS::PICK,
     .wants =
       [](const PRESS::Pull &pull) { return pull.alt && HEAL::sourced(); },
     .turn =
       [](const PRESS::Pull &pull) {
         SOURCE::choose(pull.document, pull.to);
       }}) &&
  DOCUMENTS::offer(
    {.name = ::NAME,
     .told = ::told,
     .aimed = [](Whole) { ++::changes; },
     .closed = ::closed});

}  // namespace

void PHOTO::VIEWS::SOURCE::choose(Whole document, VIEWPORT::Point at) {
  ::chosen = {.document = document, .at = at};
}

auto PHOTO::VIEWS::SOURCE::from(
  const STROKE::Press &press, TOOLS::CLONE::Sample sample, Flag aligned)
  -> std::optional<TOOLS::CLONE::From> {
  if (::chosen.document == 0) {
    FOOT::note(FOOT::TOLD, ::WANTED);
    return std::nullopt;
  }
  ::chosen.by = ::begun(press.document, press.at, aligned);
  ::chosen.onto = press.document;
  PICTURE::Picture picture = press.picture;
  if (::chosen.document != press.document) {
    picture = DOCUMENTS::GET::picture(::chosen.document);
    picture.face = PICTURE::BODY;
  }
  const PICTURE::Size size = picture.size;
  return TOOLS::CLONE::From{
    TOOLS::CLONE::reader(std::move(picture), sample), size, *::chosen.by};
}

auto PHOTO::VIEWS::SOURCE::GET::chosen() -> const Chosen & { return ::chosen; }

auto PHOTO::VIEWS::SOURCE::GET::by(
  Whole document, VIEWPORT::Point at, Flag aligned) -> PICTURE::Cell {
  return ::begun(document, at, aligned || STROKE::GET::standing());
}

auto PHOTO::VIEWS::SOURCE::GET::generation() -> Whole { return ::changes; }
