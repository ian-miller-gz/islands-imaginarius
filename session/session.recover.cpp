// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>
#include <utility>

#include "../work.hpp"
#include "session.recover.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;
using namespace PHOTO::SESSION::RECOVER;

void landed(Looking &looking) {
  Standing &all = standing();
  if (--all.looks > 0) return;
  all.entries = std::move(looking.entries);
  std::erase_if(all.entries, [&](const Entry &one) {
    return std::ranges::contains(all.taken, one.file);
  });
  all.ready = true;
}

}  // namespace

auto PHOTO::SESSION::RECOVER::standing() -> Standing & {
  static Standing standing;
  return standing;
}

void PHOTO::SESSION::RECOVER::look() {
  static Flag looked = false;
  Standing &all = standing();
  const auto looking = std::make_shared<Looking>();
  looking->folder = GUARD::GET::folder();
  looking->known = all.entries;
  looking->first = !std::exchange(looked, true);
  ++all.looks;
  WORK::SAVES::ask(
    {.turn = [looking] { return RECOVER::turn(*looking); },
     .land = [looking] { ::landed(*looking); },
     .drop = nullptr});
}

void PHOTO::SESSION::RECOVER::drop(const String &path) {
  for (const Whole entry : GET::offered(path)) {
    Entry &one = standing().entries[entry];
    if (GUARD::answer(one.file, JOURNAL::DISCARDED) == DISK::DONE)
      one.cause = JOURNAL::DISCARDED;
  }
  look();
}

auto PHOTO::SESSION::RECOVER::GET::entries() -> const Vector<Entry> & {
  return standing().entries;
}

auto PHOTO::SESSION::RECOVER::GET::ready() -> Flag { return standing().ready; }

auto PHOTO::SESSION::RECOVER::GET::offered(const String &path)
  -> Vector<Whole> {
  const Vector<Entry> &entries = standing().entries;
  const String own = path.empty() ? path : DISK::followed(path);
  Vector<Whole> offered;
  for (Whole entry = 0; entry < entries.size(); ++entry) {
    const Entry &one = entries[entry];
    if (!waits(one)) continue;
    if (path.empty() || one.path == path || DISK::followed(one.path) == own)
      offered.push_back(entry);
  }
  return offered;
}
