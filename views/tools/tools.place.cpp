// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../../session.hpp"
#include "tools.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::TOOLS::PANEL::Room;
using PHOTO::TOOLS::PANEL::Spot;

constexpr STRING::Hot ROOM_OF = "tools.room";
constexpr Whole FARTHEST = 16384;

PANEL::Place place;
GUI::Position written;

struct Kept {
  static auto get() -> PANEL::Place { return PANEL::GET::place(); }
  static void set(const PANEL::Place &place) { PANEL::stand(place); }
  static void parts(PANEL::Place &place, auto &visit) {
    visit("x", place.spot.x, 0, ::FARTHEST);
    visit("y", place.spot.y, 0, ::FARTHEST);
  }
};

auto room() -> Room {
  const ROOM::Box &regions = ROOM::GET::plan().regions;
  return {regions.w, regions.h, 0.0f};
}

void pulled(GUI::Handle page, Float top) {
  const Flag moved = GUI::GET::moved(page, PANEL::HANDLE);
  if (!moved && !GUI::GET::held(page)) return;
  const GUI::Position at = GUI::GET::position(page, PANEL::HANDLE);
  if (at == ::written) return;
  ::place.spot = {std::round(-at.x), std::round(at.y + top)};
}

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Kept>("tools"));

}  // namespace

void PHOTO::VIEWS::PANEL::stand(const Place &place) { ::place = place; }

auto PHOTO::VIEWS::PANEL::GET::place() -> const Place & { return ::place; }

void PHOTO::VIEWS::PANEL::settle(GUI::Handle page) {
  namespace PLACES = PHOTO::TOOLS::PANEL;
  const Room room = ::room();
  ::pulled(page, room.top);
  const Float tall = PLACES::tall(GET::options());
  const Spot spot = PLACES::inside(::place.spot, room, tall);
  const auto &[x, y, w, h] = ROOM::GET::plan().regions;
  const Flag pictured = SESSION::DOCUMENTS::GET::front() != 0;
  const Flag stands =
    pictured && ROOM::GET::plan().strip.w > 0.0f && GET::options() > 0.0f;
  ::written = {-spot.x, spot.y - room.top};
  for (const STRING::Hot id : {::ROOM_OF, PLATE})
    GUI::set(page, id, GUI::Visibility{stands});
  GUI::set(page, ::ROOM_OF, GUI::Position{x, y});
  GUI::set(page, ::ROOM_OF, GUI::Extent{ROOM::GET::window().w - x - w, 0.0f});
  GUI::set(page, HANDLE, ::written);
  GUI::set(page, PLATE, GUI::Extent{PLACES::WIDE, tall});
}
