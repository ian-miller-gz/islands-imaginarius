// SPDX-License-Identifier: AGPL-3.0-or-later
#include "crop.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWS::CROP::Choice;

struct Kept {
  static auto get() -> Choice { return VIEWS::CROP::choice(); }
  static void set(const Choice &one) { VIEWS::CROP::choice() = one; }
  static void parts(Choice &one, auto &visit) {
    visit("ratio", one.shape.ratio, 0, VIEWS::CROP::ratios().size() - 1);
    visit("swapped", one.shape.swapped, 0, 1);
    visit("lines", one.lines, 0, 2);
  }
};

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Kept>("tool.crop"));

}  // namespace
