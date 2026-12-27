// SPDX-License-Identifier: AGPL-3.0-or-later
#include "pick.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr KEYS::Row KEY = {
  .area = "Tools", .act = "Eyedropper", .chord = {.code = Whole('I')}};

auto tipped() -> ROSTER::Tip {
  return {.size = PICK::GET::choice().sample, .round = false};
}

const Flag filed = ROSTER::offer(
  ROSTER::Tool{
    .name = PICK::NAME,
    .key = ::KEY,
    .tip = ::tipped,
    .slot = 5,
    .options = &PICK::options(),
    .got = PICK::GET::values,
    .set = PICK::set});

}  // namespace
