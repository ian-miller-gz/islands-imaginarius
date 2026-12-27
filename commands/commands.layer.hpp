// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "../picture.hpp"
#include "commands.hpp"

namespace PHOTO::COMMANDS {

void applied(
  SHELL::Session &session,
  const std::function<PICTURE::Edit(const PICTURE::Picture &)> &maker);

auto rows(
  const PICTURE::Picture &picture, const Vector<String> &said, Whole from)
  -> Vector<Whole>;

}  // namespace PHOTO::COMMANDS
