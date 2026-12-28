// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.leaving.internal.hpp"

using namespace PHOTO::SESSION;

void PHOTO::VIEWS::LEAVING::stay() { standing() = {}; }

void PHOTO::VIEWS::LEAVING::close(Whole document) {
  close(Vector<Whole>{document});
}

void PHOTO::VIEWS::LEAVING::close(const Vector<Whole> &documents) {
  if (standing().quitting) return;
  standing() = {.rest = documents, .due = true};
  begin();
}

void PHOTO::VIEWS::LEAVING::next() {
  while (!standing().rest.empty()) {
    Vector<Whole> rest = standing().rest;
    const Whole document = rest.front();
    rest.erase(rest.begin());
    standing() = {.rest = rest};
    if (!DOCUMENTS::GET::stands(document)) continue;
    const Flag saving = FILING::GET::saving(document);
    if (saving || FILING::GET::unsaved(document)) {
      standing() = {.document = document, .saving = saving, .rest = rest};
      return saving ? void() : ask(document, false);
    }
    shut(document, JOURNAL::SAVED);
  }
}

void PHOTO::VIEWS::LEAVING::shut(Whole document, JOURNAL::Cause cause) {
  if (!standing().quitting) standing() = {.rest = standing().rest};
  GUARD::close(document, cause);
  DOCUMENTS::close(document);
}

void PHOTO::VIEWS::LEAVING::quit() {
  if (standing().quitting) return;
  standing() = {.quitting = true, .due = true};
  begin();
}
