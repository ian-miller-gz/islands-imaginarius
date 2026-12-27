// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.pick.hpp"

auto PHOTO::TOOLS::PICK::picks(Flag held, Flag alt, Flag draws) -> Flag {
  return held || (alt && draws);
}
