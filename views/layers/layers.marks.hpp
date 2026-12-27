// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.lines.hpp"

namespace PHOTO::VIEWS::LAYERS {

void marked(
  GUI::Handle page, const String &row, const PICTURE::Picture &picture,
  const PICTURE::TREE::Line &line);

constexpr Float EAST = 6.0f;
constexpr Float SIGN = 20.0f;

void titled(
  GUI::Handle page, const String &row, const PICTURE::Picture &picture,
  const PICTURE::Layer &layer, Float west);

auto marking(const PICTURE::Layer &layer) -> String;

auto pictured(const PICTURE::Layer &layer) -> Flag;

}  // namespace PHOTO::VIEWS::LAYERS
