// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <string_view>
#include <utility>

#include "../../session.hpp"
#include "../../views.hpp"
#include "form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using FORM::Form;
using FORM::Press;

constexpr Whole MOST = 160;

auto listed() -> Vector<Form> & {
  static Vector<Form> rows;
  return rows;
}

auto acts() -> Vector<Press> & {
  static Vector<Press> rows;
  return rows;
}

template <Whole AT>
void struck() {
  FORM::raise(::listed()[AT].sheet.name);
}

template <Whole... AT>
constexpr auto filed(std::index_sequence<AT...>) {
  return std::array<void (*)(), sizeof...(AT)>{::struck<AT>...};
}
constexpr auto ACTS = ::filed(std::make_index_sequence<::MOST>());

auto able() -> Flag { return SESSION::DOCUMENTS::GET::front() != 0; }

auto mute(const SHEET::Sheet &sheet, Whole field) -> Flag {
  const SHEET::Kind kind = sheet.fields[field].kind;
  if (kind == SHEET::ACT) return FORM::pressed(sheet, field) == nullptr;
  return (kind == SHEET::BOARD || kind == SHEET::CURVE) &&
         VALUES::GET::board(sheet, field) == nullptr;
}

}  // namespace

auto PHOTO::VIEWS::FORM::offer(const Form &form) -> Flag {
  const Whole at = ::listed().size();
  if (at >= ::MOST) return false;
  ::listed().push_back(form);
  if (*form.menu == '\0') return true;
  return MENU::offer(
    MENU::Row{
      .menu = form.menu,
      .id = form.sheet.title,
      .rank = form.rank,
      .act = ::ACTS[at],
      .able = form.able == nullptr ? ::able : form.able,
      .key = form.key});
}

auto PHOTO::VIEWS::FORM::offer(const Press &press) -> Flag {
  ::acts().push_back(press);
  return true;
}

auto PHOTO::VIEWS::FORM::forms() -> const Vector<Form> & { return ::listed(); }

auto PHOTO::VIEWS::FORM::found(const String &name) -> const Form * {
  const auto at = std::ranges::find(::listed(), name, [](const Form &one) {
    return String(one.sheet.name);
  });
  return at == ::listed().end() ? nullptr : &*at;
}

auto PHOTO::VIEWS::FORM::pressed(const SHEET::Sheet &sheet, Whole field)
  -> const Press * {
  const std::string_view name = sheet.name, id = sheet.fields[field].id;
  const auto at = std::ranges::find_if(::acts(), [&](const Press &one) {
    return name == one.form && id == one.field;
  });
  return at == ::acts().end() ? nullptr : &*at;
}

auto PHOTO::VIEWS::FORM::heard(const SHEET::Sheet &sheet) -> SHEET::Sheet {
  SHEET::Sheet made = shown(sheet);
  for (Whole at = made.fields.size(); at-- > 0;)
    if (::mute(made, at)) made.fields.erase(made.fields.begin() + Integer(at));
  return made;
}
