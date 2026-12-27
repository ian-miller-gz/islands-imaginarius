// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "viewport.hpp"

namespace PHOTO::VIEWPORT {

auto written(Point at) -> String;

auto read(const String &text) -> std::optional<Point>;

auto written(const Stand &stand) -> String;

auto stood(const String &text) -> std::optional<Stand>;

auto percent(Float scale) -> String;

auto scaled(const String &text) -> std::optional<Float>;

}  // namespace PHOTO::VIEWPORT
