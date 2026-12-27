// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "../cartridge.hpp"
#include "views.roster.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS::ROSTER;

constexpr std::string_view FIRST = "brush";

STRING::Hot held = "";

auto filed() -> Vector<Tool> & {
  static Vector<Tool> rows;
  return rows;
}

auto hearers() -> Vector<Hearer> & {
  static Vector<Hearer> rows;
  return rows;
}

auto used() -> Vector<String> & {
  static Vector<String> names;
  return names;
}

auto found(std::string_view name) -> const Tool * {
  const auto at = std::ranges::find(::filed(), name, [](const Tool &one) {
    return std::string_view(one.name);
  });
  return at == ::filed().end() ? nullptr : &*at;
}

template <class Row>
auto named(const Row &row) -> std::string_view {
  return row.name;
}

}  // namespace

auto PHOTO::VIEWS::ROSTER::offer(const Tool &tool) -> Flag {
  Vector<Tool> &rows = ::filed();
  rows.insert(
    std::ranges::upper_bound(rows, ::named(tool), {}, ::named<Tool>), tool);
  return true;
}

auto PHOTO::VIEWS::ROSTER::offer(const Hearer &hearer) -> Flag {
  ::hearers().push_back(hearer);
  std::ranges::sort(::hearers(), {}, ::named<Hearer>);
  return true;
}

void PHOTO::VIEWS::ROSTER::take(STRING::Hot name) {
  const Tool *tool = ::found(name);
  const STRING::Hot from = GET::hand().name;
  if (tool == nullptr || std::string_view(from) == name) return;
  std::erase(::used(), String(from));
  ::used().insert(::used().begin(), from);
  std::erase(::used(), String(tool->name));
  ::used().insert(::used().begin(), tool->name);
  ::held = tool->name;
  for (const Hearer &hearer : ::hearers()) hearer.turned(from, ::held);
}

auto PHOTO::VIEWS::ROSTER::GET::hand() -> const Tool & {
  static const Tool none;
  const Tool *tool = ::found(*::held == '\0' ? ::FIRST : ::held);
  return tool == nullptr ? none : *tool;
}

auto PHOTO::VIEWS::ROSTER::GET::tools() -> const Vector<Tool> & {
  return ::filed();
}

auto PHOTO::VIEWS::ROSTER::GET::place() -> Whole {
  const auto at = std::ranges::find(::filed(), ::named(hand()), ::named<Tool>);
  return at == ::filed().end() ? NONE : Whole(at - ::filed().begin());
}

auto PHOTO::VIEWS::ROSTER::GET::seats() -> Vector<TOOLS::SLOTS::Seat> {
  Vector<TOOLS::SLOTS::Seat> seats;
  for (const Tool &tool : ::filed()) {
    const auto at = std::ranges::find(::used(), String(tool.name));
    const Whole used =
      at == ::used().end() ? NONE : Whole(at - ::used().begin());
    seats.push_back({tool.slot, tool.rank, used});
  }
  return seats;
}

auto PHOTO::VIEWS::ROSTER::GET::act() -> String {
  return String("tool.") + hand().name;
}
