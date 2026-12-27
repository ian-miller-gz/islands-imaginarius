// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include "path.text.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

constexpr std::string_view LETTERS = "MLCZIO", LONE = "ZIO";

auto told(Reading &reading) -> Flag {
  skip(reading);
  return reading.at == reading.end || LETTERS.contains(*reading.at);
}

auto step(Reading &reading) -> Flag {
  char letter = *reading.at++;
  if (letter != 'M' && !reading.open) return false;
  if (letter == 'I' && reading.path.lines.back().knots.size() > 1) return false;
  if (!taken(reading, letter)) return false;
  if (letter == 'O') reading.open = false;
  if (LONE.contains(letter)) return ::told(reading);
  if (letter == 'M') letter = 'L';
  while (!::told(reading))
    if (reading.knots > KNOTS || !taken(reading, letter)) return false;
  return true;
}

}  // namespace

auto PHOTO::PATH::read(const String &text) -> std::optional<Path> {
  Reading reading{text.data(), text.data() + text.size(), {}};
  if (!::told(reading)) return std::nullopt;
  while (reading.at != reading.end)
    if (!::step(reading) || reading.knots > KNOTS) return std::nullopt;
  for (Line &line : reading.path.lines)
    for (Knot &knot : line.knots) knot.smooth = aligned(knot);
  return std::move(reading.path);
}
