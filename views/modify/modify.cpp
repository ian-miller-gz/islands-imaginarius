// SPDX-License-Identifier: AGPL-3.0-or-later
#include "modify.hpp"

#include <algorithm>

#include "../../session.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using FORM::Form;
using namespace MODIFY::EDGE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot MENU = "select.modify", KEY = "Feather";
constexpr Whole SIX = 6;

auto able() -> Flag {
  return DOCUMENTS::GET::picture(DOCUMENTS::GET::front()).selection != nullptr;
}

template <Act ACT, const STRING::Hot &NAME>
auto opened() -> Flag {
  return MODIFY::begin(ACT, NAME);
}

struct Row {
  STRING::Hot name = "", title = "";
  auto (*open)() -> Flag = nullptr;
  SHEET::Field field;
};

constexpr STRING::Hot WIDE = "act.border", EVEN = "act.smooth";
constexpr STRING::Hot MORE = "act.expand", LESS = "act.contract";
constexpr STRING::Hot SOFT = "act.feather";

auto pixels() -> SHEET::Field {
  return {.id = "pixels", .least = 1, .most = 500, .resting = 1, .bend = 3};
}

const Row ROWS[] = {
  {"border",
   ::WIDE,
   ::opened<BORDER, ::WIDE>,
   {.id = "width", .least = 1, .most = 200, .resting = 5, .bend = 2}},
  {"smooth", ::EVEN, ::opened<SMOOTH, ::EVEN>, ::pixels()},
  {"expand", ::MORE, ::opened<EXPAND, ::MORE>, ::pixels()},
  {"contract", ::LESS, ::opened<CONTRACT, ::LESS>, ::pixels()},
  {"feather",
   ::SOFT,
   ::opened<FEATHER, ::SOFT>,
   {.id = "radius",
    .least = 0.1f,
    .most = 1000,
    .resting = 5,
    .places = 1,
    .bend = 3}}};

auto offered(const Row &row) -> Flag {
  const Whole rank = Whole(&row - ::ROWS + 1) * 10;
  return FORM::offer(
    Form{
      .sheet = {row.name, row.title, {row.field}},
      .use = FORM::EDIT,
      .menu = ::MENU,
      .rank = rank,
      .key = row.title == ::SOFT ? ::KEY : "",
      .able = ::able,
      .open = row.open,
      .tried = [](const SHEET::Values &to) { MODIFY::show(to.front()); },
      .rest = MODIFY::rest,
      .land = [](const SHEET::Values &to) { MODIFY::land(to.front()); },
      .drop = [] { static_cast<void>(MODIFY::drop()); }});
}

auto struck() -> Flag {
  FORM::raise("feather");
  return true;
}

const Flag filed =
  std::ranges::all_of(::ROWS, ::offered) &&
  HEARING::offer(
    HEARING::Act{
      {.area = "Select",
       .act = ::KEY,
       .chord = {.action = INPUT::KEYS::HOTKEY, .code = ::SIX, .shift = true}},
      ::struck,
      true});

}  // namespace
