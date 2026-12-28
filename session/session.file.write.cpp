// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../work.hpp"
#include "session.file.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION::FILING;

auto barred(const Saving &saving) -> Answer {
  DISK::Stand found;
  if (DISK::stand(saving.own, found) != DISK::DONE) return DONE;
  if (found.folder) return UNWRITABLE;
  if (saving.asked.replace) return DONE;
  if (!saving.had || !saving.same) return STANDS;
  const Flag alike =
    found.size == saving.known.size && found.time == saving.known.time;
  return alike ? DONE : CHANGED;
}

auto begun(Saving &saving) -> Flag {
  saving.begun = true;
  saving.answer = ::barred(saving);
  if (saving.answer != DONE) return true;
  saving.beside = beside(saving.own);
  saving.answer = answered(saving.beside.answer);
  return saving.answer != DONE;
}

}  // namespace

auto PHOTO::SESSION::FILING::turn(Saving &saving) -> Flag {
  if (!saving.begun) return ::begun(saving);
  JOURNAL::Bytes bytes;
  const JOURNAL::Share share = WORK::SAVES::share;
  const Flag last = JOURNAL::turn(saving.pen, bytes, JOURNAL::SHARED, &share);
  DISK::Answer answer = DISK::add(saving.beside, bytes);
  if (answer == DISK::DONE && !last) return false;
  if (answer == DISK::DONE)
    answer = DISK::done(saving.beside, true);
  else
    DISK::drop(saving.beside);
  if (answer == DISK::DONE) answer = DISK::stand(saving.own, saving.stand);
  saving.answer = answered(answer);
  return true;
}
