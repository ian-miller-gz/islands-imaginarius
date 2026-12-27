// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "split/split.hpp"
#include "views.clip.hpp"
#include "views.press.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace CLIPBOARD = SESSION::CLIPBOARD;

auto seen(PICTURE::Size picture) -> PICTURE::Window {
  const Whole region = SPLIT::GET::focus();
  if (!PRESS::GET::shown(region)) return {};
  return VIEWPORT::whole(VIEWPORTS::GET::window(region), picture);
}

}  // namespace

auto PHOTO::VIEWS::CLIP::GET::seat(Whole document) -> PICTURE::Cell {
  const PICTURE::Picture &picture = SESSION::DOCUMENTS::GET::picture(document);
  const TOOLS::CLIP::Clip &clip = CLIPBOARD::GET::clip();
  if (picture.selection)
    return TOOLS::CLIP::centred(clip, PICTURE::box(*picture.selection));
  return TOOLS::CLIP::placed(clip, picture.size, ::seen(picture.size));
}
