// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <memory>

#include "../cartridge.hpp"
#include "composite.lay.hpp"
#include "composite.sheet.internal.hpp"

namespace {
using namespace PHOTO;

auto seen(const COMPOSITE::Amount &alpha) -> Flag {
  constexpr Float LEAST = 0.5f / PALETTE::WHOLE;
  Whole count = 0;
  for (const Float one : alpha) count += one >= LEAST ? 1 : 0;
  return count > 0;
}

}  // namespace

auto PHOTO::COMPOSITE::stored(const Buffer &buffer) -> PICTURE::Tile {
  auto made = std::make_shared_for_overwrite<PICTURE::Pixels>();
  Flag any = false;
  for (Whole part = 0; part < buffer.strips.size(); ++part) {
    PICTURE::Strip strip = buffer.strips[part];
    straighten(strip);
    any = any || ::seen(strip.alpha);
    PICTURE::store(strip, made->data() + part * BATCH);
  }
  if (!any) return nullptr;
  return made;
}
