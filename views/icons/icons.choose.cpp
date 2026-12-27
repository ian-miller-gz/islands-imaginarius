// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using VIEWS::MARKS::Drawing;

constexpr Drawing DRAWINGS[] = {
  {"replace",
   "M4.5 4.5 L11.5 4.5 L11.5 11.5 L4.5 11.5 Z F4 M4.5 4.5 L11.5 4.5 L11.5 "
   "11.5 L4.5 11.5 Z"},
  {"add",
   "M2.5 2.5 L9.5 2.5 L9.5 6.5 L13.5 6.5 L13.5 13.5 L6.5 13.5 L6.5 9.5 L2.5 "
   "9.5 Z F4 M2.5 2.5 L9.5 2.5 L9.5 6.5 L13.5 6.5 L13.5 13.5 L6.5 13.5 L6.5 "
   "9.5 L2.5 9.5 Z"},
  {"subtract",
   "S4 M9.5 6.5 L13.5 6.5 L13.5 13.5 L6.5 13.5 L6.5 9.5 S M2.5 2.5 L9.5 2.5 "
   "L9.5 6.5 L6.5 6.5 L6.5 9.5 L2.5 9.5 Z F4 M2.5 2.5 L9.5 2.5 L9.5 6.5 L6.5 "
   "6.5 L6.5 9.5 L2.5 9.5 Z"},
  {"intersect",
   "S4 M2.5 2.5 L9.5 2.5 L9.5 9.5 L2.5 9.5 Z M6.5 6.5 L13.5 6.5 L13.5 13.5 "
   "L6.5 13.5 Z F M6 6 L10 6 L10 10 L6 10 Z"},
  {"left",
   "M2.5 2 L2.5 14 F M5 3 L14 3 L14 7 L5 7 Z M5 9 L10 9 L10 13 L5 13 Z"},
  {"centre", "M8 2 L8 14 F M2 3 L14 3 L14 7 L2 7 Z M4 9 L12 9 L12 13 L4 13 Z"},
  {"right",
   "M13.5 2 L13.5 14 F M2 3 L11 3 L11 7 L2 7 Z M6 9 L11 9 L11 13 L6 13 Z"},
  {"top", "M2 2.5 L14 2.5 F M3 5 L7 5 L7 14 L3 14 Z M9 5 L13 5 L13 10 L9 10 Z"},
  {"middle", "M2 8 L14 8 F M3 2 L7 2 L7 14 L3 14 Z M9 4 L13 4 L13 12 L9 12 Z"},
  {"bottom",
   "M2 13.5 L14 13.5 F M3 2 L7 2 L7 11 L3 11 Z M9 6 L13 6 L13 11 L9 11 Z"},
  {"across", "M2.5 2 L2.5 14 M13.5 2 L13.5 14 F M6 4 L10 4 L10 12 L6 12 Z"},
  {"down", "M2 2.5 L14 2.5 M2 13.5 L14 13.5 F M4 6 L12 6 L12 10 L4 10 Z"},
  {"text.left",
   "M2.5 3.5 L13.5 3.5 M2.5 6.5 L9.5 6.5 M2.5 9.5 L13.5 9.5 M2.5 12.5 L8.5 "
   "12.5"},
  {"text.centre",
   "M2.5 3.5 L13.5 3.5 M4.5 6.5 L11.5 6.5 M2.5 9.5 L13.5 9.5 M5 12.5 L11 "
   "12.5"},
  {"text.right",
   "M2.5 3.5 L13.5 3.5 M6.5 6.5 L13.5 6.5 M2.5 9.5 L13.5 9.5 M7.5 12.5 L13.5 "
   "12.5"},
  {"link",
   "M6.25 5 L5 5 A 5 8 3 3 -90 -270 L6.25 11 M9.75 5 L11 5 A 11 8 3 3 -90 90 "
   "L9.75 11 M5.75 8 L10.25 8"},
  {"unlink",
   "M6 5 L5 5 A 5 8 3 3 -90 -270 L6 11 S M10 5 L11 5 A 11 8 3 3 -90 90 L10 "
   "11 S M9.5 2 L6.5 14"},
  {"reset", "A 8 8 5.75 5.75 -150 130 S M2.5 2.5 L2.9 5.4 L5.8 5"},
  {"zoomin", "O 7 7 4.9 4.9 M10.75 10.75 L14 14 S M7 5 L7 9 M5 7 L9 7"},
  {"zoomout", "O 7 7 4.9 4.9 M10.75 10.75 L14 14 S M5 7 L9 7"},
};

const Flag filed = VIEWS::MARKS::offer(DRAWINGS);

}  // namespace
