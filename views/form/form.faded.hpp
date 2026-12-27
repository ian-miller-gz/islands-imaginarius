// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../history.hpp"

namespace PHOTO::VIEWS::FORM {

constexpr STRING::Hot FADED = "act.fade";

auto fadable(const HISTORY::History &history, const PICTURE::Picture &now)
  -> const PICTURE::Edit *;

}  // namespace PHOTO::VIEWS::FORM
