// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::CONVERT {

auto inflated(const Byte *from, Whole count, Whole most, Vector<Byte> &out)
  -> Flag;

}  // namespace PHOTO::CONVERT
