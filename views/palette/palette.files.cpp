// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "palette.disk.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FOLDERS = SESSION::FOLDERS;
namespace KEPT = VIEWS::PALETTE::STORE;
namespace SWATCHES = PHOTO::PALETTE;
using SESSION::FILING::DONE;
using SESSION::FILING::STANDS;

constexpr STRING::Hot FETCH = "swatches.import", SEND = "swatches.export";
constexpr STRING::Hot OVER = "swatches.over", ADDED = "note.added";
constexpr RAISED::Control DOOR = {VIEWS::PALETTE::PAGE, VIEWS::PALETTE::MORE};

String asked;

void refused(const KEPT::Told &told) {
  FILES::refused({.answer = told.answer, .path = told.path});
}

void fetched(Whole document, const KEPT::Told &told) {
  if (told.answer != DONE) return ::refused(told);
  if (!DOCUMENTS::GET::stands(document)) return;
  FOLDERS::set(FOLDERS::IMPORT, told.path);
  const SWATCHES::Palette &palette = DOCUMENTS::GET::picture(document).palette;
  const Whole count = palette.swatches.size();
  const SWATCHES::Palette after =
    SWATCHES::joined(palette, told.palette.swatches, count);
  const Whole more = after.swatches.size() - count;
  if (more > 0) static_cast<void>(VIEWS::PALETTE::take(document, after));
  FOOT::note(FOOT::TOLD, ::ADDED, {std::to_string(more)});
}

void sent(const KEPT::Told &told) {
  if (told.answer == DONE) return FOOT::note(FOOT::TOLD, "note.exported");
  if (told.answer != STANDS) return ::refused(told);
  ::asked = told.path;
  QUESTION::raise(
    ::OVER,
    {.text = PHOTO::TEXT::fill("file.over", {FILES::named(told.path)}),
     .answers =
       {PHOTO::TEXT::get("file.replace"), PHOTO::TEXT::get("shelf.cancel")}},
    ::DOOR);
}

void laid(const String &path, Flag replace) {
  FOLDERS::set(FOLDERS::IMPORT, path);
  KEPT::write(path, VIEWS::PALETTE::shown(), replace, ::sent);
}

}  // namespace

void PHOTO::VIEWS::PALETTE::fetch() {
  CHOOSER::raise(
    ::FETCH,
    {.mode = CHOOSER::OPEN, .folder = FOLDERS::standing(FOLDERS::IMPORT)},
    ::DOOR);
}

void PHOTO::VIEWS::PALETTE::send() {
  CHOOSER::raise(
    ::SEND,
    {.mode = CHOOSER::SAVE,
     .folder = FOLDERS::standing(FOLDERS::IMPORT),
     .name = SWATCHES::FILING::named(shown().name),
     .ending = ".gpl"},
    ::DOOR);
}

void PHOTO::VIEWS::PALETTE::files() {
  String path;
  if (CHOOSER::taken(::FETCH, path) && !path.empty())
    KEPT::fetch(path, [document = DOCUMENTS::GET::front()](const auto &told) {
      ::fetched(document, told);
    });
  if (CHOOSER::taken(::SEND, path) && !path.empty()) ::laid(path, false);
  if (QUESTION::taken(::OVER) == 0) ::laid(::asked, true);
}
