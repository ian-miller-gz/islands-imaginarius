// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../resample.hpp"

namespace PHOTO::VIEWS::FRAMING {

void ask(
  Whole document, const RESAMPLE::FRAMES::Want &want, const String &act);

void ask(
  Whole document, const PICTURE::FRAME::Frame &frame, const String &act);

void trim(Whole document);

void dots(Whole document, Float dots);

auto withdraw() -> Flag;

namespace GET {
auto working() -> Flag;
}  // namespace GET

}  // namespace PHOTO::VIEWS::FRAMING
