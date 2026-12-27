// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.trial.internal.hpp"

namespace {
using namespace PHOTO;
using VIEWS::TRIAL::state;

constexpr Float POINT = 0.00002f, KERNEL = 0.001f;

Map<String, Float> rates;

auto named() -> String {
  const PICTURE::Rule &rule = state().want->rule;
  return rule ? rule->name : String{};
}

}  // namespace

auto PHOTO::VIEWS::TRIAL::rate() -> Float {
  const auto found = ::rates.find(::named());
  if (found != ::rates.end()) return found->second;
  const PICTURE::Rule &rule = state().want->rule;
  const RECIPE::Row *row = rule ? RECIPE::row(rule->name) : nullptr;
  return row == nullptr || row->use == RECIPE::ADJUST ? ::POINT : ::KERNEL;
}

void PHOTO::VIEWS::TRIAL::learn(Float seconds) {
  ::rates.insert_or_assign(::named(), seconds);
}
