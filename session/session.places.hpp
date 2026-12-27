// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::SESSION::PLACES {

constexpr STRING::Hot NAME = "photo";

namespace GET {

auto state() -> String;

auto data() -> String;

auto home() -> String;

}  // namespace GET

}  // namespace PHOTO::SESSION::PLACES
