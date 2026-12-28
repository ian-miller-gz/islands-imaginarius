// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "../palette.hpp"
#include "session.export.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;
using std::filesystem::path;

auto imaged(Whole document) -> const PHOTO::EXPORT::Format * {
  const path image(FILING::GET::image(document));
  return PHOTO::EXPORT::ended(
    PALETTE::NAMES::folded(image.extension().string()));
}

}  // namespace

auto PHOTO::SESSION::EXPORT::GET::choice(Whole document) -> Choice {
  const Last last = GET::last(document);
  const auto *own = PHOTO::EXPORT::format(last.choice.format);
  if (!last.path.empty() && own != nullptr) return last.choice;
  Choice choice = standing().used;
  choice.percent = FULL;
  if (const auto *format = ::imaged(document)) choice.format = format->name;
  if (PHOTO::EXPORT::format(choice.format) == nullptr) choice.format = "png";
  return choice;
}

auto PHOTO::SESSION::EXPORT::GET::sides(Whole document, const Choice &choice)
  -> PICTURE::Size {
  return EXPORT::sides(DOCUMENTS::GET::picture(document).size, choice);
}

auto PHOTO::SESSION::EXPORT::GET::fits(
  PICTURE::Size sides, const Choice &choice) -> Flag {
  const auto *format = PHOTO::EXPORT::format(choice.format);
  return format != nullptr && PICTURE::fits(sides) &&
         std::max(sides.w, sides.h) <= format->widest;
}
