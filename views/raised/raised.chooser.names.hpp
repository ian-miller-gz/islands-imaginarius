// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "raised.chooser.hpp"

namespace PHOTO::VIEWS::CHOOSER {

auto begun(const Ask &ask) -> String;

auto named(GUI::Handle page) -> Flag;

auto whole(const String &text) -> String;

}  // namespace PHOTO::VIEWS::CHOOSER
