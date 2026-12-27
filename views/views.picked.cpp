// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.picked.hpp"

#include <string_view>

#include "views.form.hpp"
#include "views.texture.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICKED::Pick;

constexpr Whole LATELY = 2;

struct Asked {
  STRING::Hot page = "", line = "";
  Whole frame = 0;
};
Asked window, panel;

struct Given {
  Pick pick;
  Whole frame = 0;
};
Map<String, Given> given;

auto fresh(const Given &one) -> Flag {
  return one.frame + ::LATELY >= TEXTURE::GET::frame();
}

auto stands(const Asked &one) -> Flag {
  return *one.page != '\0' && one.frame + ::LATELY >= TEXTURE::GET::frame();
}

auto first() -> Asked {
  if (*FORM::GET::standing() != '\0')
    return ::stands(::window) ? ::window : Asked{};
  return ::stands(::panel) ? ::panel : Asked{};
}

}  // namespace

void PHOTO::VIEWS::PICKED::ask(STRING::Hot page, STRING::Hot line) {
  const Flag formed = std::string_view(page) == FORM::NAME;
  (formed ? ::window : ::panel) = Asked{page, line, TEXTURE::GET::frame()};
}

void PHOTO::VIEWS::PICKED::give(STRING::Hot page, const Pick &pick) {
  const auto at = ::given.find(page);
  const Flag began =
    at != ::given.end() && ::fresh(at->second) && at->second.pick.began;
  ::given[page] = {pick, TEXTURE::GET::frame()};
  ::given[page].pick.began = pick.began || began;
}

auto PHOTO::VIEWS::PICKED::take(STRING::Hot page) -> std::optional<Pick> {
  const auto at = ::given.find(page);
  if (at == ::given.end()) return std::nullopt;
  const Given one = at->second;
  ::given.erase(at);
  return ::fresh(one) ? std::optional(one.pick) : std::nullopt;
}

auto PHOTO::VIEWS::PICKED::GET::asked() -> STRING::Hot {
  return ::first().page;
}

auto PHOTO::VIEWS::PICKED::GET::line() -> STRING::Hot { return ::first().line; }
