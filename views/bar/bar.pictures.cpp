// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "bar.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole AFTER = 210;
constexpr Float WIDEST = 360.0f, SIZE = 14.0f;

auto made() -> Vector<MENU::Item> {
  Vector<MENU::Item> items;
  for (const Whole one : DOCUMENTS::GET::all())
    items.push_back(
      {.text = ROOM::cut(SESSION::FILING::GET::name(one), ::SIZE, ::WIDEST),
       .ticked = one == DOCUMENTS::GET::front()});
  return items;
}

void taken(Whole item) {
  const Vector<Whole> all = DOCUMENTS::GET::all();
  if (item < all.size()) REGIONS::set(SPLIT::GET::focus(), all[item]);
}

const Flag filed = MENU::offer(
  MENU::Run{
    .menu = "window", .rank = ::AFTER, .items = ::made, .take = ::taken});

}  // namespace
