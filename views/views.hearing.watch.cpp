// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.hearing.hpp"
#include "views.hearing.struck.hpp"

namespace {
using namespace PHOTO;

void (*watcher)(const KEYS::Row &row) = nullptr;

}  // namespace

void PHOTO::VIEWS::HEARING::watch(void (*told)(const KEYS::Row &row)) {
  ::watcher = told;
}

void PHOTO::VIEWS::HEARING::tell(const KEYS::Row &row) {
  if (::watcher != nullptr) ::watcher(row);
}
