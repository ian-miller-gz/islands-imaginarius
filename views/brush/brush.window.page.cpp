// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../text.hpp"
#include "brush.window.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot BOARD = "  graph nib.tips ", HEAD = "panel nib ";
constexpr STRING::Hot READY =
  "    button {0} style=row x={1:g} y={2:g} w={3:g} h={4:g}\n"
  "      label {0}.size style=muted size=12 x={5:g} y=29 w={6:g} h=13 "
  "text=\"{7:g}\"\n"
  "    label {0}.hint visible=false text=\"{8}\"\n";
constexpr Float SIGN = 6.0f;

const SHEET::Field SPACING{.id = "spacing", .most = 1000, .bend = 3};
const SHEET::Field ANGLE{.id = "angle", .least = -180, .most = 180};
const SHEET::Field ROUND{.id = "roundness", .least = 1, .resting = 100};
const SHEET::Field TIPS{
  .id = "tips", .kind = SHEET::BOARD, .deep = 2 * BRUSH::ROW};
const SHEET::Field SAMPLE{.id = "sample", .kind = SHEET::BOARD, .deep = 48};

const SHEET::Sheet SOFT{
  .name = BRUSH::WINDOW,
  .title = "nib.title",
  .fields = {
    OWN::FIELDS::size(), OWN::FIELDS::hardness(), ::SPACING, ::ANGLE, ::ROUND,
    ::TIPS, ::SAMPLE}};
const SHEET::Sheet HARD{
  .name = BRUSH::WINDOW,
  .title = "nib.title",
  .fields = {
    OWN::FIELDS::size(), ::SPACING, ::ANGLE, ::ROUND, ::TIPS, ::SAMPLE}};

auto buttons() -> String {
  String made;
  for (Whole each = 0; each < BRUSH::ready().size(); ++each) {
    const String id = BRUSH::button(each);
    const Float size = BRUSH::ready()[each].tip.size;
    const Float wide = Float(std::format("{:g}", size).size()) * ::SIGN;
    made += std::format(
      ::READY, id, Float(each % BRUSH::ACROSS) * BRUSH::CELL,
      Float(each / BRUSH::ACROSS) * BRUSH::ROW, BRUSH::CELL, BRUSH::ROW,
      (BRUSH::CELL - wide) / 2.0f, wide + 2.0f, size,
      PHOTO::TEXT::get(id + ".hint"));
  }
  return made;
}

}  // namespace

auto PHOTO::VIEWS::BRUSH::sheet(Flag hard) -> const SHEET::Sheet & {
  return hard ? ::HARD : ::SOFT;
}

auto PHOTO::VIEWS::BRUSH::button(Whole ready) -> STRING::Hot {
  return VALUES::kept(String("nib.") + BRUSH::ready()[ready].name);
}

auto PHOTO::VIEWS::BRUSH::page(Flag hard) -> String {
  String made =
    SHEET::page(sheet(hard), {.headed = true}, VIEWS::TEXT::said);
  const String own = ::HEAD;
  made.replace(made.find(own), own.size(), String("panel ") + PANEL + " ");
  made.insert(made.find('\n', made.find(::BOARD)) + 1, ::buttons());
  return made;
}
