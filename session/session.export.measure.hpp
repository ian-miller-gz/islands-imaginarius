// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <chrono>

#include "session.export.coding.hpp"

namespace PHOTO::SESSION::EXPORT {

struct Measuring {
  std::unique_ptr<WORK::Desk> desk;
  Flag asked = false;
  Flag begun = false;
  PICTURE::Picture picture;
  Choice choice;
  std::chrono::steady_clock::time_point since;
  Coding made;
  std::shared_ptr<const Vector<Byte>> file;
};
auto measuring() -> Measuring &;

void begin();

}  // namespace PHOTO::SESSION::EXPORT
