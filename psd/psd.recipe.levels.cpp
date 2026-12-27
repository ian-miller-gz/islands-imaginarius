// SPDX-License-Identifier: AGPL-3.0-or-later
#include "psd.rule.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole RECORDS = 29, PAGES = 4, NUMBERS = 5, VERSION = 2;
constexpr Float HUNDRED = 100;
constexpr STRING::Hot FIELDS[NUMBERS] = {
  "black", "white", "low", "high", "middle"};
constexpr std::int64_t RESTS[NUMBERS] = {0, 255, 0, 255, 100};

auto scale(Whole field) -> Float { return field + 1 == NUMBERS ? HUNDRED : 1; }

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  Block block{.key = "levl", .body = {}};
  put(block.body, VERSION, 2);
  for (Whole page = 0; page < RECORDS; ++page)
    for (Whole field = 0; field < NUMBERS; ++field)
      put(
        block.body,
        page < PAGES ? PSD::told(recipe, FIELDS[field], page, ::scale(field))
                     : RESTS[field],
        2);
  return {block};
}

auto made(Body body) -> Taken {
  if (whole(body, 2) != VERSION) return {};
  Numbers all = numbers("levels");
  for (Whole page = 0; page < PAGES; ++page)
    for (Whole field = 0; field < NUMBERS; ++field)
      set(all, FIELDS[field], Float(integer(body, 2)) / ::scale(field), page);
  return {body.good ? made(std::move(all)) : nullptr};
}

void greyed(Numbers &all) {
  const PICTURE::Recipe own{all.row->sheet.name, all.values};
  for (Whole page = 2; page < PAGES; ++page)
    for (const STRING::Hot field : FIELDS)
      set(all, field, RECIPE::told(own, field, 1), page);
}

const Flag filed = offer({"levels", "levl", ::told, ::made, ::greyed});

}  // namespace
