// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "brush.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using ROSTER::Tool;
namespace FIELDS = OWN::FIELDS;

const SHEET::Sheet BRUSHES{
  .name = BRUSH::WIDE,
  .title = "tool.brush",
  .fields = {
    FIELDS::size(), FIELDS::hardness(), FIELDS::opacity(), FIELDS::flow(),
    FIELDS::smoothing(), FIELDS::mode(true)}};

const SHEET::Sheet PENCILS{
  .name = BRUSH::PENCIL,
  .title = "tool.pencil",
  .fields = {FIELDS::size(1), FIELDS::opacity(), FIELDS::mode(true)}};

const SHEET::Sheet ERASERS{
  .name = BRUSH::ERASER,
  .title = "tool.eraser",
  .fields = {
    FIELDS::size(),
    FIELDS::hardness(),
    {.id = "kind", .kind = SHEET::CHOICE, .words = {"brush", "pencil"}},
    FIELDS::opacity(),
    FIELDS::flow(),
    {.id = "past", .kind = SHEET::TICK}}};

auto letter(STRING::Hot act, Char sign) -> KEYS::Row {
  return {
    .area = "Tools",
    .act = act,
    .chord = {.code = Whole(sign)},
    .shared = true};
}

template <const SHEET::Sheet &OWNED>
auto offered(const KEYS::Row &key, Whole slot, Whole rank) -> Flag {
  const Tool tool{
    .name = OWNED.name,
    .key = key,
    .tipped = true,
    .picks = std::string_view(OWNED.name) != BRUSH::ERASER,
    .slot = slot,
    .rank = rank,
    .options = &OWNED,
    .got = OWN::Row<OWNED>::got,
    .set = OWN::Row<OWNED>::set};
  return OWN::offer(OWNED) && ROSTER::offer(tool);
}

const Flag filed = ::offered<::BRUSHES>(::letter("Brush", 'B'), 7, 0) &&
                   ::offered<::PENCILS>(::letter("Pencil", 'B'), 7, 1) &&
                   ::offered<::ERASERS>(::letter("Eraser", 'E'), 9, 0);

}  // namespace
