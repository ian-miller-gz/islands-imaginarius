// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

#include "composite.changed.hpp"
#include "composite.effects.hpp"

namespace PHOTO::COMPOSITE {

using Layers = std::span<const PICTURE::Layer>;

struct Middle {
  Layers before, after;
};

auto seen(const PICTURE::Layer &layer) -> Flag;

auto laid(const PICTURE::Layer &one, const PICTURE::Layer &other) -> Flag;

auto alike(const PICTURE::Layer &one, const PICTURE::Layer &other) -> Flag;

using Marks = Vector<Flag>;

void drawn(
  const PICTURE::Picture &picture, Whole place, Marks &marks,
  Flag styled = false);

void reached(
  const PICTURE::Picture &picture, const PICTURE::Layer &layer, Marks own,
  Marks &marks);

void loosened(
  const PICTURE::Picture &before, const PICTURE::Picture &after, Marks &marks);

void covered(const PICTURE::Picture &picture, Layers layers, Marks &marks);

auto parted(const PICTURE::Picture &before, const PICTURE::Picture &after)
  -> Middle;

}  // namespace PHOTO::COMPOSITE
