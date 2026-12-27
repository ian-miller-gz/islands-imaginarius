// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "fill.stroke.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using FILL::EDGE::Look;
using FILL::EDGE::trial;
using PICTURE::Cover;
using PICTURE::Picture;
namespace EDGING = TOOLS::EDGING;

constexpr STRING::Hot NOTE = "note.applying";
constexpr Whole TILES = 1024, CELLS = 4'000'000;

struct Made {
  Whole number = 0;
  Picture before, after;
  std::shared_ptr<const Cover> shape;
  Look look;
};

void turned(Made &made, const WORK::Share &share) {
  if (!made.shape)
    made.shape = std::make_shared<const Cover>(EDGING::shape(made.before));
  made.after = EDGING::stroked(made.before, *made.shape, made.look, share);
}

void landed(Made &made) {
  if (trial().number != made.number) return;
  trial().works = false;
  trial().shape = made.shape;
  trial().made = made.look;
  TRIAL::show(std::move(made.after));
}

auto large(const Made &made) -> Flag {
  if (made.shape) return EDGING::cost(*made.shape, made.look) > ::CELLS;
  return PICTURE::tiles(made.before.size) > ::TILES ||
         made.look.width > 32.0f;
}

}  // namespace

void PHOTO::VIEWS::FILL::EDGE::begin() {
  const auto made = std::make_shared<Made>(
    Made{trial().number, TRIAL::GET::before(), {}, trial().shape,
         trial().asked});
  const Flag large = ::large(*made);
  trial().works = true;
  const Flag taken = MAKING::begin(
    trial().document,
    {.note = ::NOTE,
     .large = large,
     .turn =
       [made, large] {
         ::turned(
           *made, large ? WORK::Share(WORK::ACTS::share)
                        : WORK::CREW::share(0.0f));
         return true;
       },
     .land = [made] { ::landed(*made); },
     .drop =
       [number = made->number] {
         if (trial().number == number) trial().works = false;
       }});
  if (!taken) trial().works = false;
}
