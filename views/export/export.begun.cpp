// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "../../export.hpp"
#include "../../palette.hpp"
#include "../../text.hpp"
#include "export.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using Path = std::filesystem::path;
namespace KEPT = SESSION::FILING;

auto apart(Whole document, const String &path, const String &type) -> String {
  const Path image(KEPT::GET::image(document)), whole(path);
  const auto *format = PHOTO::EXPORT::ended(
    PHOTO::PALETTE::NAMES::folded(whole.extension().string()));
  const String stem = whole.stem().string();
  const Flag over = whole == image && format != nullptr && format->name == type;
  return over ? PHOTO::TEXT::fill("picture.copy", {stem}) : stem;
}

}  // namespace

auto PHOTO::VIEWS::EXPORT::begun(Whole document) -> Standing {
  const SESSION::EXPORT::Last last = SESSION::EXPORT::GET::last(document);
  Standing begun{
    document, SESSION::FOLDERS::get(SESSION::FOLDERS::EXPORT),
    KEPT::GET::name(document), SESSION::EXPORT::GET::choice(document)};
  for (const String &path :
       {last.path, KEPT::GET::path(document), KEPT::GET::image(document)}) {
    if (path.empty()) continue;
    begun.folder = Path(path).parent_path().string();
    begun.name = ::apart(document, path, begun.choice.format);
    break;
  }
  return begun;
}
