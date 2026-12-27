// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <utility>

#include "../../session.hpp"
#include "rulers.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Guide;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "newguide", ACT = "act.guide";
constexpr Whole SHOWN = 120;

struct Trial {
  Whole document = 0;
  Guide guide;
};
Trial trial;

auto made(const SHEET::Values &values) -> Guide {
  return {values[0] > 0.0f, std::round(values[1])};
}

void tried(const SHEET::Values &values) {
  ::trial = {DOCUMENTS::GET::front(), ::made(values)};
}

void rested() { ::trial = {}; }

void landed(const SHEET::Values &values) {
  ::rested();
  const Whole document = DOCUMENTS::GET::front();
  Vector<Guide> guides = DOCUMENTS::GET::picture(document).guides;
  guides.push_back(::made(values));
  RULERS::guide(true);
  RULERS::land(document, std::move(guides), ::ACT);
}

void shown() {
  if (::trial.document != 0)
    RULERS::hint(::trial.document, ::trial.guide, NONE);
}

const Flag filed =
  FORM::offer(
    FORM::Form{
      .sheet =
        {::NAME,
         ::ACT,
         {{.id = "way",
           .kind = SHEET::CHOICE,
           .words = {"level", "upright"}},
          {.id = "place", .most = Float(PICTURE::MOST), .bend = 2}}},
      .use = FORM::EDIT,
      .menu = "view",
      .rank = 210,
      .tried = ::tried,
      .rest = ::rested,
      .land = ::landed,
      .drop = ::rested}) &&
  VIEWS::offer(
    Turn{.name = "guide.window", .stage = TURN, .rank = ::SHOWN, .turn = ::shown});

}  // namespace
