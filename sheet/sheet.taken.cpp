// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "sheet.values.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SHEET;

constexpr Float FULL = 255, PART = 100;

auto kept(Float value, Float least, Float most) -> Float {
  return std::min(std::max(value, least), most);
}

auto byte(Float value) -> Float { return std::round(::kept(value, 0, ::FULL)); }

auto single(const Field &field, Float value) -> Float {
  if (field.kind == TICK) return value >= 0.5f ? 1 : 0;
  if (field.kind == NUMBER) return ::kept(value, field.least, field.most);
  const Float last =
    field.words.empty() ? field.most : Float(field.words.size() - 1);
  return std::round(::kept(value, 0, last));
}

void ramped(Values &run) {
  const Whole second = 1 + Whole(std::round(run[0])) * 4;
  for (Whole at = 0; at < run.size(); ++at)
    if (at == 0 || at == second)
      run[at] = std::round(run[at]);
    else if (at < second && at % 4 != 1)
      run[at] = ::byte(run[at]);
    else
      run[at] = ::kept(run[at], 0, ::PART);
}

void curved(Values &run) {
  run[0] = std::round(run[0]);
  for (Whole at = 1; at < run.size(); ++at)
    run[at] = ::kept(run[at], 0, ::FULL);
}

}  // namespace

auto PHOTO::SHEET::taken(const Field &field, const Values &values, Whole at)
  -> Values {
  const Whole count = length(field, values, at);
  if (count == 0 || at + count > values.size()) return {};
  Values run(
    values.begin() + Integer(at), values.begin() + Integer(at + count));
  if (std::ranges::any_of(run, [](Float one) { return !std::isfinite(one); }))
    return {};
  if (field.kind == COLOUR)
    std::ranges::transform(run, run.begin(), ::byte);
  else if (field.kind == RAMP)
    ::ramped(run);
  else if (field.kind == CURVE)
    ::curved(run);
  else
    run[0] = ::single(field, run[0]);
  return run;
}
