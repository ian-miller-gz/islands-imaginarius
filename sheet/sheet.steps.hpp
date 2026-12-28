// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.hpp"

namespace PHOTO::SHEET {

auto spans(const Field &field) -> Flag;

auto along(const Field &field, Float value) -> Float;

auto valued(const Field &field, Float along) -> Float;

auto stepped(const Field &field, Float value, Wide turns) -> Float;

auto sized(Float size, Wide turns) -> Float;

struct Digits {
  Float when = -1;
  Whole first = 0;
};

auto typed(Digits &digits, Whole digit, Float now) -> Float;

}  // namespace PHOTO::SHEET
