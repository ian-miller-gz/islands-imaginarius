// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.edit.hpp"

namespace PHOTO::PICTURE {

auto alike(const Tile &one, const Tile &other) -> Flag;
auto alike(const Tiles &one, const Tiles &other) -> Flag;
auto alike(const Selection &one, const Selection &other) -> Flag;
auto alike(const Rule &one, const Rule &other) -> Flag;
auto alike(const Layer &one, const Layer &other) -> Flag;
auto alike(
  const std::shared_ptr<const Beyond> &one,
  const std::shared_ptr<const Beyond> &other) -> Flag;
auto alike(
  const std::shared_ptr<const Piece> &one,
  const std::shared_ptr<const Piece> &other) -> Flag;

}  // namespace PHOTO::PICTURE
