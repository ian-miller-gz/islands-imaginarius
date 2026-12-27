// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../composite.hpp"
#include "psd.effects.hpp"
#include "psd.read.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole NUMBER = 4;

constexpr std::string_view BENDS[] = {
  "levl", "curv", "brit", "CgEd", "blnc", "hue ", "hue2", "selc", "thrs",
  "nvrt", "post", "expA", "vibA", "blwh", "phfl", "mixr", "clrL", "grdm"};

constexpr std::string_view LOSSES[] = {
  "TySh", "tySh", "GdFl", "PtFl", "vmsk", "vsms", "vscg", "SoLd",
  "SoLE", "PlLd", "plLd", "FMsk", "FEid", "artb", "artd", "abdd"};

constexpr std::string_view OUTLINES[] = {"vmsk", "vsms", "vscg"};

void sectioned(Entry &entry, Body body) {
  entry.section = whole(body, ::NUMBER);
  if (left(body) < 2 * ::NUMBER) return;
  static_cast<void>(raw(body, ::NUMBER));
  const String key = text(body, ::NUMBER);
  const auto &modes = COMPOSITE::modes();
  const auto *mode = std::ranges::find(modes, key, &COMPOSITE::Mode::key);
  if (mode != modes.end()) entry.facts.blend = mode->blend;
}

void locked(PICTURE::Facts &facts, Body body) {
  const Whole marks = whole(body, ::NUMBER);
  facts.locked = (marks & ALL) != 0;
  facts.clear = !facts.locked && (facts.clear || (marks & CLEAR) != 0);
  facts.paint = !facts.locked && (marks & PAINT) != 0;
  facts.place = !facts.locked && (marks & PLACE) != 0;
}

void ruled(Entry &entry, const Trade &trade, Body body) {
  Taken taken = trade.made(body);
  if (!taken.rule || (entry.rule && (taken.near || !entry.near))) return;
  entry.rule = std::move(taken.rule);
  entry.near = taken.near;
}

void styled(Entry &entry, const String &key, Body body) {
  if (key == "lrFX") entry.old = true;
  if (key != "lfx2" && key != "lmfx") return;
  EFFECTS::Read read = EFFECTS::read(body);
  entry.styled = true;
  entry.lost = entry.lost || read.lost;
  if (entry.effects.empty()) entry.effects = std::move(read.rules);
}

}  // namespace

void PHOTO::PSD::blocked(Entry &entry, const String &key, Body body) {
  if (const Trade *one = trade(key)) ::ruled(entry, *one, body);
  entry.bent = entry.bent || std::ranges::contains(::BENDS, key);
  entry.lost = entry.lost || std::ranges::contains(::LOSSES, key);
  entry.cut = entry.cut || std::ranges::contains(::OUTLINES, key);
  ::styled(entry, key, body);
  if (key == "SoCo" && !entry.rule) entry.lost = true;
  if (key == "lsct" || key == "lsdk") ::sectioned(entry, body);
  if (key == "lspf") ::locked(entry.facts, body);
  if (key == "iOpa") entry.facts.fill = PICTURE::Channel(whole(body, 1));
  if (key == "knko" && whole(body, 1) != 0) entry.lost = true;
  if (key == "clbl" && whole(body, 1) == 0) entry.lost = true;
  if (key != "luni") return;
  if (const String name = wide(body); body.good) entry.facts.name = name;
}
