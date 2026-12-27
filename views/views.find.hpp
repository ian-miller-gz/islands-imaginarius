// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "raised/raised.hpp"

namespace PHOTO::VIEWS::FIND {

constexpr STRING::Hot NAME = "find";
constexpr RAISED::Control DOOR = {"photo", "bar.find"};

void raise(const String &sought = {});

namespace GET {

auto said(const String &sought, Whole most) -> String;

auto recent() -> const Vector<String> &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::FIND
