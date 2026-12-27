// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.recent.facts.hpp"

#include <memory>
#include <utility>

#include "../convert.hpp"
#include "../disk.hpp"
#include "../journal.hpp"
#include "../work.hpp"
#include "session.recent.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;
using RECENT::Fact;

constexpr Whole HEAD = Whole{1} << 18;
constexpr Whole LYING = 5;

Vector<Fact> known;

auto sized(const Vector<Byte> &bytes) -> PICTURE::Size {
  if (JOURNAL::kept(bytes)) {
    JOURNAL::Head head;
    const Flag whole = JOURNAL::head(bytes, head) == JOURNAL::WHOLE;
    return whole ? head.size : PICTURE::Size{};
  }
  const CONVERT::HEAD::Head head = CONVERT::HEAD::read(bytes);
  if (head.turn >= ::LYING) return {head.h, head.w};
  return {head.w, head.h};
}

struct Looking {
  Vector<String> paths;
  Whole at = 0;
  Vector<Fact> facts;
};

auto turned(Looking &looking) -> Flag {
  if (looking.at == looking.paths.size()) return true;
  Fact fact;
  if (RECENT::read(looking.paths[looking.at++], fact))
    looking.facts.push_back(std::move(fact));
  return false;
}

}  // namespace

auto PHOTO::SESSION::RECENT::read(const String &path, Fact &fact) -> Flag {
  DISK::Stand stand;
  Vector<Byte> bytes;
  if (DISK::stand(path, stand) != DISK::DONE || stand.folder) return false;
  if (DISK::head(path, bytes, ::HEAD) != DISK::DONE) return false;
  fact = {path, ::sized(bytes)};
  return true;
}

void PHOTO::SESSION::RECENT::look() {
  const auto looking = std::make_shared<Looking>(Looking{GET::paths(), 0, {}});
  WORK::SAVES::ask(
    {.turn = [looking] { return ::turned(*looking); },
     .land = [looking] { ::known = std::move(looking->facts); },
     .drop = nullptr,
     .spare = true});
}

auto PHOTO::SESSION::RECENT::GET::facts() -> const Vector<Fact> & {
  return ::known;
}
