// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::RESAMPLE {

using PICTURE::Corners;
using PICTURE::Matrix;
using PICTURE::Reading;
using PICTURE::Spot;

auto matrix(const PICTURE::Window &from, const Corners &to) -> Matrix;

auto corners(const Matrix &matrix, const PICTURE::Window &window) -> Corners;

auto times(const Matrix &second, const Matrix &first) -> Matrix;

auto inverse(const Matrix &matrix) -> Matrix;

auto shift(Spot by) -> Matrix;
auto scale(double x, double y) -> Matrix;
auto turn(double degrees) -> Matrix;

auto about(const Matrix &matrix, Spot middle) -> Matrix;

auto at(const Matrix &matrix, Spot spot) -> Spot;

auto exact(const Matrix &matrix) -> Flag;

auto convex(const Corners &corners) -> Flag;

}  // namespace PHOTO::RESAMPLE
