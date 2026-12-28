// SPDX-License-Identifier: AGPL-3.0-or-later
#include "file.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot AREA = "File";

auto front() -> Whole { return SESSION::DOCUMENTS::GET::front(); }

struct Door {
  STRING::Hot id = "", act = "";
  Whole rank = 0;
  Whole code = 0;
  Flag shift = false;
  void (*pressed)() = nullptr;
  Flag pictured = true;
};
constexpr Door DOORS[] = {
  {"file.open", "Open", 20, 'O', false, FILING::open, false},
  {"file.save", "Save", 210, 'S', false, [] { FILING::save(::front()); }},
  {"file.save.as", "Save as", 220, 'S', true, [] { FILING::ask(::front()); }},
  {"file.export", "Export", 310, 'W', true,
   [] {
     TRANSFORM::settle();
     LIQUIFY::settle();
     RAISED::raise("export", {"photo", "door.export"});
   }},
  {"file.close", "Close", 110, 'W', false, [] { LEAVING::close(::front()); }},
  {"file.quit", "Quit", 510, 'Q', false, LEAVING::quit, false}};

template <Whole AT>
auto struck() -> Flag {
  if (::DOORS[AT].pictured && ::front() == 0) return false;
  ::DOORS[AT].pressed();
  return true;
}

template <Whole AT>
auto offered() -> Flag {
  constexpr Door DOOR = ::DOORS[AT];
  return MENU::offer(
           {.menu = FILING::NAME,
            .id = DOOR.id,
            .rank = DOOR.rank,
            .act = DOOR.pressed,
            .able = DOOR.pictured ? +[] { return ::front() != 0; } : nullptr,
            .key = DOOR.act}) &&
         HEARING::offer(
           HEARING::Act{
             {.area = ::AREA,
              .act = DOOR.act,
              .chord =
                {.code = DOOR.code, .control = true, .shift = DOOR.shift}},
             ::struck<AT>});
}

const Flag filed = []<Whole... AT>(std::index_sequence<AT...>) {
  return (::offered<AT>() && ...);
}(std::make_index_sequence<std::size(::DOORS)>());

}  // namespace
