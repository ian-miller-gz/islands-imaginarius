// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <tuple>

#include "find.internal.hpp"

namespace {
using namespace PHOTO::FIND;

struct Hit {
  Whole score = 0, used = 0;
  String name;
  Whole place = 0;
};

auto used(const Vector<Whole> &recent, Whole number) -> Whole {
  return Whole(std::ranges::find(recent, number) - recent.begin());
}

auto before(const Hit &one, const Hit &other) -> Flag {
  return std::tie(other.score, one.used, one.name, one.place) <
         std::tie(one.score, other.used, other.name, other.place);
}

auto places(const Vector<Hit> &hits) -> Vector<Whole> {
  Vector<Whole> places;
  for (const Hit &hit : hits) places.push_back(hit.place);
  return places;
}

auto all(const Vector<Entry> &entries, const Vector<Whole> &recent)
  -> Vector<Hit> {
  Vector<Hit> hits;
  for (Whole at = 0; at < entries.size(); ++at)
    hits.push_back({0, ::used(recent, entries[at].number), "", at});
  return hits;
}

}  // namespace

auto PHOTO::FIND::found(
  const Vector<Entry> &entries, const String &sought,
  const Vector<Whole> &recent) -> Vector<Whole> {
  Vector<Hit> hits;
  if (STRING::trim(sought).empty()) hits = ::all(entries, recent);
  const Vector<String> spelled = spellings(sought);
  for (Whole at = 0; at < entries.size(); ++at)
    if (const Whole worth = score(entries[at], spelled); worth > 0)
      hits.push_back(
        {worth, ::used(recent, entries[at].number), folded(entries[at].text),
         at});
  std::ranges::sort(hits, ::before);
  return ::places(hits);
}
