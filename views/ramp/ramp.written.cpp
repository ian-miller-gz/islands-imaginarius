// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <sstream>

#include "../../views.hpp"

namespace {
using namespace PHOTO;

const SHEET::Sheet SHEET = {
  .name = "ramp", .fields = {{.id = "colours", .kind = SHEET::RAMP}}};

}  // namespace

auto PHOTO::VIEWS::RAMP::written(const Ramp &ramp) -> String {
  SHEET::Values values;
  RECIPE::STOPS::put(values, 0, ramp);
  String line;
  for (const Float one : SHEET::held(::SHEET, std::move(values)))
    line += std::format("{}{:g}", line.empty() ? "" : " ", one);
  return line;
}

auto PHOTO::VIEWS::RAMP::read(const String &text) -> Ramp {
  std::istringstream words(text);
  SHEET::Values values;
  for (Float one = 0; words >> one;) values.push_back(one);
  return RECIPE::STOPS::ramp(SHEET::held(::SHEET, std::move(values)), 0);
}
