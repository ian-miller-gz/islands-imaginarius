// SPDX-License-Identifier: AGPL-3.0-or-later
#include "retouch.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SHEET::Field;
using SHEET::Sheet;
namespace FIELDS = OWN::FIELDS;

constexpr Whole FOCUSED = 11, TONED = 12;
constexpr Float HALF = 50;

auto narrow() -> Field {
  Field field = FIELDS::size();
  field.most = Float(TOOLS::SMUDGE::MOST);
  return field;
}

auto toned(STRING::Hot name, STRING::Hot title) -> Sheet {
  return {
    .name = name,
    .title = title,
    .fields = {
      FIELDS::size(),
      FIELDS::hardness(),
      {.id = "range",
       .kind = SHEET::CHOICE,
       .resting = 1,
       .words = {"shadows", "midtones", "highlights"}},
      {.id = "exposure", .least = 1, .resting = ::HALF, .role = SHEET::OPACITY},
      {.id = "keeps", .kind = SHEET::TICK, .resting = 1}}};
}

auto focused(STRING::Hot name, STRING::Hot title, const Field &size) -> Sheet {
  return {
    .name = name,
    .title = title,
    .fields = {
      size,
      FIELDS::hardness(),
      FIELDS::strength(),
      {.id = "all", .kind = SHEET::TICK}}};
}

const Sheet DODGES = ::toned(RETOUCH::DODGE, "tool.dodge");
const Sheet BURNS = ::toned(RETOUCH::BURN, "tool.burn");
const Sheet SPONGES{
  .name = RETOUCH::SPONGE,
  .title = "tool.sponge",
  .fields = {
    FIELDS::size(),
    FIELDS::hardness(),
    {.id = "way", .kind = SHEET::CHOICE, .words = {"desaturate", "saturate"}},
    {.id = "flow", .least = 1, .resting = ::HALF, .role = SHEET::OPACITY}}};
const Sheet BLURS = ::focused(RETOUCH::BLUR, "tool.blur", FIELDS::size());
const Sheet SHARPENS =
  ::focused(RETOUCH::SHARPEN, "tool.sharpen", FIELDS::size());
const Sheet SMUDGES = ::focused(RETOUCH::SMUDGE, "tool.smudge", ::narrow());

template <const Sheet &OWNED>
auto offered(STRING::Hot act, Char letter, Whole slot, Whole rank) -> Flag {
  const ROSTER::Tool tool{
    .name = OWNED.name,
    .key =
      {.area = "Tools",
       .act = act,
       .chord = {.code = Whole(letter)},
       .shared = true},
    .tipped = true,
    .slot = slot,
    .rank = rank,
    .options = &OWNED,
    .got = OWN::Row<OWNED>::got,
    .set = OWN::Row<OWNED>::set};
  return OWN::offer(OWNED) && ROSTER::offer(tool);
}

const Flag filed = ::offered<::BLURS>("Blur", 'R', ::FOCUSED, 0) &&
                   ::offered<::SHARPENS>("Sharpen", 'R', ::FOCUSED, 1) &&
                   ::offered<::SMUDGES>("Smudge", 'R', ::FOCUSED, 2) &&
                   ::offered<::DODGES>("Dodge", 'O', ::TONED, 0) &&
                   ::offered<::BURNS>("Burn", 'O', ::TONED, 1) &&
                   ::offered<::SPONGES>("Sponge", 'O', ::TONED, 2);

}  // namespace
