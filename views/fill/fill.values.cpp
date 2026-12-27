// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

struct Kept {
  static auto get() -> FILL::Choice { return FILL::GET::choice(); }
  static void set(const FILL::Choice &choice) { FILL::choose(choice); }
  static void parts(FILL::Choice &choice, auto &visit) {
    auto &[where, way] = choice;
    visit("tolerance", where.tolerance, 0, TOOLS::FILL::MOST);
    visit("every", where.every, 0, 1);
    visit("smooth", where.smooth, 0, 1);
    visit("shown", where.shown, 0, 1);
    visit("blend", way.blend, 0, PICTURE::PASS - 1);
    visit("opacity", way.opacity, 1, 100);
  }
};

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Kept>("tool.bucket"));

}  // namespace
