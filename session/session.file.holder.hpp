// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::SESSION::FILE {

auto holder(const String &path) -> Whole;

auto lasting(Whole number) -> Whole;

}  // namespace PHOTO::SESSION::FILE
