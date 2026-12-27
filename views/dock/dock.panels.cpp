// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <tuple>

#include "dock.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCK = PHOTO::VIEWS::DOCK;
using DOCK::Panel;

auto filed() -> Vector<Panel> & {
  static Vector<Panel> rows;
  return rows;
}

auto place(const Panel &one) {
  return std::tuple(Whole(one.group), one.rank, std::string_view(one.name));
}

}  // namespace

auto PHOTO::VIEWS::DOCK::offer(const Panel &panel) -> Flag {
  Vector<Panel> &rows = ::filed();
  list(panel, rows.size());
  rows.insert(
    std::ranges::upper_bound(rows, ::place(panel), {}, ::place), panel);
  return true;
}

auto PHOTO::VIEWS::DOCK::panels() -> const Vector<Panel> & { return ::filed(); }

auto PHOTO::VIEWS::DOCK::panels(Whole group) -> Vector<Panel> {
  Vector<Panel> some;
  for (const Panel &one : ::filed())
    if (one.group == group && some.size() < TABS) some.push_back(one);
  return some;
}

auto PHOTO::VIEWS::DOCK::panel(const String &name) -> const Panel * {
  const auto at = std::ranges::find(::filed(), name, &Panel::name);
  return at == ::filed().end() ? nullptr : &*at;
}

auto PHOTO::VIEWS::DOCK::front(Whole group) -> const Panel * {
  const Panel *named = panel(stands()[group].front);
  if (named != nullptr && named->group == group) return named;
  const auto at = std::ranges::find(::filed(), group, &Panel::group);
  return at == ::filed().end() ? nullptr : &*at;
}
