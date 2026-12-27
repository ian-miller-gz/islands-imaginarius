// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

struct Kept {
  static auto get() -> PICK::Choice { return PICK::GET::choice(); }
  static void set(const PICK::Choice &choice) { PICK::choose(choice); }
  static void parts(PICK::Choice &choice, auto &visit) {
    visit("sample", choice.sample, 1, 31);
    visit("aimed", choice.aimed, 0, 1);
  }
};

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Kept>("tool.pick"));

}  // namespace
