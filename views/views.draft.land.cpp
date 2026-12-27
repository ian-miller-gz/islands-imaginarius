// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../session.hpp"
#include "../work.hpp"
#include "views.draft.internal.hpp"
#include "views.surface.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using DRAFT::state;
using Made = std::shared_ptr<TOOLS::DRAFT::Draft>;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NOTE = "note.drawing";
constexpr Whole SLICE = 64;

void applied() {
  DRAFT::Standing &now = state();
  const Whole pixels = PICTURE::count(now.draft->mask);
  now.landed = true;
  PICTURE::Edit edit = TOOLS::DRAFT::done(*now.draft);
  edit.act = now.act;
  const DOCUMENTS::Answer answer =
    DOCUMENTS::apply(now.document, std::move(edit));
  now.draft = nullptr;
  DRAFT::ended(answer == DOCUMENTS::LAID ? pixels : 0);
}

void made() {
  const Whole document = state().document;
  ::applied();
  state() = {};
  SURFACE::back(document, DRAFT::NAME);
}

auto job(const Made &draft) -> WORK::Job {
  const PICTURE::Window whole = PICTURE::window(draft->before.size);
  return {
    .turn =
      [draft, whole] {
        TOOLS::DRAFT::turn(*draft, ::SLICE, whole);
        return TOOLS::DRAFT::owed(*draft) == 0;
      },
    .land =
      [draft] {
        if (state().draft == draft) ::made();
      },
    .drop =
      [draft] {
        if (state().draft == draft) DRAFT::drop();
      }};
}

}  // namespace

void PHOTO::VIEWS::DRAFT::finish() {
  Standing &now = state();
  if (TOOLS::DRAFT::owed(*now.draft) == 0) return ::applied();
  now.owed = TOOLS::DRAFT::owed(*now.draft);
  now.handed = WORK::ACTS::ask({now.document, ::NOTE, ::job(now.draft)});
}
