// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.lens.hpp"

#include "../composite.hpp"
#include "../session.hpp"
#include "views.surface.hpp"
#include "views.surface.sight.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Picture;
namespace SEEN = COMPOSITE::SEEN;

constexpr PICTURE::Colour RED = {255, 0, 0, 128};

struct Standing {
  LENS::Sight sight;
  Map<Whole, SEEN::Kept> kept;
};
Map<Whole, Standing> standing;

auto seen(Whole document, const Picture &picture) -> Picture {
  const auto found = ::standing.find(document);
  if (found == ::standing.end()) return picture;
  auto &[sight, kept] = found->second;
  const PICTURE::Selection cover = sight.cover(picture);
  if (!cover) return picture;
  SEEN::Kept &near = kept[picture.level];
  return sight.kind == LENS::GREY ? SEEN::grey(picture, cover, near)
                                  : SEEN::film(picture, cover, ::RED, near);
}

auto lent() -> Flag {
  SURFACE::lens(::seen);
  return true;
}

const Flag filed = ::lent() && SESSION::DOCUMENTS::offer(
                                 {.name = "lens", .closed = [](Whole document) {
                                    ::standing.erase(document);
                                  }});

}  // namespace

void PHOTO::VIEWS::LENS::show(Whole document, const Sight &sight) {
  ::standing.erase(document);
  if (sight.kind != NONE && sight.cover != nullptr)
    ::standing[document].sight = sight;
}

auto PHOTO::VIEWS::LENS::GET::sight(Whole document) -> Sight {
  const auto found = ::standing.find(document);
  return found == ::standing.end() ? Sight{} : found->second.sight;
}
