// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../../sample.hpp"
#include "../../text.hpp"
#include "../../type.hpp"
#include "../../work.hpp"
#include "start.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace SAVES = WORK::SAVES;

constexpr Whole RANK = 110;
constexpr STRING::Hot NOTE = "note.sample";

Flag making = false;

auto names() -> SAMPLE::Names {
  const auto named = [](STRING::Hot id) { return PHOTO::TEXT::get(id); };
  return {
    named("sample.sky"),     named("sample.sun"),   named("sample.hills"),
    named("sample.lake"),    named("sample.trees"), named("sample.curves"),
    named("sample.hue"),     named("sample.frame"), named("sample.glow"),
    named("sample.heading"), named("sample.words")};
}

void landed(PICTURE::Picture picture) {
  ::making = false;
  FOOT::lower(FOOT::WORKING);
  static_cast<void>(SESSION::DOCUMENTS::open(
    std::move(picture), {.name = PHOTO::TEXT::get("sample.title")}));
}

const Flag filed = MENU::offer(
  MENU::Row{
    .menu = "help",
    .id = "help.sample",
    .rank = ::RANK,
    .act = START::sample,
    .able = [] { return !::making; }});

}  // namespace

void PHOTO::VIEWS::START::sample() {
  if (std::exchange(::making, true)) return;
  FOOT::note(FOOT::WORKING, ::NOTE);
  const auto picture = std::make_shared<PICTURE::Picture>();
  SAVES::ask(
    {.turn =
       [picture, names = ::names()] {
         *picture = SAMPLE::picture(
           names, SAMPLE::face(FONTS::folders()), SAMPLE::SIZE, SAVES::share);
         return true;
       },
     .land = [picture] { ::landed(std::move(*picture)); },
     .drop = nullptr,
     .spare = true});
}

auto PHOTO::VIEWS::START::GET::making() -> Flag { return ::making; }
