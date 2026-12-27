// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using VIEWS::MARKS::Drawing;

constexpr Drawing DRAWINGS[] = {
  {"linear",
   "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z F2 M3 3 L11 3 L11 13 L3 13 Z "
   "F4 M3 3 L9 3 L9 13 L3 13 Z F6 M3 3 L7 3 L7 13 L3 13 Z F9 M3 3 L5 3 L5 13 "
   "L3 13 Z"},
  {"radial",
   "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z F3 O 8 8 4.75 4.75 F6 O 8 8 3 "
   "3 F O 8 8 1.4 1.4"},
  {"angle",
   "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z F1 M8 8 L13 8 L13 3 L3 3 L3 13 "
   "L13 13 Z F3 M8 8 L13 8 L13 3 L3 3 L3 13 L8 13 Z F4 M8 8 L13 8 L13 3 L3 3 "
   "L3 13 Z F5 M8 8 L13 8 L13 3 L3 3 L3 8 Z F6 M8 8 L13 8 L13 3 L3 3 Z F8 M8 "
   "8 L13 8 L13 3 L8 3 Z F M8 8 L13 8 L13 3 Z"},
  {"reflected",
   "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z F3 M3 3 L13 3 L13 13 L3 13 Z "
   "F6 M5 3 L11 3 L11 13 L5 13 Z F M7 3 L9 3 L9 13 L7 13 Z"},
  {"diamond",
   "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z F3 M8 3 L13 8 L8 13 L3 8 Z F6 "
   "M8 4.75 L11.25 8 L8 11.25 L4.75 8 Z F M8 6.25 L9.75 8 L8 9.75 L6.25 8 Z"},
  {"ramp.below", "F M8 1 L13.5 6.5 L13.5 15 L2.5 15 L2.5 6.5 Z"},
  {"ramp.below.ink", "F M8 2.6 L12.3 6.9 L12.3 13.8 L3.7 13.8 L3.7 6.9 Z"},
  {"ramp.above", "F M8 15 L13.5 9.5 L13.5 1 L2.5 1 L2.5 9.5 Z"},
  {"ramp.above.ink", "F M8 13.4 L12.3 9.1 L12.3 2.2 L3.7 2.2 L3.7 9.1 Z"},
  {"flip.across",
   "S5 M8 2 L8 14 F M6 3.5 L6 12.5 L2 12.5 Z S M10.5 4.5 L10.5 12 L13.5 12 Z"},
  {"flip.down",
   "S5 M2 8 L14 8 F M3.5 6 L12.5 6 L12.5 2 Z S M4.5 10.5 L12 10.5 L12 13.5 Z"},
  {"turn.left", "M3 3 L3 6.5 L6.5 6.5 S A 8 8.5 5.25 5.25 -157 90"},
  {"turn.right", "M13 3 L13 6.5 L9.5 6.5 S A 8 8.5 5.25 5.25 -23 -270"},
};

const Flag filed = VIEWS::MARKS::offer(DRAWINGS);

}  // namespace
