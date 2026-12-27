// SPDX-License-Identifier: AGPL-3.0-or-later
#include "liquify.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LIQUIFY::NAME;

constexpr Float LEAST = 10, MOST = 2000, RESTING = 100, HALF = 50;

auto size() -> SHEET::Field {
  SHEET::Field field = OWN::FIELDS::size(::RESTING);
  field.least = ::LEAST;
  field.most = ::MOST;
  return field;
}

const SHEET::Sheet SHEET{
  .name = NAME,
  .title = LIQUIFY::ACT,
  .fields = {
    {.id = "way",
     .kind = SHEET::MARKS,
     .words =
       {"warp", "reconstruct", "twirl", "pucker", "bloat", "push", "freeze",
        "thaw"}},
    ::size(),
    {.id = "density", .resting = ::HALF},
    {.id = "pressure", .least = 1, .resting = 100, .role = SHEET::OPACITY},
    {.id = "restore", .kind = SHEET::ACT},
    {.id = "cancel", .kind = SHEET::ACT},
    {.id = "apply", .kind = SHEET::ACT}}};

void pressed(Whole field) {
  if (field == LIQUIFY::RESTORE) LIQUIFY::restore();
  if (field == LIQUIFY::CANCEL) static_cast<void>(LIQUIFY::leave());
  if (field == LIQUIFY::APPLY) static_cast<void>(LIQUIFY::apply());
}

auto ring() -> TOOLS::STROKE::Tip {
  return {.size = OWN::value(NAME, "size"), .hard = true};
}

const Flag filed =
  OWN::offer(::SHEET) && STROKE::offer({.tool = NAME, .tip = ::ring});

}  // namespace

auto PHOTO::VIEWS::LIQUIFY::options() -> const ROSTER::Tool & {
  static const ROSTER::Tool one{
    .name = NAME,
    .options = &::SHEET,
    .got = OWN::Row<::SHEET>::got,
    .set = OWN::Row<::SHEET>::set,
    .act = ::pressed};
  return one;
}

auto PHOTO::VIEWS::LIQUIFY::tip(Flag back) -> NETS::Tip {
  return {
    .way = NETS::Way(Whole(OWN::value(NAME, "way"))),
    .size = OWN::value(NAME, "size"),
    .density = OWN::value(NAME, "density"),
    .pressure = OWN::value(NAME, "pressure"),
    .back = back};
}

void PHOTO::VIEWS::LIQUIFY::take(NETS::Way way) {
  OWN::set(NAME, "way", Float(way));
}
