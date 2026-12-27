// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "path.hpp"

namespace PHOTO::PATH {

auto rectangle(double w, double h, double radius) -> Path;

auto ellipse(double w, double h) -> Path;

auto line(double x, double y, double wide) -> Path;

auto polygon(double w, double h, Whole sides, double depth) -> Path;

}  // namespace PHOTO::PATH
