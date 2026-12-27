// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../disk.hpp"
#include "options.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot AREA = "Paint";
constexpr std::string_view DIGITS = "0123456789", SHIFTED = ")!@#$%^&*(";
constexpr Whole RANK = 50;

SHEET::Digits digits[2];

template <SHEET::Role ROLE, Integer TURNS>
auto turned() -> Flag {
  return OPTIONS::turn(ROLE, TURNS);
}

auto row(STRING::Hot act, Char sign) -> KEYS::Row {
  return {
    .area = ::AREA,
    .act = act,
    .chord = {.code = Whole(sign)},
    .repeats = true};
}

auto given(SHEET::Role role, SHEET::Digits &digits, Whole digit) -> Flag {
  return OPTIONS::give(
    role, SHEET::typed(digits, digit, DISK::GET::clock()));
}

auto heard(const KEYS::Chord &struck, Flag repeated) -> HEARING::Answer {
  const Flag plain = struck.action == INPUT::KEYS::TEXT && !struck.control &&
                     !struck.alt && struck.code < 128;
  if (!plain || HEARING::GET::silent()) return HEARING::PASSED;
  const Whole digit = ::DIGITS.find(Char(struck.code));
  const Whole other = ::SHIFTED.find(Char(struck.code));
  const Flag opaque = digit != std::string_view::npos;
  if (!opaque && other == std::string_view::npos) return HEARING::PASSED;
  if (repeated) return HEARING::TAKEN;
  const Flag taken = opaque
                       ? ::given(SHEET::OPACITY, ::digits[0], digit)
                       : ::given(SHEET::FLOW, ::digits[1], other);
  return taken ? HEARING::TAKEN : HEARING::PASSED;
}

const Flag filed =
  HEARING::offer(
    HEARING::Act{::row("Larger tip", ']'), ::turned<SHEET::SIZE, 1>}) &&
  HEARING::offer(
    HEARING::Act{::row("Smaller tip", '['), ::turned<SHEET::SIZE, -1>}) &&
  HEARING::offer(
    HEARING::Act{::row("Harder tip", '}'), ::turned<SHEET::HARDNESS, 1>}) &&
  HEARING::offer(
    HEARING::Act{::row("Softer tip", '{'), ::turned<SHEET::HARDNESS, -1>}) &&
  HEARING::offer(
    HEARING::Gate{.name = "digits", .rank = ::RANK, .hear = ::heard});

}  // namespace
