// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <string_view>

#include "split/split.hpp"
#include "views.surface.internal.hpp"
#include "views.texture.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

struct Noted {
  Whole document = 0, tiles = 0, frame = 0;
};
std::array<Noted, SPLIT::REGIONS> noted;
Whole late = 0, most = 0;
String trial;

}  // namespace

void PHOTO::VIEWS::SURFACE::note(Whole region, Whole document, Whole tiles) {
  if (region < ::noted.size())
    ::noted[region] = {document, tiles, TEXTURE::GET::frame()};
  const std::string_view now = GET::trial(document);
  if (!now.empty() && now != ::trial) ::most = 0;
  ::trial = now;
  ::late = tiles == 0 ? 0 : ::late + 1;
  ::most = std::max(::most, ::late);
}

auto PHOTO::VIEWS::SURFACE::GET::behind() -> Whole { return ::most; }

auto PHOTO::VIEWS::SURFACE::GET::waiting(Whole document) -> Whole {
  Whole sum = 0;
  for (const Noted &one : ::noted)
    if (one.document == document && one.frame + 1 >= TEXTURE::GET::frame())
      sum += one.tiles;
  return sum;
}
