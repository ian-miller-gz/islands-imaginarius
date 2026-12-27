// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "journal.parts.hpp"
#include "journal.pen.owed.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::JOURNAL;

void turned(Pen &pen, Bytes &out) {
  BYTES::raw(out, pen.record.data(), pen.record.size());
  pen.record.clear();
  pen.owed.clear();
  pen.next = 0;
  if (pen.acts.empty()) return;
  std::erase_if(
    pen.known, [](const auto &one) { return one.second.tile.expired(); });
  const auto act = std::move(pen.acts.front());
  pen.acts.pop_front();
  std::visit([&pen](const auto &one) { PARTS::made(pen, one); }, act);
}

auto begun(
  Flag journal, const Head &head, const PICTURE::Picture &picture,
  Whole standing) -> Pen {
  Pen pen;
  Bytes body;
  RECORD::open(pen.record, journal);
  RECORD::head(body, head);
  RECORD::add(pen.record, RECORD::HEAD, body);
  add(pen, Walk{head.began, standing, picture});
  return pen;
}

}  // namespace

auto PHOTO::JOURNAL::begin(
  const Head &head, const PICTURE::Picture &picture, Whole standing) -> Pen {
  return ::begun(true, head, picture, standing);
}

auto PHOTO::JOURNAL::whole(
  const PICTURE::Picture &picture, const Head &head, Whole standing) -> Pen {
  return ::begun(false, head, picture, standing);
}

void PHOTO::JOURNAL::add(Pen &pen, Step step) {
  pen.acts.emplace_back(std::move(step));
}

void PHOTO::JOURNAL::add(Pen &pen, Walk walk) {
  pen.acts.emplace_back(std::move(walk));
}

auto PHOTO::JOURNAL::turn(Pen &pen, Bytes &out, Whole tiles, const Share *share)
  -> Flag {
  while (!pen.record.empty() || !pen.acts.empty()) {
    const Whole count = std::min(tiles, pen.owed.size() - pen.next);
    if (!PARTS::owed(pen, out, count, share)) return false;
    tiles -= count;
    if (pen.next < pen.owed.size()) return false;
    ::turned(pen, out);
  }
  return true;
}
