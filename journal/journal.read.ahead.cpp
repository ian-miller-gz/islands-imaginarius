// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.limits.hpp"
#include "journal.read.records.hpp"
#include "journal.tile.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;

constexpr Whole HANDFUL = 8;

struct Packed {
  BYTES::Body body;
  Flag shade = false;
};

auto packed(const Reading &reading, Whole records) -> Vector<Packed> {
  Vector<Packed> all;
  RECORD::Record record;
  for (Whole at = reading.at; all.size() < records; at = record.end) {
    if (!RECORD::framed(reading.bytes, at, record)) break;
    if (record.kind != RECORD::TILE && record.kind != RECORD::SHADE) break;
    all.push_back({record.body, record.kind == RECORD::SHADE});
  }
  return all;
}

auto unpacked(const Bytes &bytes, Packed one) -> Ahead {
  static_cast<void>(BYTES::whole(one.body, 0, LIMIT::NUMBER));
  Ahead ahead{Whole(one.body.at - bytes.data()), nullptr};
  if (one.shade)
    ahead.made = JOURNAL::shade(one.body);
  else
    ahead.made = JOURNAL::tile(one.body);
  if (!BYTES::spent(one.body)) ahead.made = nullptr;
  return ahead;
}

}  // namespace

void PHOTO::JOURNAL::RECORD::ahead(
  Reading &reading, Whole records, const Share &share) {
  reading.ahead.clear();
  reading.used = 0;
  const Vector<::Packed> all = ::packed(reading, records);
  if (reading.ended || all.size() <= ::HANDFUL) return;
  reading.ahead.resize(all.size());
  const JOURNAL::Part part = [&](Whole one) {
    const Whole from = one * ::HANDFUL;
    for (Whole at = from; at < std::min(from + ::HANDFUL, all.size()); ++at)
      reading.ahead[at] = ::unpacked(reading.bytes, all[at]);
    return true;
  };
  if (!share((all.size() + ::HANDFUL - 1) / ::HANDFUL, part))
    reading.ahead.clear();
}
