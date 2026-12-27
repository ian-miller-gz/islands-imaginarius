// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "../../composite.hpp"
#include "../../text.hpp"
#include "find.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace FIND = PHOTO::VIEWS::FIND;
using FIND::All;
using FIND::Entry;

constexpr STRING::Hot TOOL = "tool.", TOOLS = "find.tools", BLEND = "act.blend";
constexpr STRING::Hot OWN = "keys.program.find";
constexpr INPUT::KEYS::Action ARROWS[] = {
  INPUT::KEYS::UP, INPUT::KEYS::DOWN, INPUT::KEYS::LEFT, INPUT::KEYS::RIGHT};

auto listed(const All &all, const PHOTO::KEYS::Row &row) -> Flag {
  const String id = PHOTO::KEYS::id(row);
  return id != ::OWN && PHOTO::TEXT::stated(id) &&
         !std::ranges::contains(::ARROWS, row.chord.action) &&
         !std::ranges::contains(
           all.entries, PHOTO::TEXT::get(id), &Entry::text);
}

void heard(All &all, const HEARING::Act &one) {
  const String id = PHOTO::KEYS::id(one.row);
  FIND::add(
    all,
    {.text = PHOTO::TEXT::get(id),
     .path = PHOTO::TEXT::get(PHOTO::KEYS::id({.area = one.row.area})),
     .key = HEARING::spelled(one.row),
     .able = !one.edits || !STEPS::GET::standing()},
    {.id = id, .act = [act = one.act] { static_cast<void>(act()); }});
}

}  // namespace

void PHOTO::VIEWS::FIND::tools(All &all) {
  for (const ROSTER::Tool &tool : ROSTER::GET::tools()) {
    const String id = String(::TOOL) + tool.name;
    if (!PHOTO::TEXT::stated(id)) continue;
    add(
      all,
      {.text = PHOTO::TEXT::get(id),
       .also = also(id),
       .path = PHOTO::TEXT::get(::TOOLS),
       .key = HEARING::spelled(tool.key)},
      {.id = id, .act = [name = tool.name] { ROSTER::take(name); }});
  }
}

void PHOTO::VIEWS::FIND::blends(All &all) {
  const Whole ways = LAYERS::GET::ways();
  for (Whole way = 0; way < std::size(COMPOSITE::modes()); ++way) {
    const STRING::Hot id = COMPOSITE::modes()[way].name;
    add(
      all,
      {.text = PHOTO::TEXT::get(id),
       .path = PHOTO::TEXT::get(::BLEND),
       .able = way < ways},
      {.id = id, .act = [way] { LAYERS::blend(way); }});
  }
}

void PHOTO::VIEWS::FIND::keys(All &all) {
  for (const PHOTO::KEYS::Row &row : HEARING::GET::listed()) {
    if (!::listed(all, row)) continue;
    const HEARING::Act one = HEARING::GET::act(row.chord);
    if (one.act != nullptr && PHOTO::KEYS::alike(one.row, row))
      ::heard(all, one);
  }
}
