// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "export.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace SENT = SESSION::EXPORT;

enum Cell { QUALITY, PERCENT, WIDE, HIGH };

constexpr Float BEND = 2.0f;

SHEET::Sheet sheet = {
  .name = VIEWS::EXPORT::NAME,
  .title = "export.title",
  .fields = {
    {.id = "quality", .least = 1, .most = 100, .resting = 90},
    {.id = "percent",
     .least = SENT::LEAST,
     .most = SENT::MOST,
     .resting = SENT::FULL,
     .bend = ::BEND},
    {.id = "wide", .least = 1, .most = PICTURE::MOST, .resting = 1},
    {.id = "high", .least = 1, .most = PICTURE::MOST, .resting = 1}}};

}  // namespace

void PHOTO::VIEWS::EXPORT::numbered(SENT::Choice &choice) {
  const Whole document = standing().document;
  const auto [w, h] = SENT::GET::sides(document, choice);
  const auto [wide, high] = SESSION::DOCUMENTS::GET::picture(document).size;
  const Vector<Float> before = {
    Float(choice.quality), choice.percent, Float(w), Float(h)};
  ::sheet.fields[WIDE].resting = Float(wide);
  ::sheet.fields[HIGH].resting = Float(high);
  VALUES::Standing now{before};
  static_cast<void>(VALUES::turn(VIEWS::EXPORT::NAME, ::sheet, now));
  VALUES::loosen(VIEWS::EXPORT::NAME, ::sheet);
  choice.quality = Whole(std::llround(now.values[QUALITY]));
  choice.percent = now.values[PERCENT];
  if (now.values[WIDE] != before[WIDE])
    choice.percent = SENT::FULL * now.values[WIDE] / Float(wide);
  if (now.values[HIGH] != before[HIGH])
    choice.percent = SENT::FULL * now.values[HIGH] / Float(high);
  choice.percent =
    std::clamp(choice.percent, Float(SENT::LEAST), Float(SENT::MOST));
}
