// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.menu.watch.hpp"

namespace {

void (*watcher)(STRING::Hot id) = nullptr;

}  // namespace

void PHOTO::VIEWS::MENU::watch(void (*told)(STRING::Hot id)) {
  ::watcher = told;
}

void PHOTO::VIEWS::MENU::act(const Row &row) {
  if (::watcher != nullptr) ::watcher(row.id);
  if (row.act != nullptr) row.act();
}
