// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "../../views.hpp"
#include "form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Act;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot AREA = "Image";
constexpr Char LEVELS[] = "levels", CURVES[] = "curves";
constexpr Char TONE[] = "auto.tone", CAST[] = "auto.colour";
constexpr Char CONTRAST[] = "auto.contrast", GREY[] = "grey";
constexpr Char HUE[] = "hue", BALANCE[] = "balance";
constexpr Char INVERT[] = "invert", DESATURATE[] = "desaturate";

template <const Char *RECIPE>
auto laid() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (front != 0) static_cast<void>(ADJUST::lay(front, RECIPE));
  return front != 0;
}

template <const Char *NAMED>
auto raised() -> Flag {
  if (DOCUMENTS::GET::front() == 0 || FORM::found(NAMED) == nullptr)
    return false;
  FORM::raise(NAMED);
  return true;
}

auto row(STRING::Hot act, Char letter, Flag shift, Flag alt = false)
  -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {
      .code = Whole(letter), .control = true, .shift = shift, .alt = alt}};
}

const Act ACTS[] = {
  {::row("Levels", 'L', false), ::raised<::LEVELS>, true},
  {::row("Curves", 'M', false), ::raised<::CURVES>, true},
  {::row("Hue/Saturation", 'U', false), ::raised<::HUE>, true},
  {::row("Colour balance", 'B', false), ::raised<::BALANCE>, true},
  {::row("Auto tone", 'L', true), ::raised<::TONE>, true},
  {::row("Auto contrast", 'L', true, true), ::raised<::CONTRAST>, true},
  {::row("Black & white", 'B', true, true), ::raised<::GREY>, true},
  {::row("Auto colour", 'B', true), ::raised<::CAST>, true},
  {::row("Invert", 'I', false), ::laid<::INVERT>, true},
  {::row("Desaturate", 'U', true), ::laid<::DESATURATE>, true}};

const Flag filed = std::ranges::all_of(
  ::ACTS, [](const Act &act) { return HEARING::offer(act); });

}  // namespace
