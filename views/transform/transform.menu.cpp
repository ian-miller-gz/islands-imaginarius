// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "transform.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TOOLS::HANDLES::Mode;
namespace HANDS = TOOLS::HANDLES;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot EDIT = "edit", LIST = "edit.transform";
constexpr STRING::Hot FREE = "Free transform", AGAIN = "Transform again";

auto front() -> Whole { return DOCUMENTS::GET::front(); }

auto able() -> Flag {
  if (front() == 0) return false;
  return TRANSFORM::GET::standing(front()) || !STEPS::GET::standing();
}

auto repeats() -> Flag { return able() && TRANSFORM::GET::again(); }

template <Mode MODE>
void raised() {
  TRANSFORM::raise(front(), MODE);
}

template <Integer DEGREES>
void turned() {
  constexpr STRING::Hot ACT = DEGREES == 90    ? "act.turn.right"
                              : DEGREES == -90 ? "act.turn.left"
                                               : "act.turn.half";
  TRANSFORM::once(front(), RESAMPLE::turn(DEGREES), ACT);
}

template <Flag DOWN>
void flipped() {
  TRANSFORM::once(
    front(), RESAMPLE::scale(DOWN ? 1 : -1, DOWN ? -1 : 1),
    DOWN ? "act.flip.down" : "act.flip.across");
}

void repeated() { TRANSFORM::again(front()); }

template <auto (*ABLE)()->Flag, void (*ACT)()>
auto struck() -> Flag {
  if (!ABLE()) return false;
  ACT();
  return true;
}

const MENU::Row ROWS[] = {
  {::EDIT, "edit.free", 310, ::raised<HANDS::FREE>, ::able, nullptr, ::FREE},
  {::LIST, "act.again", 10, ::repeated, ::repeats, nullptr, ::AGAIN},
  {::LIST, "transform.scale", 110, ::raised<HANDS::SCALE>, ::able},
  {::LIST, "transform.rotate", 120, ::raised<HANDS::ROTATE>, ::able},
  {::LIST, "transform.slant", 130, ::raised<HANDS::SKEW>, ::able},
  {::LIST, "transform.distort", 140, ::raised<HANDS::DISTORT>, ::able},
  {::LIST, "transform.perspective", 150, ::raised<HANDS::PERSPECTIVE>, ::able},
  {::LIST, "act.turn.half", 210, ::turned<180>, ::able},
  {::LIST, "act.turn.right", 220, ::turned<90>, ::able},
  {::LIST, "act.turn.left", 230, ::turned<-90>, ::able},
  {::LIST, "act.flip.across", 310, ::flipped<false>, ::able},
  {::LIST, "act.flip.down", 320, ::flipped<true>, ::able}};

const Flag filed =
  std::ranges::all_of(
    ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); }) &&
  HEARING::offer(
    HEARING::Act{
      {.area = "Edit", .act = ::FREE, .chord = {.code = 'T', .control = true}},
      ::struck<::able, ::raised<HANDS::FREE>>,
      false,
      true}) &&
  HEARING::offer(
    HEARING::Act{
      {.area = "Edit",
       .act = ::AGAIN,
       .chord = {.code = 'T', .control = true, .shift = true}},
      ::struck<::repeats, ::repeated>,
      false,
      true});

}  // namespace
