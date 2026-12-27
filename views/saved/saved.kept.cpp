// SPDX-License-Identifier: AGPL-3.0-or-later
#include "saved.kept.hpp"

#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
namespace NAMES = PALETTE::NAMES;

constexpr STRING::Hot FIRST = "Selection";

auto names(const Picture &picture, Whole place) -> Vector<String> {
  Vector<String> names;
  for (Whole each = 0; each < picture.saved.size(); ++each)
    if (each != place) names.push_back(picture.saved[each].name);
  return names;
}

auto spare(const Picture &picture, Whole place, const String &wanted)
  -> String {
  const Vector<String> others = ::names(picture, place);
  const String typed = NAMES::typed(wanted);
  return typed.empty() ? NAMES::next(others, ::FIRST)
                       : NAMES::free(others, typed);
}

}  // namespace

auto PHOTO::VIEWS::SAVED::added(
  const Picture &picture, const String &name, const String &act) -> Edit {
  Picture after = picture;
  if (picture.selection)
    after.saved.push_back(
      {::spare(picture, picture.saved.size(), name), picture.selection});
  return PICTURE::edit(PICTURE::NOTED, picture, std::move(after), act);
}

auto PHOTO::VIEWS::SAVED::removed(
  const Picture &picture, Whole place, const String &act) -> Edit {
  Picture after = picture;
  if (place < after.saved.size())
    after.saved.erase(after.saved.begin() + Integer(place));
  return PICTURE::edit(PICTURE::NOTED, picture, std::move(after), act);
}

auto PHOTO::VIEWS::SAVED::renamed(
  const Picture &picture, Whole place, const String &name, const String &act)
  -> Edit {
  Picture after = picture;
  if (place < after.saved.size() && !NAMES::typed(name).empty())
    after.saved[place].name = ::spare(picture, place, name);
  return PICTURE::edit(PICTURE::NOTED, picture, std::move(after), act);
}
