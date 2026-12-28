// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../../session.hpp"
#include "shape.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SESSION::VALUES::parted;

constexpr Whole BYTE = 256, PARTS = 4;
constexpr Whole COLOURS = BYTE * BYTE * BYTE * BYTE - 1;

auto packed(const Float *from) -> Whole {
  Whole number = 0;
  for (Whole part = 0; part < PARTS; ++part)
    number = number * BYTE + Whole(std::llround(from[part]));
  return number;
}

void spread(Whole number, Float *to) {
  for (Whole part = PARTS; part-- > 0; number /= BYTE)
    to[part] = Float(number % BYTE);
}

auto most(const SHEET::Field &field) -> Whole {
  if (field.kind == SHEET::COLOUR) return COLOURS;
  if (field.kind == SHEET::TICK) return 1;
  return field.words.empty() ? Whole(field.most) : field.words.size() - 1;
}

template <const STRING::Hot &TOOL>
struct Kept {
  static auto get() -> SHEET::Values { return SHAPE::kept(TOOL); }
  static void set(const SHEET::Values &values) { SHAPE::kept(TOOL) = values; }
  static void parts(SHEET::Values &values, auto &visit) {
    const SHEET::Sheet &sheet = SHAPE::sheet(TOOL);
    for (Whole at = 0; at < sheet.fields.size(); ++at) {
      const SHEET::Field &field = sheet.fields[at];
      if (field.id == std::string_view("fill")) continue;
      Float *value = values.data() + SHEET::place(sheet, at, 0, values);
      const Flag colour = field.kind == SHEET::COLOUR;
      Whole number = colour ? ::packed(value) : Whole(std::llround(*value));
      visit(field.id, number, Whole(field.least), ::most(field));
      if (colour)
        ::spread(number, value);
      else
        *value = Float(number);
    }
  }
};

const Flag filed =
  SESSION::VALUES::offer(parted<::Kept<SHAPE::RECTANGLE>>("tool.rectangle")) &&
  SESSION::VALUES::offer(parted<::Kept<SHAPE::ELLIPSE>>("tool.ellipse")) &&
  SESSION::VALUES::offer(parted<::Kept<SHAPE::POLYGON>>("tool.polygon")) &&
  SESSION::VALUES::offer(parted<::Kept<SHAPE::LINE>>("tool.line"));

}  // namespace
