// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "../export.hpp"
#include "../palette.hpp"
#include "session.file.internal.hpp"
#include "session.places.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;
using namespace PHOTO::SESSION::FILING;
using Path = std::filesystem::path;

constexpr STRING::Hot FIRST = "/Pictures/Islands";
constexpr STRING::Hot TAKEN[] = {ENDING, ".bmp", ".tga"};

constexpr Answer ANSWERS[] = {DONE, ABSENT, UNREADABLE, UNWRITABLE,
                              FULL, LARGE,  BROKEN,     BROKEN};
static_assert(std::size(ANSWERS) == DISK::BROKEN + 1);

}  // namespace

auto PHOTO::SESSION::FILING::answered(DISK::Answer answer) -> Answer {
  return ::ANSWERS[answer];
}

auto PHOTO::SESSION::FILING::beside(const String &path) -> DISK::Beside {
  const String first = GET::folder();
  if (!first.empty() && Path(path).parent_path() == Path(first))
    if (const DISK::Answer made = DISK::ready(first); made != DISK::DONE)
      return {.path = path, .answer = made};
  return DISK::begin(path);
}

auto PHOTO::SESSION::FILING::ended(const String &path, STRING::Hot ending)
  -> String {
  const String own = Path(path).extension().string();
  const String folded = PALETTE::NAMES::folded(own);
  const PHOTO::EXPORT::Format *format = PHOTO::EXPORT::ended(folded);
  const Flag same = format != nullptr && format->ending == String(ending);
  if (folded == ending || same) return path;
  const Flag taken = format != nullptr ||
                     std::ranges::any_of(
                       ::TAKEN, [&](STRING::Hot one) { return folded == one; });
  return path.substr(0, path.size() - (taken ? own.size() : 0)) + ending;
}

auto PHOTO::SESSION::FILING::GET::name(Whole document) -> String {
  const String &name = DOCUMENTS::GET::document(document).origin.name;
  if (!name.empty()) return name;
  const Known *one = known(document);
  return one == nullptr ? String() : one->title;
}

auto PHOTO::SESSION::FILING::GET::free(const String &wanted) -> String {
  Vector<String> names;
  for (const Whole document : DOCUMENTS::GET::all())
    names.push_back(name(document));
  return PALETTE::NAMES::free(names, wanted);
}

auto PHOTO::SESSION::FILING::GET::path(Whole document) -> String {
  return DOCUMENTS::GET::document(document).origin.path;
}

auto PHOTO::SESSION::FILING::GET::image(Whole document) -> String {
  const Known *one = known(document);
  return one == nullptr ? String() : one->image;
}

auto PHOTO::SESSION::FILING::GET::folder() -> String {
  const String home = PLACES::GET::home();
  return home.empty() ? home : home + ::FIRST;
}
