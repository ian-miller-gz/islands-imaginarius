// SPDX-License-Identifier: AGPL-3.0-or-later
#include <bit>
#include <cstdint>

#include "journal.limits.hpp"
#include "journal.parts.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;

auto held(const String &name) -> String {
  Whole letters = 0, end = 0;
  for (; end < name.size(); ++end)
    if (BYTES::lead(name[end]) && ++letters > PALETTE::LETTERS) break;
  return name.substr(0, end);
}

}  // namespace

void PHOTO::JOURNAL::PARTS::name(Bytes &out, const String &name) {
  BYTES::text(out, ::held(name));
}

void PHOTO::JOURNAL::PARTS::number(Bytes &out, Float value) {
  BYTES::fixed(out, std::bit_cast<std::uint32_t>(value), sizeof(value));
}

void PHOTO::JOURNAL::PARTS::facts(Bytes &out, const PICTURE::Facts &facts) {
  name(out, facts.name);
  for (const Whole one :
       {Whole(facts.shown), Whole(facts.locked), Whole(facts.opacity),
        Whole(facts.fill), Whole(facts.blend), facts.group,
        Whole(facts.clipped), Whole(facts.clear), Whole(facts.paint),
        Whole(facts.place), Whole(facts.masked), Whole(facts.linked),
        Whole(facts.density)})
    BYTES::whole(out, one);
}

void PHOTO::JOURNAL::PARTS::rule(Making &making, const PICTURE::Rule &rule) {
  Bytes &out = making.out;
  BYTES::text(out, rule->name);
  BYTES::whole(out, rule->values.size());
  for (const Float value : rule->values) number(out, value);
  BYTES::whole(out, rule->words.size());
  for (const String &word : rule->words) BYTES::text(out, word);
}

void PHOTO::JOURNAL::PARTS::notes(
  Making &making, const PICTURE::Picture &before,
  const PICTURE::Picture &after) {
  Bytes &out = making.out;
  number(out, after.dots);
  BYTES::whole(out, after.guides.size());
  for (const auto &[upright, at] : after.guides) {
    BYTES::whole(out, Whole(upright));
    number(out, at);
  }
  BYTES::whole(out, after.saved.size());
  for (Whole each = 0; each < after.saved.size(); ++each) {
    const Flag stood = each < before.saved.size();
    name(out, after.saved[each].name);
    cover(
      making, stood ? before.saved[each].mask : nullptr,
      after.saved[each].mask);
  }
}
