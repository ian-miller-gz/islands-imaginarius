// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "resize.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RESIZE::free;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot AREA = "Image", ACT = "Image size";
constexpr RAISED::Control DOOR = BAR::at("image");
constexpr RAISED::Control READING = {"photo", "foot.size"};

auto able() -> Flag { return free() != 0; }

void resized(const RAISED::Control &at) {
  RESIZE::Standing &now = RESIZE::standing();
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(free());
  now.document = free();
  now.size = picture.size;
  now.dots = Integer(picture.dots + 0.5f);
  RAISED::raise(RESIZE::NAME, at);
}

void resized() { ::resized(::DOOR); }

auto footed() -> Flag {
  FOOT::sized([] {
    if (::able()) ::resized(::READING);
  });
  return true;
}

auto keyed() -> Flag {
  if (std::string_view(RAISED::GET::standing()) == RESIZE::NAME)
    RAISED::lower();
  else if (::able())
    ::resized();
  return true;
}

auto heard(const KEYS::Chord &chord) -> Flag {
  return HEARING::offer(
    HEARING::Act{
      {.area = ::AREA, .act = ::ACT, .chord = chord}, ::keyed, true});
}

const Flag filed = MENU::offer(
                     MENU::Row{
                       .menu = "image",
                       .id = "image.size",
                       .rank = 210,
                       .act = ::resized,
                       .able = ::able,
                       .key = ::ACT}) &&
                   ::heard({.code = 'I', .control = true, .alt = true}) &&
                   ::heard({.code = 'R', .control = true, .shift = true}) &&
                   ::footed();

}  // namespace

auto PHOTO::VIEWS::RESIZE::free() -> Whole {
  const Whole front = DOCUMENTS::GET::front();
  return FRAMING::GET::working() ? 0 : front;
}
