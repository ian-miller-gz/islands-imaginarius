// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "export.format.hpp"

namespace PHOTO::EXPORT {

struct Parts {
  PICTURE::Size size;
  Whole rows = BAND;
  Vector<Byte> head;
  std::function<Vector<Byte>(
    const PICTURE::Colour *from, Whole rows, Whole number)>
    make;
  std::function<Vector<Byte>()> tail;
};

auto writer(Parts parts) -> Writer;

}  // namespace PHOTO::EXPORT
