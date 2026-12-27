// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "polygon.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using POLYGON::Choice;

constexpr Float SOFTEST = 1000.0f;

struct Kept {
  static auto get() -> Choice { return POLYGON::choice(); }
  static void set(const Choice &choice) { POLYGON::choice() = choice; }
  static void parts(Choice &choice, auto &visit) {
    visit("smooth", choice.smooth, 0, 1);
    visit("feather", choice.feather, 0, ::SOFTEST);
  }
};

const Flag filed =
  SESSION::VALUES::offer(SESSION::VALUES::parted<::Kept>("tool.polygonal"));

}  // namespace

auto PHOTO::VIEWS::POLYGON::choice() -> Choice & {
  static Choice one;
  return one;
}

auto PHOTO::VIEWS::POLYGON::sheet() -> const SHEET::Sheet & {
  static const SHEET::Sheet made = {
    NAME,
    "",
    {{.id = "join",
      .kind = SHEET::MARKS,
      .words = {"replace", "add", "subtract", "intersect"}},
     {.id = "feather", .most = ::SOFTEST, .bend = 3},
     {.id = "smooth", .kind = SHEET::TICK, .most = 1, .resting = 1}}};
  return made;
}

auto PHOTO::VIEWS::POLYGON::got() -> SHEET::Values {
  return {
    Float(SELECTION::GET::join()), choice().feather, Float(choice().smooth)};
}

void PHOTO::VIEWS::POLYGON::set(const SHEET::Values &values) {
  const auto told = [&](STRING::Hot id) {
    return SHEET::told(sheet(), values, id);
  };
  SELECTION::choose(SELECT::Join(Whole(told("join"))));
  choice().feather = told("feather");
  choice().smooth = told("smooth") > 0.5f;
}
