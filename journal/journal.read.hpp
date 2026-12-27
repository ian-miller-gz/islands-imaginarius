// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.pen.hpp"

namespace PHOTO::JOURNAL {

struct Read {
  Health health = WHOLE;
  Head head;
  PICTURE::Picture picture;
  HISTORY::History history;
  Whole good = 0;
  Whole bytes = 0;
  Pen pen;
};

struct Stored {
  Whole at = 0, end = 0;
  std::weak_ptr<const void> tile;
  Flag shade = false;
};

struct Ahead {
  Whole at = 0;
  std::shared_ptr<const void> made;
};

struct Reading {
  Bytes bytes;
  Whole at = 0;
  Flag journal = false, ended = false;
  Read read;
  Vector<Stored> tiles;
  Vector<std::shared_ptr<const void>> fresh;
  Whole held = 0;
  Vector<Ahead> ahead;
  Whole used = 0;
};

auto open(Bytes bytes) -> Reading;

auto turn(Reading &reading, Whole records, const Share *share = nullptr)
  -> Flag;

auto done(Reading &reading) -> Read;

}  // namespace PHOTO::JOURNAL
