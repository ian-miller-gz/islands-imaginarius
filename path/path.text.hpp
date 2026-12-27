// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "path.hpp"

namespace PHOTO::PATH {

constexpr Whole KNOTS = 100'000;

auto written(const Path &path) -> String;

auto read(const String &text) -> std::optional<Path>;

}  // namespace PHOTO::PATH
