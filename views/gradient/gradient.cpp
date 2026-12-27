// SPDX-License-Identifier: AGPL-3.0-or-later
#include "gradient.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr KEYS::Row KEY = {
  .area = "Tools",
  .act = "Gradient",
  .chord = {.code = Whole('G')},
  .shared = true};

auto tip() -> ROSTER::Tip {
  if (GRADIENT::act().document != 0) return {};
  return {.size = 1, .inked = true};
}

const Flag filed = ROSTER::offer(
  ROSTER::Tool{
    .name = GRADIENT::NAME,
    .key = ::KEY,
    .tip = ::tip,
    .picks = true,
    .slot = 10,
    .options = &GRADIENT::sheet(),
    .got = GRADIENT::got,
    .set = GRADIENT::set});

}  // namespace
