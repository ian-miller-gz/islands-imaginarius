// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <utility>

#include "find.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace FIND = PHOTO::VIEWS::FIND;

void refused() {
  const Flag bare = SESSION::DOCUMENTS::GET::front() == 0;
  FOOT::note(FOOT::TOLD, bare ? "find.bare" : "find.idle");
}

auto sorted(const FIND::All &all, const String &sought) -> Vector<Whole> {
  Vector<Whole> found =
    PHOTO::FIND::found(all.entries, sought, FIND::recent(all));
  std::ranges::stable_partition(
    found, [&](Whole place) { return all.entries[place].able; });
  return found;
}

}  // namespace

void PHOTO::VIEWS::FIND::add(All &all, Entry entry, Deed deed) {
  entry.number = all.entries.size();
  all.entries.push_back(std::move(entry));
  all.deeds.push_back(std::move(deed));
}

auto PHOTO::VIEWS::FIND::gathered() -> All {
  All all;
  for (const auto part : {menus, runs, tools, blends, keys}) part(all);
  return all;
}

auto PHOTO::VIEWS::FIND::standing() -> Standing & {
  static Standing standing;
  return standing;
}

void PHOTO::VIEWS::FIND::seek() {
  Standing &now = standing();
  now.all = gathered();
  now.found = ::sorted(now.all, now.sought);
}

void PHOTO::VIEWS::FIND::take(Whole row) {
  const Standing &now = standing();
  if (row >= now.found.size()) return;
  const String id = now.all.deeds[now.found[row]].id;
  const String text = now.all.entries[now.found[row]].text;
  const All fresh = gathered();
  const auto at = std::ranges::find(fresh.deeds, id, &Deed::id);
  if (at == fresh.deeds.end()) return;
  const Entry &entry = fresh.entries[Whole(at - fresh.deeds.begin())];
  if (entry.text != text) return;
  if (!entry.able) return ::refused();
  RAISED::lower();
  if (at->kept) remember(id);
  at->act();
}

auto PHOTO::VIEWS::FIND::GET::said(const String &sought, Whole most) -> String {
  const All all = gathered();
  String said;
  for (const Whole place : ::sorted(all, sought)) {
    if (most-- == 0) break;
    const Entry &one = all.entries[place];
    said += std::format(
      "{}{} ({}){}{}", said.empty() ? "> " : "\n  ", one.text, one.path,
      one.key.empty() ? "" : " [" + one.key + "]", one.able ? "" : " idle");
  }
  return said.empty() ? "nothing" : said;
}
