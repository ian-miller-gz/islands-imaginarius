// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../session.hpp"
#include "views.frame.hpp"
#include "views.rulers.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Guide;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "guides.owed";

struct Owed {
  Whole document = 0;
  Vector<Guide> guides;
  String act;
};
Owed owed;

auto single(const Vector<Guide> &guides) -> Vector<Guide> {
  Vector<Guide> kept;
  for (const Guide &one : guides)
    if (!std::ranges::contains(kept, one)) kept.push_back(one);
  return kept;
}

void settled() {
  if (::owed.document == 0 || !DOCUMENTS::ready(::owed.document)) return;
  const auto [document, guides, act] = std::exchange(::owed, {});
  const PICTURE::Picture &before = DOCUMENTS::GET::picture(document);
  PICTURE::Picture after = before;
  after.guides = guides;
  static_cast<void>(DOCUMENTS::apply(
    document, PICTURE::edit(PICTURE::NOTED, before, std::move(after), act)));
}

void closed(Whole document) {
  if (::owed.document == document) ::owed = {};
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = TURN, .turn = ::settled}) &&
  DOCUMENTS::offer({.name = ::NAME, .closed = ::closed});

}  // namespace

void PHOTO::VIEWS::RULERS::land(
  Whole document, Vector<Guide> guides, const String &act) {
  if (!DOCUMENTS::GET::stands(document)) return;
  ::owed = {document, ::single(guides), act};
  ::settled();
}

