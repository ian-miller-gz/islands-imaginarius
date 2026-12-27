// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "heal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace FIELDS = OWN::FIELDS;

constexpr Float FIRM = 80;

auto firm() -> SHEET::Field {
  SHEET::Field field = FIELDS::hardness();
  field.resting = ::FIRM;
  return field;
}

const SHEET::Sheet STAMPS{
  .name = HEAL::STAMP,
  .title = "tool.stamp",
  .fields = {
    FIELDS::size(),
    FIELDS::hardness(),
    FIELDS::opacity(),
    FIELDS::flow(),
    FIELDS::mode(true),
    {.id = "aligned", .kind = SHEET::TICK, .resting = 1},
    {.id = "from",
     .kind = SHEET::CHOICE,
     .words = {"current", "below", "all"}}}};

const SHEET::Sheet SPOTS{
  .name = HEAL::SPOT,
  .title = "tool.spot",
  .fields = {FIELDS::size(), ::firm(), {.id = "all", .kind = SHEET::TICK}}};

const SHEET::Sheet HEALS{
  .name = HEAL::HEALING,
  .title = "tool.heal",
  .fields = {
    FIELDS::size(),
    ::firm(),
    {.id = "aligned", .kind = SHEET::TICK},
    {.id = "all", .kind = SHEET::TICK}}};

template <const SHEET::Sheet &OWNED>
auto offered(STRING::Hot act, Char letter, Flag shared, Whole slot, Whole rank)
  -> Flag {
  return OWN::offer(OWNED) && ROSTER::offer(
                                ROSTER::Tool{
                                  .name = OWNED.name,
                                  .key =
                                    {.area = "Tools",
                                     .act = act,
                                     .chord = {.code = Whole(letter)},
                                     .shared = shared},
                                  .tipped = true,
                                  .slot = slot,
                                  .rank = rank,
                                  .options = &OWNED,
                                  .got = OWN::Row<OWNED>::got,
                                  .set = OWN::Row<OWNED>::set});
}

const Flag filed = ::offered<::SPOTS>("Spot healing brush", 'J', true, 6, 0) &&
                   ::offered<::HEALS>("Healing brush", 'J', true, 6, 1) &&
                   ::offered<::STAMPS>("Clone stamp", 'S', false, 8, 0);

auto hand() -> std::string_view { return ROSTER::GET::hand().name; }

}  // namespace

auto PHOTO::VIEWS::HEAL::sourced() -> Flag {
  return ::hand() == STAMP || ::hand() == HEALING;
}

auto PHOTO::VIEWS::HEAL::aligned() -> Flag {
  return OWN::value(ROSTER::GET::hand().name, "aligned") > 0.0f;
}

auto PHOTO::VIEWS::HEAL::sample() -> TOOLS::CLONE::Sample {
  if (::hand() == STAMP)
    return TOOLS::CLONE::Sample(Whole(OWN::value(STAMP, "from")));
  const Flag all = OWN::value(ROSTER::GET::hand().name, "all") > 0.0f;
  return all ? TOOLS::CLONE::ALL : TOOLS::CLONE::CURRENT;
}
