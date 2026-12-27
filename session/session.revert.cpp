// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.revert.hpp"

#include <algorithm>
#include <memory>
#include <utility>

#include "../work.hpp"
#include "session.file.opening.hpp"
#include "session.guard.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;

constexpr STRING::Hot ACT = "act.revert";

struct Read {
  Whole document = 0;
  std::shared_ptr<FILE::Opening> opening;
  Flag whole = false;
};
Vector<Read> asked;

auto source(Whole document) -> String {
  const String own = FILE::GET::path(document);
  return own.empty() ? FILE::GET::image(document) : own;
}

void landed(Whole document) {
  const auto one = std::ranges::find(::asked, document, &Read::document);
  one->whole = true;
  if (one->opening->answer == FILE::DONE) return;
  FILE::land(
    {.kind = FILE::OPENED,
     .answer = one->opening->answer,
     .path = one->opening->path});
  ::asked.erase(one);
}

void laid(Whole document, FILE::Opening &opening) {
  FILE::christen(opening);
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const DOCUMENTS::Answer answer = DOCUMENTS::apply(
    document,
    PICTURE::edit(PICTURE::FRAMED, picture, std::move(opening.picture), ::ACT));
  if (answer != DOCUMENTS::LAID && answer != DOCUMENTS::SAME) return;
  GUARD::saved(
    document, HISTORY::standing(DOCUMENTS::GET::document(document).history),
    opening.image ? DISK::Stand{} : opening.stand);
}

auto settled(const Read &one) -> Flag {
  if (!one.whole) return false;
  const Flag stands = DOCUMENTS::GET::stands(one.document);
  if (stands && !DOCUMENTS::ready(one.document)) return false;
  if (stands) ::laid(one.document, *one.opening);
  FILE::end(FILE::OPENED);
  return true;
}

}  // namespace

void PHOTO::SESSION::REVERT::ask(Whole document) {
  if (!GET::able(document)) return;
  const auto opening = std::make_shared<FILE::Opening>();
  opening->path = ::source(document);
  FILE::begin(FILE::OPENED);
  ::asked.push_back({document, opening});
  WORK::SAVES::ask(
    {.turn = [opening] { return FILE::turn(*opening); },
     .land = [document] { ::landed(document); },
     .drop = nullptr});
}

void PHOTO::SESSION::REVERT::turn() { std::erase_if(::asked, ::settled); }

auto PHOTO::SESSION::REVERT::GET::able(Whole document) -> Flag {
  return DOCUMENTS::GET::stands(document) && FILE::GET::unsaved(document) &&
         !FILE::GET::saving(document) && !::source(document).empty() &&
         !std::ranges::contains(::asked, document, &Read::document);
}
