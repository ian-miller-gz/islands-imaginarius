// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "../../export.hpp"
#include "../../palette.hpp"
#include "export.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using Path = std::filesystem::path;
using VIEWS::EXPORT::standing;
namespace KEPT = SESSION::FILE;

constexpr STRING::Hot FOLDER = "export.folder", CELL = "export.name";
constexpr STRING::Hot SHOWN = "export.folder.chosen";
constexpr STRING::Hot ENDING = "export.name.ending";

auto brief(const String &folder) -> String {
  const Path path(folder);
  return (path.parent_path().filename() / path.filename()).string();
}

void named(const String &name) {
  const String own = Path(name).extension().string();
  const auto *format =
    PHOTO::EXPORT::ended(PHOTO::PALETTE::NAMES::folded(own));
  standing().name =
    format == nullptr ? name : name.substr(0, name.size() - own.size());
  if (format != nullptr) standing().choice.format = format->name;
}

void placed(const Path &path) {
  standing().folder = path.parent_path().string();
  if (path.has_filename()) ::named(path.filename().string());
}

void typed(GUI::Handle page) {
  static String text;
  static Flag stood = false;
  const Flag open =
    GUI::GET::seated(page) && GUI::GET::editing(page) == ::CELL;
  const Flag ended = GUI::GET::committed(page, ::CELL);
  if (open || ended) text = String(GUI::GET::text(page, ::CELL));
  if (ended || (stood && !open)) ::named(STRING::trim(text));
  stood = open && !ended;
}

auto ending() -> STRING::Hot {
  return PHOTO::EXPORT::format(standing().choice.format)->ending;
}

}  // namespace

void PHOTO::VIEWS::EXPORT::path(GUI::Handle page) {
  const auto &[document, folder, name, choice, size] = standing();
  ::typed(page);
  if (name.empty()) standing().name = KEPT::GET::name(document);
  if (!GUI::GET::seated(page) || GUI::GET::editing(page) != ::CELL)
    GUI::set(page, ::CELL, GUI::Text{name});
  GUI::set(page, ::ENDING, GUI::Text{::ending()});
  GUI::set(page, ::SHOWN, GUI::Text{::brief(folder)});
  if (GUI::GET::clicked(page, ::FOLDER))
    CHOOSER::raise(
      NAME,
      {.mode = CHOOSER::SAVE,
       .folder = folder,
       .name = name,
       .ending = ::ending()},
      {NAME, ::FOLDER});
}

void PHOTO::VIEWS::EXPORT::chosen() {
  String path;
  if (CHOOSER::taken(NAME, path) && !path.empty() && stands()) ::placed(path);
}
