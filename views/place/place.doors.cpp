// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../../palette.hpp"
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace FOLDERS = SESSION::FOLDERS;

constexpr STRING::Hot WINDOW = "file.place", LIST = "file";
constexpr STRING::Hot TABS[] = {SESSION::FILE::ENDING, ".psd"};
constexpr Whole RANK = 40;

Whole named = 0;

auto front() -> Whole { return SESSION::DOCUMENTS::GET::front(); }

auto cell(VIEWPORT::Point at) -> PICTURE::Cell {
  return {Integer(std::floor(at.x)), Integer(std::floor(at.y))};
}

auto layered(const String &path) -> Flag {
  const String folded = PHOTO::PALETTE::NAMES::folded(path);
  for (const STRING::Hot ending : ::TABS)
    if (folded.ends_with(ending)) return true;
  return false;
}

void dropped(const Vector<String> &paths, Whole region, VIEWPORT::Point at) {
  Vector<String> images;
  for (const String &path : paths)
    if (!::layered(path)) images.push_back(path);
  SPLIT::focus(region);
  SESSION::PLACE::ask(REGIONS::GET::document(region), images, ::cell(at));
  for (const String &path : paths)
    if (::layered(path)) SESSION::FILE::open(path);
}

void chosen() {
  String path;
  if (!CHOOSER::taken(::WINDOW, path) || path.empty()) return;
  FOLDERS::set(FOLDERS::OPEN, path);
  PLACE::lay(::named, {path});
}

const Flag filed = [] {
  DROPPED::place(::dropped);
  return VIEWS::offer(
           Turn{.name = ::WINDOW, .stage = TURN, .turn = ::chosen}) &&
         MENU::offer(
           {.menu = ::LIST,
            .id = ::WINDOW,
            .rank = ::RANK,
            .act = PLACE::ask,
            .able = PLACE::GET::able});
}();

}  // namespace

void PHOTO::VIEWS::PLACE::ask() {
  ::named = ::front();
  CHOOSER::raise(
    ::WINDOW,
    {.mode = CHOOSER::OPEN, .folder = FOLDERS::standing(FOLDERS::OPEN)},
    BAR::at(::LIST));
}

void PHOTO::VIEWS::PLACE::lay(Whole document, const Vector<String> &paths) {
  const auto [w, h] = SESSION::DOCUMENTS::GET::picture(document).size;
  VIEWPORT::Point at{Float(w) / 2, Float(h) / 2};
  const Whole region = SPLIT::GET::focus();
  if (PRESS::GET::shown(region) && REGIONS::GET::document(region) == document)
    at = VIEWPORTS::GET::standing(region).middle;
  SESSION::PLACE::ask(document, paths, ::cell(at));
}

auto PHOTO::VIEWS::PLACE::GET::able() -> Flag {
  return ::front() != 0 && !STEPS::GET::standing();
}
