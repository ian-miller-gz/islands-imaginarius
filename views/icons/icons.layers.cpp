// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using VIEWS::MARKS::Drawing;

constexpr Drawing DRAWINGS[] = {
  {"eye",
   "M1.75 8 C3.5 5.2 5.5 3.75 8 3.75 C10.5 3.75 12.5 5.2 14.25 8 C12.5 10.8 "
   "10.5 12.25 8 12.25 C5.5 12.25 3.5 10.8 1.75 8 Z F O 8 8 2.2 2.2"},
  {"hidden",
   "M2 6 C3.5 8.5 5.5 9.75 8 9.75 C10.5 9.75 12.5 8.5 14 6 S M4.5 9.2 L3.4 "
   "11 M8 10 L8 12.25 M11.5 9.2 L12.6 11"},
  {"clear",
   "F M2 2 L5 2 L5 5 L2 5 Z M8 2 L11 2 L11 5 L8 5 Z M5 5 L8 5 L8 8 L5 8 Z "
   "M11 5 L14 5 L14 8 L11 8 Z M2 8 L5 8 L5 11 L2 11 Z M8 8 L11 8 L11 11 L8 "
   "11 Z M5 11 L8 11 L8 14 L5 14 Z M11 11 L14 11 L14 14 L11 14 Z"},
  {"paint",
   "M14 2 L8.5 8 F M7 7.2 C4.6 7 4.4 9.2 4.1 10.6 C3.8 11.9 3 12.8 1.8 13.2 "
   "C4.8 14.6 9.2 13.6 9 9.4 Z"},
  {"place",
   "M8 2 L8 14 M2 8 L14 8 S M6 4 L8 2 L10 4 M6 12 L8 14 L10 12 M4 6 L2 8 L4 "
   "10 M12 6 L14 8 L12 10"},
  {"locked",
   "M5 7 L5 5 A 8 5 3 3 180 360 L11 7 F M3 7 L13 7 L13 14 L3 14 Z M7.25 9.5 "
   "L8.75 9.5 L8.75 11.75 L7.25 11.75 Z"},
  {"unlocked",
   "M5 7 L5 4.75 A 8 4.75 3 3 180 345 S M3.5 7.5 L12.5 7.5 L12.5 13.5 L3.5 "
   "13.5 Z"},
  {"mask", "M2 3.5 L14 3.5 L14 12.5 L2 12.5 Z F O 8 8 2.75 2.75"},
  {"adjust", "O 8 8 5.75 5.75 F A 8 8 5.75 5.75 90 270 Z"},
  {"folder", "M2 12.5 L2 3.5 L6 3.5 L7.5 5.5 L14 5.5 L14 12.5 Z"},
  {"new", "M2.5 2.5 L13.5 2.5 L13.5 13.5 L2.5 13.5 Z S M8 5 L8 11 M5 8 L11 8"},
  {"delete",
   "M2.5 4.5 L13.5 4.5 M6 4.5 L6 2.25 L10 2.25 L10 4.5 S M4 4.5 L4.75 13.75 "
   "L11.25 13.75 L12 4.5 S M6.75 7.25 L6.9 11 M9.25 7.25 L9.1 11"},
  {"clip",
   "M12.5 3.5 L8.5 3.5 C6.5 3.5 5.5 4.5 5.5 6.5 L5.5 12.5 S M2.5 9.75 L5.5 "
   "12.75 L8.5 9.75"},
  {"crossed", "M3 3 L13 13 M13 3 L3 13"},
  {"fold", "M6 4 L10 8 L6 12"},
  {"unfold", "M4 6 L8 10 L12 6"},
  {"effect",
   "F5 M5.5 5.5 L14 5.5 L14 14 L5.5 14 Z K M2 2 L11 2 L11 11 L2 11 Z S M2.5 "
   "2.5 L10.5 2.5 L10.5 10.5 L2.5 10.5 Z"},
};

const Flag filed = VIEWS::MARKS::offer(DRAWINGS);

}  // namespace
