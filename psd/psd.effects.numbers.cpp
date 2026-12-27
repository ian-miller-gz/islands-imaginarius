// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <string_view>

#include "../composite.hpp"
#include "psd.effects.read.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;
using EFFECTS::Stated;

constexpr Float ROUNDED = 0.5f;

auto told(const Stated &stated, const String &path) -> String {
  const auto found = stated.words.find(path);
  return found == stated.words.end() ? String() : found->second;
}

auto blended(const String &word) -> Whole {
  const auto &names = EFFECTS::modes();
  const auto at = std::ranges::find(names, std::string_view(word));
  if (at != names.end()) return Whole(at - names.begin());
  if (word == "normal") return PICTURE::NORMAL;
  const auto &modes = COMPOSITE::modes();
  const auto *mode = std::ranges::find(modes, word, &COMPOSITE::Mode::key);
  return mode == modes.end() || mode->blend == PICTURE::PASS
           ? NONE
           : Whole(mode->blend);
}

auto coloured(const Stated &stated, const String &path, Numbers &all) -> Flag {
  Whole at = EFFECTS::coloured(all);
  for (const STRING::Hot lane : EFFECTS::LANES) {
    const auto found = stated.terms.find(path + "Clr /" + lane);
    if (found == stated.terms.end()) return false;
    all.values[at++] = Float(found->second);
  }
  return true;
}

auto held(Numbers &all) -> Flag {
  const SHEET::Values own = all.values;
  all.values = SHEET::held(all.row->sheet, std::move(all.values));
  return std::ranges::equal(own, all.values, [](Float one, Float other) {
    return std::abs(one - other) <= ::ROUNDED;
  });
}

}  // namespace

auto PHOTO::PSD::EFFECTS::made(
  const Stated &stated, const Effect &effect, const String &path) -> Taken {
  Numbers all = PSD::numbers(effect.recipe);
  if (all.row == nullptr || !::coloured(stated, path, all)) return {};
  const Whole mode = ::blended(::told(stated, path + "Md  "));
  set(all, "mode", Float(mode == NONE ? Whole(PICTURE::NORMAL) : mode));
  set(all, "opacity", Float(PSD::number(stated.terms, path + "Opct")));
  set(all, "shown", Float(PSD::number(stated.terms, path + "enab")));
  for (const auto &[field, term, unit] : effect.measures)
    set(all, field, Float(PSD::number(stated.terms, path + term)));
  const auto *side = std::ranges::find(
    EFFECTS::SIDES, std::string_view(::told(stated, path + "Styl")));
  if (side != std::end(EFFECTS::SIDES))
    set(all, "position", Float(side - std::begin(EFFECTS::SIDES)));
  const Flag whole = ::held(all) && mode != NONE &&
                     PSD::number(stated.terms, path + "Nose") == 0;
  return {PSD::made(std::move(all)), !whole};
}
