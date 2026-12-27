// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../align.hpp"

namespace PHOTO::VIEWS::BOUNDS {

auto box(const PICTURE::Layer &layer) -> PICTURE::Window;

auto drawn(const PICTURE::Layer &layer) -> PICTURE::Window;

auto picked(const PICTURE::Picture &picture) -> Vector<PHOTO::ALIGN::Box>;

}  // namespace PHOTO::VIEWS::BOUNDS
