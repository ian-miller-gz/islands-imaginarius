// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include <threads.hpp>

#include "session.file.internal.hpp"

namespace PHOTO::SESSION::FILING {

struct Progress {
  THREADS::Shared<Float> done{0.0f}, next{0.0f}, seconds{0.0f};
};

auto progress() -> Progress &;

void tell(Float done, Float next = 0.0f, Float seconds = 0.0f);

struct Opening {
  String path, name;
  DISK::Stand stand;
  std::optional<JOURNAL::Reading> reading;
  PICTURE::Picture picture;
  HISTORY::History history;
  Whole number = 0;
  Flag image = false;
  Flag ground = false;
  Flag lost = false;
  Answer answer = DONE;
};

auto turn(Opening &opening) -> Flag;

void image(Opening &opening);

void christen(Opening &opening);

}  // namespace PHOTO::SESSION::FILING
