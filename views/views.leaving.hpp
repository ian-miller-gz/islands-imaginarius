// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::VIEWS::LEAVING {

struct Work {
  STRING::Hot name = "";
  auto (*unsaved)() -> Flag = nullptr;
  void (*save)() = nullptr;
};

auto offer(const Work &work) -> Flag;

void hold(void (*save)(Whole document));

void stay();

void close(Whole document);

void close(const Vector<Whole> &documents);

void quit();

void settle();

}  // namespace PHOTO::VIEWS::LEAVING
