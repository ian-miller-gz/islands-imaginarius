// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

namespace PHOTO::VIEWS::TEXT {

void lay(GUI::Handle page);

auto told(const String &id, const String &key) -> String;

auto said(const String &id) -> String;

}  // namespace PHOTO::VIEWS::TEXT
