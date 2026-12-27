// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "find.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace FIND = PHOTO::VIEWS::FIND;

auto meant(const PHOTO::KEYS::Row &row) -> Flag {
  const auto &rows = HEARING::GET::listed();
  const auto at = std::ranges::find_if(rows, [&](const PHOTO::KEYS::Row &one) {
    return std::string_view(one.act) == row.act;
  });
  return at != rows.end() && PHOTO::KEYS::alike(*at, row);
}

void struck(const PHOTO::KEYS::Row &row) {
  const Flag meant = ::meant(row);
  for (const MENU::Row &one : MENU::GET::filed())
    if (
      meant && std::string_view(one.key) == row.act &&
      !FIND::path(one.menu).empty())
      return FIND::remember(one.id);
  FIND::remember(PHOTO::KEYS::id(row));
}

void done(STRING::Hot id) {
  const Flag found =
    std::ranges::any_of(MENU::GET::filed(), [&](const MENU::Row &row) {
      return std::string_view(row.id) == id && !FIND::path(row.menu).empty();
    });
  if (found) FIND::remember(id);
}

auto offered() -> Flag {
  MENU::watch(::done);
  HEARING::watch(::struck);
  return true;
}

const Flag filed = ::offered();

}  // namespace
