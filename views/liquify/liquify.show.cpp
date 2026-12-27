// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../work.hpp"
#include "liquify.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LIQUIFY::act;
using LIQUIFY::Given;
using SURFACE::Sight;
namespace NETS = LIQUIFY::NETS;

auto looked(Whole level) -> NETS::Look * {
  std::optional<NETS::Look> &one = act().looks[level];
  if (one) return &*one;
  const COMPOSITE::Levels *levels = SURFACE::followed(act().document, level);
  if (levels == nullptr) return nullptr;
  return &one.emplace(NETS::look(levels->pictures[level]));
}

void shown(Whole region, const Sight &sight) {
  NETS::Look *look = ::looked(sight.level);
  if (look == nullptr) return;
  NETS::follow(
    *look, act().net.mesh, PICTURE::met(look->before.size, sight.window),
    WORK::CREW::share(0.0f));
  Given &given = act().given[region];
  if (given.level == sight.level && given.version == look->version) return;
  given = {sight.level, look->version};
  TRIAL::show(region, look->shown);
}

}  // namespace

void PHOTO::VIEWS::LIQUIFY::show() {
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    const Sight sight = SURFACE::GET::sight(region);
    if (sight.document == act().document) ::shown(region, sight);
  }
}

auto PHOTO::VIEWS::LIQUIFY::GET::shown() -> const PICTURE::Picture & {
  return TRIAL::GET::shown(SPLIT::GET::focus());
}
