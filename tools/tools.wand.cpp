// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.wand.hpp"

#include <optional>
#include <utility>

#include "../composite.hpp"
#include "tools.pick.hpp"
#include "tools.wand.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using TOOLS::WAND::Choice;

auto meant(const SEARCH::Reader &read, Size size, Cell at, const Choice &choice)
  -> std::optional<Colour> {
  const Whole tile = seat(size, at);
  if (choice.sample <= 1 || tile == NONE) return std::nullopt;
  auto mean = TOOLS::PICK::sampled(read, size, at, choice.sample);
  const Tile held = read(tile);
  if (!mean || !held) return std::nullopt;
  const Whole x = Whole(at.x) % SIDE, y = Whole(at.y) % SIDE;
  mean->alpha = (*held)[y * SIDE + x].alpha;
  return mean->alpha == 0 ? std::nullopt : mean;
}

}  // namespace

auto PHOTO::TOOLS::WAND::reader(const Picture &picture, Flag shown)
  -> SEARCH::Reader {
  const Whole at = place(picture, picture.aimed);
  const Form form = at == NONE ? GROUP : picture.layers[at].form;
  return COMPOSITE::reader(
    picture, shown || form == GROUP || form == ADJUSTMENT);
}

auto PHOTO::TOOLS::WAND::begin(
  const Picture &picture, Cell at, const Choice &choice) -> Work {
  Work work{.picture = picture, .choice = choice, .found = {picture.size}};
  const SEARCH::Reader read = reader(picture, choice.shown);
  work.search = SEARCH::begin(
    picture.size, read, at, {choice.tolerance, choice.every, choice.corners},
    nullptr, ::meant(read, picture.size, at, choice));
  return work;
}

auto PHOTO::TOOLS::WAND::begin(
  const Picture &picture, const Choice &choice, Way way) -> Work {
  return {
    .picture = picture, .choice = choice, .way = way, .found = {picture.size}};
}

auto PHOTO::TOOLS::WAND::turn(Work &work, Whole tiles, const WORK::Share &share)
  -> Flag {
  if (work.made) return true;
  if (work.way != PRESS) {
    work.found = like(work.picture, work.choice, work.way == SIMILAR, share);
    return work.made = true;
  }
  if (!SEARCH::turn(work.search, tiles, share)) return false;
  Mask mask = SEARCH::done(work.search);
  mask.size = work.picture.size;
  work.search = {};
  work.found = edged(mask, work.choice, share);
  return work.made = true;
}

auto PHOTO::TOOLS::WAND::done(Work &work) -> Cover {
  return std::move(work.found);
}
