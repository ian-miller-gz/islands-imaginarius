// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot AREA = "View", MENU_OF = "view";
constexpr STRING::Hot IN = "Zoom in", OUT = "Zoom out", FIT = "Fit on screen";
constexpr STRING::Hot ACTUAL = "100 %";
constexpr Float DOUBLE = 2.0f;

template <Integer TURNS>
auto stepped() -> Flag {
  return ZOOM::step(TURNS);
}

auto actual() -> Flag { return ZOOM::to(1.0f); }

template <auto ACT>
void acted() {
  static_cast<void>(ACT());
}

auto row(STRING::Hot act, Char sign, Flag control = false) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(sign), .control = control},
    .repeats = act == ::IN || act == ::OUT,
    .view = PRESS::VIEW};
}

const HEARING::Act KEYED[] = {
  {::row(::IN, '=', true), ::stepped<1>},
  {::row(::IN, '+'), ::stepped<1>},
  {::row(::IN, '='), ::stepped<1>},
  {::row(::OUT, '-', true), ::stepped<-1>},
  {::row(::OUT, '-'), ::stepped<-1>},
  {::row(::FIT, '0', true), ZOOM::fit},
  {::row(::ACTUAL, '1', true), ::actual}};

struct Entry {
  STRING::Hot id = "";
  void (*act)() = nullptr;
  STRING::Hot key = "";
};
constexpr Entry ENTRIES[] = {
  {"view.in", ::acted<::stepped<1>>, ::IN},
  {"view.out", ::acted<::stepped<-1>>, ::OUT},
  {"view.fit", ::acted<ZOOM::fit>, ::FIT},
  {"view.fill", ::acted<ZOOM::fill>},
  {"view.actual", ::acted<::actual>, ::ACTUAL},
  {"view.double", ::acted<[] { return ZOOM::to(::DOUBLE); }>}};

auto listed() -> Flag {
  Whole rank = 0;
  return std::ranges::all_of(::ENTRIES, [&](const Entry &one) {
    return MENU::offer(
      {.menu = ::MENU_OF,
       .id = one.id,
       .rank = rank += 10,
       .act = one.act,
       .able = ZOOM::GET::able,
       .key = one.key});
  });
}

const Flag filed =
  std::ranges::all_of(
    ::KEYED, [](const HEARING::Act &act) { return HEARING::offer(act); }) &&
  ::listed();

}  // namespace
