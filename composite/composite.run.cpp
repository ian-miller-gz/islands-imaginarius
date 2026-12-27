// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <memory>

#include "../cartridge.hpp"
#include "composite.lay.hpp"
#include "composite.sheet.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::COMPOSITE;
using PICTURE::Cell;
using PICTURE::Strip;

constexpr Float FULL = PALETTE::WHOLE;

auto amount(const Sheet &sheet, Whole part) -> Amount {
  const PICTURE::Channel *mask =
    sheet.mask ? sheet.mask->data() + part * BATCH : nullptr;
  return COMPOSITE::amount(mask, Float(sheet.density) / ::FULL, sheet.weight);
}

void clear(Strip &strip, Cell corner, Whole part) {
  for (Amount *plane : {&strip.red, &strip.green, &strip.blue, &strip.alpha})
    plane->fill(0);
  strip.from = {corner.x, corner.y + Integer(part * BATCH / PICTURE::SIDE)};
}

void laid(Strip &under, const Sheet &sheet, Whole part) {
  Strip top;
  PICTURE::load(sheet.tile->data() + part * BATCH, top);
  lay(under, top, ::amount(sheet, part), modes()[sheet.blend], sheet.atop);
}

void closed(Buffer *under, const Sheet &sheet, Whole part) {
  Strip &below = under[0].strips[part], &upper = under[1].strips[part];
  const Amount by = ::amount(sheet, part);
  if (under[1].saved[part]) return blend(below, upper, by);
  straighten(upper);
  lay(below, upper, by, modes()[sheet.blend], sheet.atop);
}

auto turned(
  Buffer *top, Buffer *lowest, const Sheet &sheet, Cell corner, Whole part)
  -> Buffer * {
  Strip &strip = top->strips[part];
  if (sheet.act == LAY) {
    ::laid(strip, sheet, part);
  } else if (sheet.act == ADJUST) {
    adjust(
      strip, sheet.rule->point, ::amount(sheet, part), modes()[sheet.blend]);
  } else if (sheet.act == CLOSE) {
    if (top == lowest) return top;
    ::closed(--top, sheet, part);
  } else {
    (++top)->saved[part] = sheet.act == SAVE;
    if (top->saved[part]) {
      top->strips[part] = strip;
    } else {
      ::clear(top->strips[part], corner, part);
    }
  }
  return top;
}

auto deepest(Whole depth, const Sheet *first, const Sheet *last) -> Whole {
  Whole most = depth;
  for (; first != last; ++first) {
    if (first->act == OPEN || first->act == SAVE)
      most = std::max(most, ++depth);
    if (first->act == CLOSE && depth > 1) --depth;
  }
  return most;
}

}  // namespace

void PHOTO::COMPOSITE::run(
  Buffers &buffers, const Sheet *first, const Sheet *last, Cell corner) {
  const Whole held = buffers.size(), depth = std::max<Whole>(held, 1);
  buffers.resize(::deepest(depth, first, last));
  Buffer *lowest = buffers.data(), *top = lowest;
  for (Whole part = 0; part < lowest->strips.size(); ++part) {
    if (held == 0) ::clear(lowest->strips[part], corner, part);
    top = lowest + depth - 1;
    for (const Sheet *sheet = first; sheet != last; ++sheet)
      top = ::turned(top, lowest, *sheet, corner, part);
  }
  buffers.resize(Whole(top - lowest) + 1);
}
