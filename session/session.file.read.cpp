// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../work.hpp"
#include "session.file.opening.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION::FILING;

constexpr Whole SIGNED = 64;

auto begun(Opening &opening) -> Flag {
  tell(0.0f);
  Vector<Byte> bytes;
  DISK::Answer read = DISK::stand(opening.path, opening.stand);
  if (read == DISK::DONE && opening.stand.folder) read = DISK::UNREADABLE;
  if (read == DISK::DONE) read = DISK::head(opening.path, bytes, ::SIGNED);
  if (read == DISK::DONE && !JOURNAL::kept(bytes)) return image(opening), true;
  if (read == DISK::DONE)
    read = DISK::read(opening.path, bytes, JOURNAL::LARGEST);
  opening.answer = answered(read);
  if (read == DISK::LARGE) opening.answer = DAMAGED;
  if (read != DISK::DONE) return true;
  opening.reading = JOURNAL::open(std::move(bytes));
  return false;
}

}  // namespace

auto PHOTO::SESSION::FILING::turn(Opening &opening) -> Flag {
  if (!opening.reading) return ::begun(opening);
  const JOURNAL::Share share = WORK::SAVES::share;
  const Flag ended = JOURNAL::turn(*opening.reading, JOURNAL::SHARED, &share);
  const JOURNAL::Reading &reading = *opening.reading;
  tell(Float(reading.at) / Float(std::max<Whole>(reading.bytes.size(), 1)));
  if (!ended) return false;
  JOURNAL::Read read = JOURNAL::done(*opening.reading);
  opening.answer = read.health == JOURNAL::WHOLE   ? DONE
                   : read.health == JOURNAL::NEWER ? NEWER
                                                   : DAMAGED;
  opening.picture = std::move(read.picture);
  opening.history = std::move(read.history);
  opening.number = read.head.number;
  return true;
}
