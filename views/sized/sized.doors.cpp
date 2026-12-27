// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../views.hpp"
#include "sized.hpp"

namespace {

using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot LIST = "image", AREA = "Image", ACT = "Canvas size";
constexpr RAISED::Control DOOR = BAR::at("image");
constexpr Whole FIRST = 220;

auto front() -> Whole { return REGIONS::GET::document(SPLIT::GET::focus()); }

auto able() -> Flag { return PRESS::GET::shown(SPLIT::GET::focus()); }

void sized() {
  SIZED::stand(::front(), SIZED::GET::whole(::front()));
  RAISED::raise(SIZED::NAME, ::DOOR);
}

auto keyed() -> Flag {
  const Flag stands = std::string_view(RAISED::GET::standing()) == SIZED::NAME;
  if (stands)
    RAISED::lower();
  else if (::able())
    ::sized();
  return stands || ::able();
}

const Flag filed = MENU::offer(
                     {.menu = ::LIST,
                      .id = "sized.size",
                      .rank = ::FIRST,
                      .act = ::sized,
                      .able = ::able,
                      .key = ::ACT}) &&
                   HEARING::offer(
                     HEARING::Act{
                       {.area = ::AREA,
                        .act = ::ACT,
                        .chord = {.code = 'C', .control = true, .alt = true}},
                       ::keyed,
                       true});

}  // namespace
