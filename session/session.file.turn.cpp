// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "session.file.internal.hpp"
#include "session.guard.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;
using namespace PHOTO::SESSION::FILING;

auto titled() -> String {
  const String &unnamed = standing().unnamed;
  return unnamed.empty() ? unnamed : FILING::GET::free(unnamed);
}

void opened(Whole document) {
  const Flag bare = DOCUMENTS::GET::document(document).origin.name.empty();
  standing().documents.push_back({document, bare ? ::titled() : "", ""});
}

void closed(Whole document) {
  std::erase_if(standing().documents, [document](const Known &one) {
    return one.document == document;
  });
  std::erase_if(standing().waiting, [document](const Asked &one) {
    return one.document == document;
  });
}

const Flag filed =
  DOCUMENTS::offer({.name = "file", .opened = ::opened, .closed = ::closed});

}  // namespace

auto PHOTO::SESSION::FILING::standing() -> Standing & {
  static Standing standing;
  return standing;
}

auto PHOTO::SESSION::FILING::known(Whole document) -> Known * {
  Vector<Known> &all = standing().documents;
  const auto found = std::ranges::find(all, document, &Known::document);
  return found == all.end() ? nullptr : &*found;
}

void PHOTO::SESSION::FILING::begin(Kind kind) { ++standing().working[kind]; }

void PHOTO::SESSION::FILING::land(const Landed &landed) {
  end(landed.kind);
  standing().coming.push_back(landed);
}

void PHOTO::SESSION::FILING::end(Kind kind) { --standing().working[kind]; }

void PHOTO::SESSION::FILING::turn() {
  standing().landed = std::exchange(standing().coming, {});
}

void PHOTO::SESSION::FILING::unnamed(const String &name) {
  standing().unnamed = name;
  for (Known &one : standing().documents)
    if (GET::name(one.document).empty()) one.title = ::titled();
}

void PHOTO::SESSION::FILING::grounded(const String &name) {
  standing().ground = name;
}

auto PHOTO::SESSION::FILING::GET::landed() -> const Vector<Landed> & {
  return standing().landed;
}

auto PHOTO::SESSION::FILING::GET::working(Kind kind) -> Whole {
  return standing().working[kind];
}

auto PHOTO::SESSION::FILING::GET::saving(Whole document) -> Flag {
  return std::ranges::contains(standing().saving, document);
}

auto PHOTO::SESSION::FILING::GET::unsaved(Whole document) -> Flag {
  if (!DOCUMENTS::GET::stands(document)) return false;
  const GUARD::Own own = GUARD::GET::own(document);
  const auto &history = DOCUMENTS::GET::document(document).history;
  return own.worked || HISTORY::standing(history) != own.standing;
}
