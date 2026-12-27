// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.marks.hpp"

namespace {
using PHOTO::VIEWS::MARKS::Drawing;

constexpr Drawing MARKS[] = {
  {"align.left",
   "S M 2 1.5 L 2 14.5 F M 4 3.5 L 12 3.5 L 12 7 L 4 7 Z M 4 9 L 9 9 L "
   "9 12.5 L 4 12.5 Z"},
  {"align.centre",
   "S M 8 1.5 L 8 14.5 F M 2.5 3.5 L 13.5 3.5 L 13.5 7 L 2.5 7 Z M 5.5 "
   "9 L 10.5 9 L 10.5 12.5 L 5.5 12.5 Z"},
  {"align.right",
   "S M 14 1.5 L 14 14.5 F M 4 3.5 L 12 3.5 L 12 7 L 4 7 Z M 7 9 L 12 "
   "9 L 12 12.5 L 7 12.5 Z"},
  {"align.top",
   "S M 1.5 2 L 14.5 2 F M 3.5 4 L 3.5 12 L 7 12 L 7 4 Z M 9 4 L 9 9 L "
   "12.5 9 L 12.5 4 Z"},
  {"align.middle",
   "S M 1.5 8 L 14.5 8 F M 3.5 2.5 L 3.5 13.5 L 7 13.5 L 7 2.5 Z M 9 "
   "5.5 L 9 10.5 L 12.5 10.5 L 12.5 5.5 Z"},
  {"align.bottom",
   "S M 1.5 14 L 14.5 14 F M 3.5 4 L 3.5 12 L 7 12 L 7 4 Z M 9 7 L 9 "
   "12 L 12.5 12 L 12.5 7 Z"},
  {"spread.across",
   "S M 2 1.5 L 2 14.5 M 14 1.5 L 14 14.5 F M 6 4 L 10 4 L 10 12 L 6 "
   "12 Z"},
  {"spread.down",
   "S M 1.5 2 L 14.5 2 M 1.5 14 L 14.5 14 F M 4 6 L 4 10 L 12 10 L 12 "
   "6 Z"}};

const Flag filed = PHOTO::VIEWS::MARKS::offer(MARKS);

}  // namespace
