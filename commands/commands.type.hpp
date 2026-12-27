// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "../type.hpp"

namespace PHOTO::COMMANDS {

auto chosen() -> PICTURE::Rule &;

auto dressed(const PICTURE::Rule &rule) -> PICTURE::Rule;

auto shelved() -> std::shared_ptr<const FONTS::Book>;

auto joined(const Vector<String> &said, Whole from) -> String;

}  // namespace PHOTO::COMMANDS
