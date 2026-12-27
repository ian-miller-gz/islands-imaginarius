// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "resize.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RESIZE::Standing;

constexpr STRING::Hot WIDTH = "resize.width", HEIGHT = "resize.height";
constexpr STRING::Hot DOTS = "resize.dots";
constexpr double WHOLE = 100, TENTHS = 10;
constexpr Integer LARGEST = 100000, DENSEST = 9999;
constexpr Whole REACH = 600;

auto shown(Whole side, Whole old, Flag percent) -> double {
  return percent ? ::WHOLE * double(side) / double(old) : double(side);
}

auto sided(double value, Whole old, Flag percent) -> Whole {
  const double side = percent ? value * double(old) / ::WHOLE : value;
  return Whole(std::clamp(std::round(side), 1.0, double(::LARGEST)));
}

auto text(double value) -> String {
  const double tenths = std::round(value * ::TENTHS) / ::TENTHS;
  return tenths == std::round(tenths) ? std::format("{:.0f}", tenths)
                                      : std::format("{:.1f}", tenths);
}

auto given(GUI::Handle page, STRING::Hot id, double standing) -> double {
  if (GUI::GET::dialled(page, id)) return double(GUI::GET::value(page, id));
  if (!RESIZE::typed(page, id)) return standing;
  const String said = STRING::trim(String(GUI::GET::text(page, id)));
  if (said == ::text(standing)) return standing;
  return double(STRING::number<Float>(said, Float(standing)));
}

void wrote(GUI::Handle page, STRING::Hot id, Whole side, Whole old) {
  const Flag percent = RESIZE::standing().percent;
  const double value = ::shown(side, old, percent);
  const double most = percent ? 2 * ::WHOLE : 2 * double(old);
  if (!GUI::GET::held(page)) {
    GUI::Dial dial = GUI::GET::dial(page, id);
    dial.least = 1;
    dial.most = Float(std::max({most, value, 3.0}));
    dial.resting = Float(value);
    dial.steps = Whole(dial.most - dial.least);
    GUI::set(page, id, dial);
  }
  GUI::set(page, id, GUI::Value{Float(value)});
  if (!GUI::GET::seated(page) || GUI::GET::editing(page) != id)
    GUI::set(page, id, GUI::Text{::text(value)});
}

}  // namespace

void PHOTO::VIEWS::RESIZE::read(GUI::Handle page) {
  Standing &now = standing();
  const auto [wide, high] = SESSION::DOCUMENTS::GET::picture(now.document).size;
  const double x = ::shown(now.size.w, wide, now.percent);
  const double y = ::shown(now.size.h, high, now.percent);
  const double w = ::given(page, ::WIDTH, x), h = ::given(page, ::HEIGHT, y);
  const double full = ::WHOLE;
  if (w != x) {
    now.size.w = ::sided(w, wide, now.percent);
    const double part = now.percent ? w : full * double(now.size.w) / wide;
    if (now.linked) now.size.h = ::sided(part, high, true);
  } else if (h != y) {
    now.size.h = ::sided(h, high, now.percent);
    const double part = now.percent ? h : full * double(now.size.h) / high;
    if (now.linked) now.size.w = ::sided(part, wide, true);
  }
  const double dots = std::round(::given(page, ::DOTS, double(now.dots)));
  now.dots = std::clamp<Integer>(Integer(dots), 1, ::DENSEST);
}

void PHOTO::VIEWS::RESIZE::write(GUI::Handle page) {
  const Standing &now = standing();
  const auto [wide, high] = SESSION::DOCUMENTS::GET::picture(now.document).size;
  ::wrote(page, ::WIDTH, now.size.w, wide);
  ::wrote(page, ::HEIGHT, now.size.h, high);
  NUMBER::write(
    page, {::DOTS, now.dots, 1, std::max<Integer>(now.dots, ::REACH)});
}
