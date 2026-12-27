// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../../session.hpp"
#include "type.kept.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RECIPE::VECTOR::number, RECIPE::VECTOR::with;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SIZE = "size";
constexpr Float RESTING = 48, PLAIN = 1000;
Float last = RESTING;

auto suited(PICTURE::Size size) -> Float {
  return ::RESTING * std::max(1.0f, std::round(Float(size.w) / ::PLAIN));
}

auto changed(const PICTURE::Rule &rule, Float from, Float to) -> PICTURE::Rule {
  return number(*rule, ::SIZE) == from ? with(rule, ::SIZE, {to}) : rule;
}

void fronted(Whole document) {
  if (document == 0) return;
  const Float size = ::suited(DOCUMENTS::GET::picture(document).size);
  TYPING::next() = ::changed(TYPING::next(), ::last, size);
  ::last = size;
}

const Flag filed = DOCUMENTS::offer({.name = "letters", .fronted = ::fronted});

}  // namespace

auto PHOTO::VIEWS::TYPING::rested() -> PICTURE::Rule {
  return ::changed(next(), ::last, ::RESTING);
}

void PHOTO::VIEWS::TYPING::rest(const PICTURE::Rule &rule) {
  next() = ::changed(rule, ::RESTING, ::last);
}
