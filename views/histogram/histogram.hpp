// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"
#include "../views.histogram.hpp"

namespace PHOTO::VIEWS::HISTOGRAM {

auto page(Float wide) -> String;

auto deep() -> Float;

void facts(GUI::Handle page, View view);

}  // namespace PHOTO::VIEWS::HISTOGRAM
