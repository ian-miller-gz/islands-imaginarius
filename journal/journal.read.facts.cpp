// SPDX-License-Identifier: AGPL-3.0-or-later
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#include "../recipe.hpp"
#include "journal.limits.hpp"
#include "journal.taken.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;
using BYTES::Body;

auto flag(Body &body) -> Flag { return BYTES::whole(body, 0, 1) != 0; }

auto channel(Body &body) -> PICTURE::Channel {
  return PICTURE::Channel(BYTES::whole(body, 0, PALETTE::WHOLE));
}

}  // namespace

auto PHOTO::JOURNAL::PARTS::number(Body &body) -> Float {
  Float value = 0;
  if (const Byte *at = BYTES::raw(body, sizeof(value)))
    value = std::bit_cast<Float>(
      static_cast<std::uint32_t>(BYTES::fixed(at, sizeof(value))));
  if (!std::isfinite(value)) BYTES::refuse(body);
  return body.good ? value : 0;
}

auto PHOTO::JOURNAL::PARTS::facts(Body &body) -> PICTURE::Facts {
  PICTURE::Facts facts;
  facts.name = name(body);
  facts.shown = ::flag(body);
  facts.locked = ::flag(body);
  facts.opacity = ::channel(body);
  facts.fill = ::channel(body);
  facts.blend = PICTURE::Blend(BYTES::whole(body, 0, PICTURE::PASS));
  facts.group = BYTES::whole(body, 0, LIMIT::NUMBER);
  for (Flag *one :
       {&facts.clipped, &facts.clear, &facts.paint, &facts.place, &facts.masked,
        &facts.linked})
    *one = ::flag(body);
  facts.density = ::channel(body);
  return facts;
}

auto PHOTO::JOURNAL::PARTS::rule(Taking &taking) -> PICTURE::Rule {
  Body &body = taking.body;
  const String name = BYTES::text(body, LIMIT::ACT);
  SHEET::Values values;
  for (Whole left = BYTES::whole(body, 0, LIMIT::VALUES); left > 0 && body.good;
       --left)
    values.push_back(number(body));
  Vector<String> words;
  for (Whole left = BYTES::whole(body, 0, LIMIT::WORDS); left > 0 && body.good;
       --left)
    words.push_back(BYTES::text(body, LIMIT::WORD));
  if (!body.good) return nullptr;
  return RECIPE::made(name, std::move(values), std::move(words));
}

void PHOTO::JOURNAL::PARTS::notes(Taking &taking, PICTURE::Picture &after) {
  Body &body = taking.body;
  after.dots = number(body);
  if (after.dots <= 0) BYTES::refuse(body);
  after.guides.clear();
  for (Whole left = BYTES::whole(body, 0, LIMIT::GUIDES); left > 0 && body.good;
       --left) {
    const Flag upright = ::flag(body);
    after.guides.push_back({upright, number(body)});
  }
  after.saved.clear();
  for (Whole left = BYTES::whole(body, 0, LIMIT::SAVED); left > 0 && body.good;
       --left) {
    String called = name(body);
    after.saved.push_back({std::move(called), cover(taking)});
  }
}
