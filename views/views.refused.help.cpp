// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <string_view>

#include "views.refused.internal.hpp"

namespace {
using namespace PHOTO::VIEWS;

struct Help {
  std::string_view note;
  STRING::Hot row;
};
constexpr Help HELPS[] = {
  {"note.rasterize", "layer.rasterize"},
  {"note.filled", "layer.rasterize"},
  {"note.lettered", "layer.rasterize"},
  {"note.outside", "select.none"}};

}  // namespace

auto PHOTO::VIEWS::REFUSED::help(const String &id) -> const MENU::Row * {
  const auto one = std::ranges::find(::HELPS, id, &Help::note);
  if (one == std::end(::HELPS)) return nullptr;
  for (const MENU::Row &row : MENU::GET::filed())
    if (std::string_view(row.id) == one->row && row.act != nullptr)
      return row.able == nullptr || row.able() ? &row : nullptr;
  return nullptr;
}
