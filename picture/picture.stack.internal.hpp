// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.stack.tree.hpp"

namespace PHOTO::PICTURE::STACK {

namespace ACT {
constexpr STRING::Hot NEW = "act.layer.new", GONE = "act.layer.delete";
constexpr STRING::Hot TWIN = "act.layer.twin", MOVE = "act.layer.move";
constexpr STRING::Hot GROUP = "act.group", UNGROUP = "act.ungroup";
constexpr STRING::Hot HOLDER = "act.group.new";
constexpr STRING::Hot CLIP = "act.clip", MASK = "act.mask";
constexpr STRING::Hot APPLY = "act.mask.apply", UNMASK = "act.mask.delete";
constexpr STRING::Hot STYLE = "act.style", RASTER = "act.rasterize";
}  // namespace ACT

struct Parted {
  Vector<Layer> taken, left;
};

using Origins = Map<Whole, Whole>;

auto parted(const Picture &picture, const Vector<Whole> &roots) -> Parted;

auto below(const Vector<Layer> &layers, Whole rows) -> Whole;

auto placed(
  const Picture &picture, Parted parted, Whole rows, Whole group,
  const Vector<Whole> &roots) -> Picture;

void joined(
  const Picture &before, Picture &after, const Vector<Whole> &newcomers);

void settle(const Picture &before, Picture &after, const Origins &origins);

auto landed(
  const Picture &before, Picture after, STRING::Hot act,
  const Origins &origins = {}) -> Edit;

auto freed(Picture &picture, Whole group) -> Vector<Whole>;

}  // namespace PHOTO::PICTURE::STACK
