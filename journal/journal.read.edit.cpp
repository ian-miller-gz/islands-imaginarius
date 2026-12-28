// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "journal.limits.hpp"
#include "journal.read.records.hpp"
#include "journal.taken.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;
using HISTORY::Entry;
using HISTORY::History;
using PICTURE::Edit;

constexpr Wide FAR = PICTURE::FRAME::FAR;

auto corner(BYTES::Body &body, PICTURE::Kind kind) -> PICTURE::Cell {
  if (kind != PICTURE::FRAMED) return {};
  const Wide x = Wide(BYTES::integer(body, ::FAR));
  return {x, Wide(BYTES::integer(body, ::FAR))};
}

void added(Reading &reading, Edit edit, Whole number, Whole base) {
  History &history = reading.read.history;
  auto &entries = history.entries;
  for (Whole place = history.done; place < entries.size(); ++place)
    reading.held -= entries[place].bytes;
  entries.resize(history.done);
  entries.push_back({std::move(edit), number, 0});
  entries.back().bytes = HISTORY::weight(entries.back().edit);
  reading.held += entries.back().bytes;
  if (base > history.base) {
    const auto kept = std::ranges::find_if(
      entries, [base](const Entry &one) { return one.number > base; });
    for (auto gone = entries.begin(); gone != kept; ++gone)
      reading.held -= gone->bytes;
    entries.erase(entries.begin(), kept);
    history.base = base;
  }
  history.done = entries.size();
  history.next = number + 1;
  ++history.count;
}

}  // namespace

auto PHOTO::JOURNAL::RECORD::edited(Reading &reading, BYTES::Body &body)
  -> Flag {
  PHOTO::PICTURE::Picture before = reading.read.picture;
  const Whole next = std::max<Whole>(reading.read.history.next, 1);
  static_cast<void>(BYTES::integer(body, LIMIT::TIME));
  const Whole number = BYTES::whole(body, next, LIMIT::NUMBER - 1);
  const Whole base = BYTES::whole(body, 0, number == 0 ? 0 : number - 1);
  const auto kind = PHOTO::PICTURE::Kind(
    BYTES::whole(body, PHOTO::PICTURE::LAID, PHOTO::PICTURE::NOTED));
  String act = BYTES::text(body, LIMIT::ACT);
  const PHOTO::PICTURE::Cell corner = ::corner(body, kind);
  PARTS::aim(before, BYTES::whole(body, 0, LIMIT::NUMBER));
  PARTS::Taking taking{reading, body, PARTS::known(before)};
  auto after = PARTS::taken(taking, before);
  if (!BYTES::spent(body)) return false;
  reading.fresh.clear();
  reading.read.picture = after;
  taking.known = {};
  ::added(
    reading,
    {kind, std::move(before), std::move(after), corner, std::move(act)}, number,
    base);
  return true;
}
