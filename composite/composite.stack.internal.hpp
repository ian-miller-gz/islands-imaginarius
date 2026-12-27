// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

#include "composite.sheet.internal.hpp"

namespace PHOTO::COMPOSITE::WALK {

struct Child {
  Whole from = 0, place = 0;
};

struct Walk {
  const PICTURE::Picture &picture;
  Whole tile = 0;
  Run run;
  Aid aid;
  Program made;
};

struct How {
  PICTURE::Blend blend = PICTURE::NORMAL;
  Float weight = 1.0f;
  Flag atop = false;
};

auto weight(const PICTURE::Layer &layer) -> Float;

void members(Walk &walk, Whole from, Whole to, Whole group);

void laid(Walk &walk, const Child &child, const How &how);

using Children = std::span<const Child>;

void styled(Walk &walk, const Child &child, Children over, const How &how);

void cut(Walk &walk, Whole count);

}  // namespace PHOTO::COMPOSITE::WALK
