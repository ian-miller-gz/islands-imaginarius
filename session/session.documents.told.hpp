// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::SESSION::DOCUMENTS {

enum Way { DONE, UNDONE, REDONE };
struct Told {
  Whole document = 0;
  Way way = DONE;
  const PICTURE::Edit &edit;
  const Vector<PICTURE::Touch> &touched;
};

struct Hearer {
  STRING::Hot name = "";
  void (*opened)(Whole document) = nullptr;
  void (*told)(const Told &told) = nullptr;
  void (*aimed)(Whole document) = nullptr;
  void (*refused)(Whole document, const PICTURE::Bar &bar) = nullptr;
  void (*fronted)(Whole document) = nullptr;
  void (*closed)(Whole document) = nullptr;
  Flag first = false;
};

auto offer(const Hearer &hearer) -> Flag;

}  // namespace PHOTO::SESSION::DOCUMENTS
