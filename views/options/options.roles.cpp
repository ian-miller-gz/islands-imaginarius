// SPDX-License-Identifier: AGPL-3.0-or-later
#include "options.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using ROSTER::Tool;

constexpr Float QUARTER = 25.0f;

auto (*spared)(SHEET::Role role, Float value) -> Flag = nullptr;
void (*raised)(const RAISED::Control &at) = nullptr;

auto stepped(const SHEET::Field &field, Float now, Integer turns) -> Float {
  if (field.role == SHEET::SIZE) return SHEET::sized(now, turns);
  return now + Float(turns) * ::QUARTER;
}

auto put(SHEET::Role role, auto &&another) -> Flag {
  const Tool &tool = ROSTER::GET::options();
  if (tool.options == nullptr || tool.set == nullptr) return false;
  const Whole field = SHEET::number(*tool.options, role);
  if (field == NONE) return false;
  SHEET::Values values = SHEET::held(*tool.options, tool.got());
  Float &now = values[SHEET::place(*tool.options, field, 0, values)];
  now = another(tool.options->fields[field], now);
  tool.set(SHEET::held(*tool.options, std::move(values)));
  return true;
}

}  // namespace

auto PHOTO::VIEWS::OPTIONS::turn(SHEET::Role role, Integer turns) -> Flag {
  return ::put(role, [turns](const SHEET::Field &field, Float now) {
    return ::stepped(field, now, turns);
  });
}

auto PHOTO::VIEWS::OPTIONS::give(SHEET::Role role, Float value) -> Flag {
  const auto set = [value](const SHEET::Field &, Float) { return value; };
  if (::put(role, set)) return true;
  return ::spared != nullptr && ::spared(role, value);
}

void PHOTO::VIEWS::OPTIONS::spare(
  auto (*take)(SHEET::Role role, Float value) -> Flag) {
  ::spared = take;
}

void PHOTO::VIEWS::OPTIONS::tipped(void (*raise)(const RAISED::Control &at)) {
  ::raised = raise;
}

auto PHOTO::VIEWS::OPTIONS::tips() -> Flag { return ::raised != nullptr; }

void PHOTO::VIEWS::OPTIONS::press(GUI::Handle page) {
  if (::raised == nullptr || !GUI::GET::clicked(page, TIP)) return;
  ::raised({NAME, TIP});
}

auto PHOTO::VIEWS::OPTIONS::GET::told(std::string_view id) -> Float {
  const Tool &tool = ROSTER::GET::options();
  if (tool.options == nullptr || tool.got == nullptr) return 0.0f;
  return SHEET::told(*tool.options, tool.got(), id);
}
