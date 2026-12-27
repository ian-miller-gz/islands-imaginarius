// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "views.surface.hpp"
#include "views.wire.block.hpp"

namespace PHOTO::VIEWS::WIRE {

struct Standing {
  Whole document = 0;
  Vector<Piece> pieces;
  std::optional<Corners> veil;
};

auto standing() -> Map<String, Standing> &;

auto blank() -> GFX::Handle &;

using Colours = std::array<GFX::Color, 4>;

void lay(
  const Vector<Piece> &pieces, const View &view, const Colours &inks,
  GFX::Pass &pass);

void lay(Whole region, const SURFACE::Look &look, GFX::Pass &pass);

}  // namespace PHOTO::VIEWS::WIRE
