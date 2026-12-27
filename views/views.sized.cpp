// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.sized.hpp"

#include <algorithm>
#include <utility>

#include "../session.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FRAME = PICTURE::FRAME;

struct Standing {
  Whole document = 0;
  FRAME::Frame frame, from;
  FRAME::Place place;
};
Standing standing;

void refitted(const DOCUMENTS::Told &told) {
  if (told.edit.before.size != told.edit.after.size)
    VIEWPORTS::fit(told.document);
  if (::standing.document == told.document)
    SIZED::stand(
      told.document, FRAME::whole(DOCUMENTS::GET::picture(told.document)));
}

void told(const DOCUMENTS::Told &told) {
  const auto &[kind, before, after, corner, act] = told.edit;
  if (kind != PICTURE::FRAMED) return;
  if (!FRAME::cut(told.edit)) return ::refitted(told);
  const Flag back = told.way == DOCUMENTS::UNDONE;
  const Float sign = back ? 1.0f : -1.0f;
  VIEWPORTS::shift(
    told.document, {sign * Float(corner.x), sign * Float(corner.y)},
    back ? after.size : before.size);
  if (::standing.document == told.document)
    SIZED::stand(told.document, FRAME::whole(back ? before : after));
}

void closed(Whole document) {
  if (::standing.document == document) ::standing = {};
}

const Flag filed =
  DOCUMENTS::offer({.name = "sized", .told = ::told, .closed = ::closed});

auto held(Integer side) -> Whole {
  return Whole(std::clamp<Integer>(side, 1, FRAME::MOST));
}

}  // namespace

void PHOTO::VIEWS::SIZED::stand(Whole document, const Frame &frame) {
  const Place place =
    ::standing.document == document ? ::standing.place : Place{};
  ::standing = {document, frame, frame, place};
}

void PHOTO::VIEWS::SIZED::size(Integer w, Integer h) {
  ::standing.frame =
    FRAME::placed(::standing.from, ::held(w), ::held(h), ::standing.place);
}

void PHOTO::VIEWS::SIZED::place(Place place) {
  auto &[document, frame, from, chosen] = ::standing;
  chosen = place;
  from = GET::whole(document);
  frame = FRAME::placed(from, frame.w, frame.h, place);
}

auto PHOTO::VIEWS::SIZED::drop() -> Flag {
  return std::exchange(::standing, {}).document != 0;
}

auto PHOTO::VIEWS::SIZED::GET::document() -> Whole {
  return ::standing.document;
}

auto PHOTO::VIEWS::SIZED::GET::stands(Whole document) -> Flag {
  return document != 0 && ::standing.document == document;
}

auto PHOTO::VIEWS::SIZED::GET::frame() -> const Frame & {
  return ::standing.frame;
}

auto PHOTO::VIEWS::SIZED::GET::place() -> Place { return ::standing.place; }

auto PHOTO::VIEWS::SIZED::GET::whole(Whole document) -> Frame {
  return FRAME::whole(DOCUMENTS::GET::picture(document));
}
