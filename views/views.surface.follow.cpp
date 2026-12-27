// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../session.hpp"
#include "../work.hpp"
#include "split/split.hpp"
#include "views.surface.internal.hpp"
#include "views.surface.sight.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SURFACE::Follow;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole PATIENCE = 10;
constexpr Float MORE = 0.004f, DEEPER = 0.002f, LEAST = 0.0001f;

Map<Whole, Follow> shown, own;

const Flag filed =
  DOCUMENTS::offer({.name = "surface.follow", .closed = [](Whole document) {
                      ::shown.erase(document);
                      ::own.erase(document);
                    }});

auto shared(Float seconds) -> WORK::Share {
  const double until = SURFACE::moment() + double(seconds);
  return [seconds, until](Whole parts, const WORK::Part &part) {
    const auto made = [&](Whole at) { static_cast<void>(part(at)); };
    const Float rest = std::max(Float(until - SURFACE::moment()), ::LEAST);
    return WORK::CREW::run(parts, made, seconds > 0.0f ? rest : 0.0f) == parts;
  };
}

void turned(
  Follow &one, const PICTURE::Picture &picture, Whole level, Float seconds) {
  COMPOSITE::follow(one.levels, picture, level, ::shared(seconds));
  one.whole = level;
  while (one.whole > 0 && COMPOSITE::owed(one.levels, picture, one.whole) != 0)
    --one.whole;
}

void asked(Follow &one, const PICTURE::Picture &picture, Whole level) {
  const Flag patient = one.late < ::PATIENCE;
  ::turned(one, picture, level, patient ? SURFACE::left() + ::MORE : 0.0f);
  one.late = one.whole < level ? one.late + 1 : 0;
}

auto nearest(Follow &one, const Follow &other, const PICTURE::Picture &picture)
  -> Follow & {
  const auto owed = [&](const Follow &some) {
    return COMPOSITE::owed(some.levels, picture, COMPOSITE::HALVES);
  };
  if (const Whole count = owed(one); count != 0 && owed(other) < count)
    one = {other.levels, 0, one.late};
  return one;
}

auto owned(Whole document) -> Follow & {
  return ::nearest(
    ::own[document], ::shown[document], DOCUMENTS::GET::picture(document));
}

}  // namespace

auto PHOTO::VIEWS::SURFACE::follow(Whole document, Whole level)
  -> const Follow & {
  const auto picture = seen(document, GET::shown(document));
  Follow &one = ::nearest(::shown[document], ::own[document], picture);
  ::asked(one, picture, level);
  if (one.whole == level)
    ::turned(
      one, picture, COMPOSITE::HALVES, std::min(::DEEPER, SURFACE::left()));
  return one;
}

auto PHOTO::VIEWS::SURFACE::followed(Whole document, Whole level)
  -> const COMPOSITE::Levels * {
  Follow &one = ::owned(document);
  ::asked(one, DOCUMENTS::GET::picture(document), level);
  return one.whole < level ? nullptr : &one.levels;
}

auto PHOTO::VIEWS::SURFACE::GET::levels(Whole document)
  -> const COMPOSITE::Levels & {
  Whole level = 0;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region)
    if (const Sight one = sight(region); one.document == document)
      level = std::max(level, one.level);
  Follow &one = ::owned(document);
  ::turned(one, DOCUMENTS::GET::picture(document), level, 0.0f);
  return one.levels;
}
