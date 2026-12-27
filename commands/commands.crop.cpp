// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "crop";
constexpr STRING::Hot BOX = "crop box <middle x> <middle y> <w> <h> [<angle>]";
constexpr Whole FIRST = 2, COUNT = 4;

void told(SHELL::Session &session) {
  if (VIEWS::CROP::GET::document() == 0)
    return COMMANDS::refused(session, "no box stands");
  const auto &[middle, w, h, angle] = VIEWS::CROP::GET::crop();
  session.print(
    std::format(
      "crop {:.2f},{:.2f} size {:.2f}x{:.2f} angle {:.2f} cuts {}", middle.x,
      middle.y, w, h, angle, VIEWS::CROP::GET::cuts() ? "yes" : "no"));
}

void boxed(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Whole count = said.size() - ::FIRST;
  if (count != ::COUNT && count != ::COUNT + 1)
    return COMMANDS::refused(session, ::BOX);
  const auto number = [&](Whole at) {
    return double(STRING::number<Float>(said[::FIRST + at], 0.0f));
  };
  if (number(2) < 1 || number(3) < 1) return COMMANDS::refused(session, ::BOX);
  const double angle = count > ::COUNT ? number(::COUNT) : 0;
  VIEWS::CROP::change(
    VIEWS::CROP::Crop{{number(0), number(1)}, number(2), number(3), angle});
  ::told(session);
}

template <auto (*ACT)()->Flag>
void ended(SHELL::Session &session) {
  if (!ACT()) COMMANDS::refused(session, "nothing to crop");
}

const Flag filed =
  COMMANDS::offer({::NAME, "", "Prints the box of the crop", ::told}) &&
  COMMANDS::offer({::NAME, "box", ::BOX, ::boxed}) &&
  COMMANDS::offer(
    {::NAME, "apply", "Crops to the box", ::ended<VIEWS::CROP::apply>}) &&
  COMMANDS::offer(
    {::NAME, "cancel", "Lets the box go", ::ended<VIEWS::CROP::cancel>});

}  // namespace
