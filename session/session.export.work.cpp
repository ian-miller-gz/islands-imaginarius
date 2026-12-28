// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "session.export.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;
using namespace PHOTO::SESSION::EXPORT;

auto foreign(const Making &making) -> Flag {
  DISK::Stand found;
  if (making.replace || DISK::stand(making.own, found) != DISK::DONE)
    return false;
  const auto at = std::ranges::find(making.wrote, making.own, &Wrote::own);
  return at == making.wrote.end() || at->stand.size != found.size ||
         at->stand.time != found.time;
}

auto begun(Making &making) -> Flag {
  making.begun = true;
  const auto &[picture, choice, whole, sized, patches, writer, row, from] =
    making.coding;
  if (!GET::fits(sides(picture.size, choice), choice))
    return making.answer = FILING::LARGE, true;
  if (::foreign(making)) return making.answer = FILING::STANDS, true;
  making.beside = FILING::beside(making.own);
  making.answer = FILING::answered(making.beside.answer);
  return making.answer != FILING::DONE;
}

auto ended(Making &making) -> Flag {
  DISK::Answer answer = DISK::done(making.beside, true);
  if (answer == DISK::DONE) answer = DISK::stand(making.own, making.stand);
  making.answer = FILING::answered(answer);
  return true;
}

auto left(Making &making, FILING::Answer answer) -> Flag {
  DISK::drop(making.beside);
  making.answer = answer;
  return true;
}

auto coded(Making &making, Vector<Byte> &made) -> Flag {
  const WORK::Share share = [&](Whole parts, const WORK::Part &part) {
    const auto passed = [&](Whole one) { return making.halted || part(one); };
    return WORK::SAVES::share(parts, passed) && !making.halted;
  };
  return turn(making.coding, share, made, making.done);
}

}  // namespace

auto PHOTO::SESSION::EXPORT::turn(Making &making) -> Flag {
  if (making.halted) return ::left(making, FILING::HALTED);
  if (!making.begun) return ::begun(making);
  Vector<Byte> made;
  const Flag last = making.file != nullptr || ::coded(making, made);
  if (making.halted) return ::left(making, FILING::HALTED);
  if (making.file) making.done = 1.0f;
  const DISK::Answer added =
    DISK::add(making.beside, making.file ? *making.file : made);
  if (added != DISK::DONE) return ::left(making, FILING::answered(added));
  return last && ::ended(making);
}
