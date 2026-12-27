// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.files.hpp"

#include <filesystem>
#include <utility>

#include "../text.hpp"
#include "views.foot.hpp"

namespace {
using std::filesystem::path;
using namespace PHOTO::SESSION;

constexpr STRING::Hot WHYS[] = {
  "",
  "",
  "",
  "file.absent",
  "file.unread",
  "file.unwritable",
  "file.room",
  "file.broken",
  "file.imageless",
  "file.damaged",
  "file.newer",
  "file.large",
  ""};
static_assert(std::size(WHYS) == FILE::HALTED + 1);

constexpr STRING::Hot NOWHERE = "note.folder";

}  // namespace

void PHOTO::VIEWS::FILES::refused(const FILE::Landed &landed) {
  const Flag folder =
    landed.answer == FILE::ABSENT && landed.kind != FILE::OPENED;
  const STRING::Hot why = folder ? ::NOWHERE : ::WHYS[landed.answer];
  if (*why != '\0') FOOT::note(FOOT::TOLD, why, {named(landed.path)});
}

auto PHOTO::VIEWS::FILES::named(const String &path) -> String {
  return ::path(path).filename().string();
}

void PHOTO::VIEWS::FILES::called() {
  static Whole read = NONE;
  const Whole now = PHOTO::TEXT::GET::generation();
  if (std::exchange(read, now) == now) return;
  FILE::unnamed(PHOTO::TEXT::get("picture.untitled"));
  FILE::grounded(PHOTO::TEXT::get("layer.background"));
}

void PHOTO::VIEWS::FILES::twin(Whole document) {
  const String name = SESSION::FILE::GET::name(document);
  const String wanted = PHOTO::TEXT::fill("picture.copy", {name});
  static_cast<void>(
    SESSION::TWIN::open(document, SESSION::FILE::GET::free(wanted)));
}
