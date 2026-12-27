// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../picture.hpp"

namespace PHOTO::VIEWS::SAVED {

using PICTURE::Edit, PICTURE::Picture;

auto added(const Picture &picture, const String &name, const String &act)
  -> Edit;

auto removed(const Picture &picture, Whole place, const String &act) -> Edit;

auto renamed(
  const Picture &picture, Whole place, const String &name, const String &act)
  -> Edit;

}  // namespace PHOTO::VIEWS::SAVED
