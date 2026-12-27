// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../text.hpp"
#include "../../views.hpp"
#include "../views.selection.layer.hpp"
#include "saved.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SELECT = "select", LOAD = "select.saved";
constexpr STRING::Hot DELETE = "select.delete", EMPTY = "saved.none";
constexpr Whole FIRST = 10, MASK = 110, KEEP = 410;
constexpr Float WIDEST = 280.0f, SIZE = 14.0f;

auto front() -> Whole { return DOCUMENTS::GET::front(); }

auto picture() -> const PICTURE::Picture & {
  return DOCUMENTS::GET::picture(::front());
}

auto idle() -> Flag { return ::front() != 0 && !STEPS::GET::standing(); }

auto named() -> Vector<MENU::Item> {
  Vector<MENU::Item> items;
  if (::front() != 0)
    for (const PICTURE::Saved &one : ::picture().saved)
      items.push_back(
        {.text = ROOM::cut(one.name, ::SIZE, ::WIDEST), .able = ::idle()});
  if (items.empty())
    items.push_back({.text = PHOTO::TEXT::get(::EMPTY), .able = false});
  return items;
}

auto join() -> TOOLS::SELECT::Join {
  return SELECTION::GET::picks() ? SELECTION::GET::join() : TOOLS::SELECT::NEW;
}

void masked() {
  SELECTION::load(
    ::front(), ::picture().aimed, SELECTION::MASK, ::join());
}

auto veiled() -> Flag {
  return ::idle() && PICTURE::layer(::picture(), ::picture().aimed).mask;
}

const Flag filed =
  MENU::offer(
    MENU::Row{
      .menu = ::SELECT,
      .id = "select.save",
      .rank = ::KEEP,
      .act = [] { SAVED::save(::front()); },
      .able = [] { return ::idle() && ::picture().selection; }}) &&
  MENU::offer(
    MENU::Run{
      .menu = ::LOAD,
      .rank = ::FIRST,
      .items = ::named,
      .take = [](Whole item) { SAVED::load(::front(), item, ::join()); }}) &&
  MENU::offer(
    MENU::Row{
      .menu = ::LOAD,
      .id = "saved.mask",
      .rank = ::MASK,
      .act = ::masked,
      .able = ::veiled}) &&
  MENU::offer(
    MENU::Run{
      .menu = ::DELETE, .rank = ::FIRST, .items = ::named, .take = [](Whole item) {
        SAVED::remove(::front(), item);
      }});

}  // namespace
