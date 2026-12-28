// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include <island/gui/tip.hpp>

#include "../../text.hpp"
#include "start.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using ROOM::Box;
using SESSION::RECENT::Fact;

constexpr Float LINE = 16.0f, SIZE = 14.0f, SMALL = 12.0f;
constexpr Float NAMED = 156.0f, SIZED = 80.0f, WEST = 8.0f, APART = 8.0f;
constexpr Float DROP = 5.0f;

auto folder(const String &path, Float room) -> String {
  const std::filesystem::path whole = std::filesystem::path(path).parent_path();
  const std::filesystem::path home = SESSION::PLACES::GET::home();
  String told = whole.string();
  if (
    !home.empty() &&
    (whole.generic_string() + "/").starts_with(home.generic_string() + "/"))
    told = "~" + told.substr(home.string().size());
  if (ROOM::wide(told, ::SMALL) <= room) return told;
  return ROOM::cut(whole.filename().string(), ::SMALL, room);
}

auto sized(PICTURE::Size size) -> String {
  if (size.w == 0) return {};
  return PHOTO::TEXT::fill(
    "canvas.size", {std::to_string(size.w), std::to_string(size.h)});
}

}  // namespace

void PHOTO::VIEWS::START::write(
  GUI::Handle page, const String &row, const Fact &fact, Float wide,
  Flag broad) {
  const Float size =
    broad ? ::WEST + ::NAMED + ::APART : wide - ::WEST - ::SIZED;
  const Float named = size - ::APART - ::WEST;
  const Float from = size + ::SIZED + ::APART;
  const Float left = broad ? wide - from - ::WEST : 0.0f;
  const auto cell = [&](STRING::Hot name, const Box &box, const String &text) {
    seat(page, row + name, box);
    GUI::set(page, (row + name).c_str(), GUI::Text{text});
  };
  cell(
    ".name", {::WEST, ::DROP, named, ::LINE},
    ROOM::cut(FILES::named(fact.path), ::SIZE, named));
  cell(".size", {size, ::DROP + 1, ::SIZED, ::LINE}, ::sized(fact.size));
  cell(".folder", {from, ::DROP + 1, left, ::LINE}, ::folder(fact.path, left));
  GUI::TIP::note(page, row.c_str(), fact.path);
}
