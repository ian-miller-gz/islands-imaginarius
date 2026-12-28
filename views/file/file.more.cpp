// SPDX-License-Identifier: AGPL-3.0-or-later
#include "file.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace REVERT = SESSION::REVERT;

constexpr Whole EVERY = 120, BACK = 230, TWICE = 410;

auto front() -> Whole { return DOCUMENTS::GET::front(); }

auto opened() -> Flag { return ::front() != 0; }

auto able() -> Flag {
  return REVERT::GET::able(::front()) && !STEPS::GET::standing();
}

constexpr STRING::Hot ALL = "Close all";

auto closed() -> Flag {
  if (::opened()) LEAVING::close(DOCUMENTS::GET::all());
  return ::opened();
}

const KEYS::Row CLOSING = {
  .area = "File",
  .act = ::ALL,
  .chord = {.code = 'W', .control = true, .alt = true}};

const Flag filed =
  HEARING::offer(HEARING::Act{::CLOSING, ::closed}) &&
  VIEWS::offer(
    Turn{.name = "file.revert", .stage = HEAD, .turn = REVERT::turn}) &&
  MENU::offer(
    MENU::Row{
      .menu = FILING::NAME,
      .id = "file.close.all",
      .rank = ::EVERY,
      .act = [] { static_cast<void>(::closed()); },
      .able = ::opened,
      .key = ::ALL}) &&
  MENU::offer(
    MENU::Row{
      .menu = FILING::NAME,
      .id = "file.revert",
      .rank = ::BACK,
      .act = [] { REVERT::ask(::front()); },
      .able = ::able}) &&
  MENU::offer(
    MENU::Row{
      .menu = "image",
      .id = "image.duplicate",
      .rank = ::TWICE,
      .act = [] { FILES::twin(::front()); },
      .able = ::opened});

}  // namespace
