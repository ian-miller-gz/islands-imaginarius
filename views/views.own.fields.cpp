// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.own.fields.hpp"

#include "../composite.hpp"
#include "../tools.hpp"

using namespace PHOTO;

auto PHOTO::VIEWS::OWN::FIELDS::size(Float resting) -> SHEET::Field {
  return {
    .id = "size",
    .least = 1,
    .most = Float(TOOLS::STROKE::MOST),
    .resting = resting,
    .bend = 3,
    .role = SHEET::SIZE};
}

auto PHOTO::VIEWS::OWN::FIELDS::hardness() -> SHEET::Field {
  return {.id = "hardness", .role = SHEET::HARDNESS};
}

auto PHOTO::VIEWS::OWN::FIELDS::opacity() -> SHEET::Field {
  return {.id = "opacity", .least = 1, .resting = 100, .role = SHEET::OPACITY};
}

auto PHOTO::VIEWS::OWN::FIELDS::flow() -> SHEET::Field {
  return {.id = "flow", .least = 1, .resting = 100, .role = SHEET::FLOW};
}

auto PHOTO::VIEWS::OWN::FIELDS::strength() -> SHEET::Field {
  return {.id = "strength", .least = 1, .resting = 50, .role = SHEET::OPACITY};
}

auto PHOTO::VIEWS::OWN::FIELDS::smoothing() -> SHEET::Field {
  return {.id = "smoothing", .resting = 10};
}

auto PHOTO::VIEWS::OWN::FIELDS::mode(Flag behind) -> SHEET::Field {
  Vector<STRING::Hot> words;
  for (const COMPOSITE::Mode &mode : COMPOSITE::modes())
    if (mode.blend != PICTURE::PASS) words.push_back(mode.name);
  if (behind) words.push_back("mode.behind");
  return {.id = "mode", .kind = SHEET::CHOICE, .words = words};
}

auto PHOTO::VIEWS::OWN::FIELDS::resting(std::string_view id) -> Float {
  for (const SHEET::Field &field :
       {size(), hardness(), opacity(), flow(), strength(), smoothing()})
    if (id == field.id) return field.resting;
  return 0;
}
