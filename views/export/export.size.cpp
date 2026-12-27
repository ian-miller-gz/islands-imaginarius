// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../text.hpp"
#include "export.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace SENT = SESSION::EXPORT;

constexpr STRING::Hot SIDES = "export.sides", SIZE = "export.size";
constexpr Float KILO = 1e3f, MEGA = 1e6f, SMALL = 1e4f;

auto written(Whole bytes) -> String {
  const Float all = Float(bytes);
  if (all >= ::MEGA)
    return PHOTO::TEXT::fill(
      "export.bytes", {std::format("{:.1f}", all / ::MEGA)});
  const Whole tenths = all < ::SMALL ? 1 : 0;
  return PHOTO::TEXT::fill(
    "export.kilobytes", {std::format("{:.{}f}", all / ::KILO, tenths)});
}

}  // namespace

void PHOTO::VIEWS::EXPORT::size(GUI::Handle page) {
  const auto &[document, folder, name, choice, size] = standing();
  const PICTURE::Size sides = SENT::GET::sides(document, choice);
  const Flag fits = SENT::GET::fits(sides, choice);
  if (!SENT::GET::working(document)) SENT::measure(document, choice);
  const std::optional<Whole> bytes = SENT::GET::measured(document, choice);
  if (bytes) standing().size = ::written(*bytes);
  if (size.empty()) standing().size = PHOTO::TEXT::get("export.measuring");
  GUI::set(
    page, ::SIDES, GUI::Text{std::format("{} x {}", sides.w, sides.h)});
  GUI::set(page, ::SIDES, GUI::Style{fits ? "ink" : "refused"});
  GUI::set(page, ::SIZE, GUI::Text{fits ? size : String()});
  GUI::set(page, ::SIZE, GUI::Style{bytes ? "ink" : "muted"});
}
