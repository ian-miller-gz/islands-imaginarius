// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "psd.effects.hpp"
#include "psd.terms.hpp"

namespace PHOTO::PSD::EFFECTS {

struct Stated {
  Terms terms;
  Words words;
};

auto made(const Stated &stated, const Effect &effect, const String &path)
  -> Taken;

}  // namespace PHOTO::PSD::EFFECTS
