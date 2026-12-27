// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../composite.hpp"
#include "psd.effects.hpp"
#include "psd.write.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole WORD = 4;

auto numbered(STRING::Hot key, std::int64_t value) -> Block {
  Block block{.key = key, .body = {}};
  PSD::put(block.body, value, ::WORD);
  return block;
}

auto section(Section kind, PICTURE::Blend blend) -> Block {
  Block block = ::numbered("lsct", kind);
  if (kind == BOTTOM) return block;
  PSD::put(block.body, MARK);
  PSD::put(block.body, COMPOSITE::modes()[blend].key);
  return block;
}

auto locks(const PICTURE::Facts &facts) -> Whole {
  if (facts.locked) return Whole(ALL) | CLEAR | PAINT | PLACE;
  return (facts.clear ? CLEAR : 0) | (facts.paint ? PAINT : 0) |
         (facts.place ? PLACE : 0);
}

auto named(const String &name) -> Block {
  Block block{.key = "luni", .body = {}};
  wide(block.body, name);
  return block;
}

}  // namespace

auto PHOTO::PSD::blocks(const String &bottom) -> Vector<Block> {
  return {::named(bottom), ::section(BOTTOM, PICTURE::NORMAL)};
}

auto PHOTO::PSD::blocks(
  const PICTURE::Layer &layer, const PICTURE::Facts &facts) -> Vector<Block> {
  Vector<Block> made;
  if (const Trade *one = trade(layer.rule);
      one != nullptr && layer.form != PICTURE::GROUP)
    made = one->told(*layer.rule);
  if (!layer.effects.empty()) made.push_back(EFFECTS::told(layer.effects));
  made.push_back(::named(facts.name));
  made.push_back(::numbered("lyid", std::int64_t(layer.number)));
  if (facts.fill != PALETTE::WHOLE)
    made.push_back(::numbered("iOpa", Integer(facts.fill) << 24));
  made.push_back(::numbered("lspf", std::int64_t(::locks(facts))));
  if (layer.form == PICTURE::GROUP)
    made.push_back(::section(OPENED, facts.blend));
  return made;
}
