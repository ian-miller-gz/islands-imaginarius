// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../work.hpp"
#include "tools.clone.hpp"

namespace PHOTO::TOOLS::HEAL {

struct Work;

auto begin(
  const PICTURE::Picture &picture, const PICTURE::Cover &cover,
  PICTURE::SEARCH::Reader own, std::optional<CLONE::From> from, Float size)
  -> std::shared_ptr<Work>;

auto turn(Work &work, const WORK::Share &share) -> Flag;

auto done(const Work &work) -> std::optional<PICTURE::Picture>;

}  // namespace PHOTO::TOOLS::HEAL
