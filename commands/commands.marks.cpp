// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../icons.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
namespace GETS = VIEWS::MARKS::GET;

constexpr Whole SIDES[] = {16, 24, 32};
constexpr Whole COLUMNS = 6, WIDE = 104, DEEP = 48, AIR = 8, DRESSES = 2;
constexpr Colour GROUNDS[] = {{251, 246, 234, 255}, {58, 42, 34, 255}};
constexpr Colour INKS[] = {{0, 0, 0, 255}, {245, 236, 218, 255}};

struct Sheet {
  Size size;
  Vector<Colour> pixels;
};

auto blank(Whole count) -> Sheet {
  const Whole rows = (count + ::COLUMNS - 1) / ::COLUMNS;
  Sheet sheet{{::COLUMNS * ::WIDE * ::DRESSES, rows * ::DEEP}, {}};
  for (Whole at = 0; at < sheet.size.w * sheet.size.h; ++at)
    sheet.pixels.push_back(::GROUNDS[at % sheet.size.w / ::WIDE % ::DRESSES]);
  return sheet;
}

void lay(Sheet &sheet, STRING::Hot paths, Whole side, Whole corner) {
  const Whole dress = corner % sheet.size.w / ::WIDE % ::DRESSES;
  const Vector<Byte> inks = ICONS::drawn(paths, side);
  for (Whole at = 0; at < inks.size(); ++at) {
    Colour ink = ::INKS[dress];
    ink.alpha = Channel(inks[at]);
    Colour &pixel = sheet.pixels[corner + at / side * sheet.size.w + at % side];
    pixel = over(ink, pixel);
  }
}

void laid(Sheet &sheet, STRING::Hot paths, Whole number) {
  const Whole row = number / ::COLUMNS, column = number % ::COLUMNS;
  for (Whole dress = 0; dress < ::DRESSES; ++dress) {
    Whole x = (column * ::DRESSES + dress) * ::WIDE;
    for (const Whole side : ::SIDES) {
      const Whole y = row * ::DEEP + (::DEEP - side) / 2;
      ::lay(sheet, paths, side, y * sheet.size.w + x + ::AIR);
      x += side + ::AIR;
    }
  }
}

void opened(SHELL::Session &session) {
  const auto &drawings = GETS::drawings();
  Sheet sheet = ::blank(drawings.size());
  for (Whole number = 0; number < drawings.size(); ++number)
    ::laid(sheet, drawings[number].paths, number);
  Picture picture = PICTURE::create(sheet.size);
  picture.layers[0].tiles = tiles(sheet.size, sheet.pixels);
  SESSION::DOCUMENTS::open(picture, {});
  session.print("marks " + std::to_string(drawings.size()));
}

const Flag offered = COMMANDS::offer(
  {"marks", "", "Opens a picture of the interface's marks", ::opened});

}  // namespace
