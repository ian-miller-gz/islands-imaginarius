// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using VIEWS::MARKS::Drawing;

constexpr Drawing DRAWINGS[] = {
  {"bright",
   "O 8 8 2.6 2.6 S M13.0 8.0 L14.2 8.0 M11.5 11.5 L12.4 12.4 M8.0 13.0 L8.0 "
   "14.2 M4.5 11.5 L3.6 12.4 M3.0 8.0 L1.8 8.0 M4.5 4.5 L3.6 3.6 M8.0 3.0 "
   "L8.0 1.8 M11.5 4.5 L12.4 3.6 F A 8 8 2.6 2.6 -90 90 Z"},
  {"levels",
   "F M2 11 L2 9 C3.5 8.5 4 3 6 3 C7.5 3 7.5 7 9 7 C10.5 7 10.5 5 12 5 C13.5 "
   "5 13.5 9 14 11 Z S M2 13.5 L14 13.5"},
  {"curves",
   "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z M3 13 C10 13 6 3 13 3 S2 M8 3 "
   "L8 13 M3 8 L13 8"},
  {"exposure",
   "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z S4 M3 13 L13 3 S M6 4.25 L6 "
   "7.75 M4.25 6 L7.75 6 M9 10.5 L11.25 10.5"},
  {"vibrance",
   "M2 3 L14 3 L8 13.75 Z F3 M2 3 L14 3 L8 13.75 Z F6 M4.8 8 L11.2 8 L8 "
   "13.75 Z"},
  {"hue",
   "O 8 8 5.75 5.75 F2 O 8 8 5.75 5.75 F5 M8 8 A 8 8 5.75 5.75 -90 150 Z F9 "
   "M8 8 A 8 8 5.75 5.75 -90 30 Z"},
  {"balance",
   "M8 2 L8 13.5 M5 13.5 L11 13.5 M3.5 4.5 L12.5 4.5 S M1.9 9 L3.75 4.5 L5.6 "
   "9 M10.4 9 L12.25 4.5 L14.1 9 F A 3.75 8.5 2.5 2.5 0 180 Z F A 12.25 8.5 "
   "2.5 2.5 0 180 Z"},
  {"grey", "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z F M13 3 L13 13 L3 13 Z"},
  {"filter",
   "M2 5 L4.75 5 L6 3 L10 3 L11.25 5 L14 5 L14 13 L2 13 Z F O 8 8.75 2.6 2.6"},
  {"mixer", "O 8 5.4 3.4 3.4 S O 5.4 10.2 3.4 3.4 S O 10.6 10.2 3.4 3.4"},
  {"invert",
   "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z F M3 3 L8 3 L8 5.4 A 8 8 2.6 "
   "2.6 270 90 L8 13 L3 13 Z F A 8 8 2.6 2.6 -90 90 Z"},
  {"posterize",
   "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z F M3 13 L3 11 L5 11 L5 9 L8 9 "
   "L8 7 L11 7 L11 5 L13 5 L13 13 Z"},
  {"threshold",
   "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z F M3 13 L3 11 L8 11 L8 5 L13 5 "
   "L13 13 Z"},
  {"ramp",
   "M2 3.5 L14 3.5 L14 8.5 L2 8.5 Z F2 M2 4 L11 4 L11 8 L2 8 Z F5 M2 4 L8 4 "
   "L8 8 L2 8 Z F9 M2 4 L5 4 L5 8 L2 8 Z F M4 10.5 L6 14 L2 14 Z M12 10.5 "
   "L14 14 L10 14 Z"},
  {"selective",
   "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z F3 M3 3 L13 3 L13 13 L3 13 L8 "
   "8 Z F6 M3 3 L13 3 L13 13 Z F M3 3 L13 3 L8 8 Z"},
};

const Flag filed = VIEWS::MARKS::offer(DRAWINGS);

}  // namespace
