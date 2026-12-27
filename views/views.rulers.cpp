// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.rulers.hpp"

#include "../cartridge.hpp"
#include "../session.hpp"
#include "views.frame.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Guide;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace VALUES = SESSION::VALUES;

constexpr STRING::Hot NAME = "guides";
constexpr Whole CLEARED = 0;

Flag ruled = false, guided = true, extra = true;

struct Hint {
  Whole document = 0, besides = NONE;
  Guide guide;
};
Hint hinted;

const Flag filed =
  VALUES::offer(
    VALUES::flagged<RULERS::GET::shown, RULERS::show>("rulers", false)) &&
  VALUES::offer(
    VALUES::flagged<RULERS::GET::guiding, [](Flag on) { ::guided = on; }>(
      "guides", true)) &&
  VIEWS::offer(
    Turn{
      .name = ::NAME,
      .stage = TURN,
      .rank = ::CLEARED,
      .turn = [] { ::hinted = {}; }});

}  // namespace

void PHOTO::VIEWS::RULERS::show(Flag on) { ::ruled = on; }

void PHOTO::VIEWS::RULERS::guide(Flag on) {
  ::guided = on;
  if (on) ::extra = true;
}

void PHOTO::VIEWS::RULERS::extras(Flag on) { ::extra = on; }

void PHOTO::VIEWS::RULERS::hint(
  Whole document, const Guide &guide, Whole besides) {
  ::hinted = {document, besides, guide};
}

auto PHOTO::VIEWS::RULERS::GET::shown() -> Flag { return ::ruled; }

auto PHOTO::VIEWS::RULERS::GET::extras() -> Flag { return ::extra; }

auto PHOTO::VIEWS::RULERS::GET::guides() -> Flag { return ::guided && ::extra; }

auto PHOTO::VIEWS::RULERS::GET::guiding() -> Flag { return ::guided; }

auto PHOTO::VIEWS::RULERS::GET::drawn(Whole document) -> Vector<Guide> {
  const Flag pulled = ::hinted.document == document;
  Vector<Guide> made;
  if (guides()) made = DOCUMENTS::GET::picture(document).guides;
  if (!pulled) return made;
  if (::hinted.besides < made.size())
    made.erase(made.begin() + std::ptrdiff_t(::hinted.besides));
  made.push_back(::hinted.guide);
  return made;
}
