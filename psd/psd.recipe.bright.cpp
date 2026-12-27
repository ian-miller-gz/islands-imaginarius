// SPDX-License-Identifier: AGPL-3.0-or-later
#include "psd.rule.hpp"
#include "psd.terms.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr std::int64_t MEAN = 127;

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  const std::int64_t brightness = PSD::told(recipe, "brightness");
  const std::int64_t contrast = PSD::told(recipe, "contrast");
  Block old{.key = "brit", .body = {}}, own{.key = "CgEd", .body = {}};
  put(old.body, brightness, 2);
  put(old.body, contrast, 2);
  put(old.body, MEAN, 2);
  put(old.body, 0, 1);
  begin(own.body, 7);
  number(own.body, "Vrsn", 1);
  number(own.body, "Brgh", brightness);
  number(own.body, "Cntr", contrast);
  number(own.body, "means", MEAN);
  tick(own.body, "Lab ", false);
  tick(own.body, "useLegacy", false);
  tick(own.body, "Auto", false);
  return {old, own};
}

auto made(double brightness, double contrast) -> PICTURE::Rule {
  Numbers all = numbers("bright");
  set(all, "brightness", Float(brightness));
  set(all, "contrast", Float(contrast));
  return made(std::move(all));
}

auto old(Body body) -> Taken {
  const Integer brightness = integer(body, 2), contrast = integer(body, 2);
  if (!body.good) return {};
  return {::made(double(brightness), double(contrast)), true};
}

auto newer(Body body) -> Taken {
  const Terms all = terms(body);
  if (!all.contains("Brgh") || !all.contains("Cntr")) return {};
  return {
    ::made(number(all, "Brgh"), number(all, "Cntr")),
    number(all, "useLegacy") != 0};
}

const Flag filed = offer({"bright", "CgEd", ::told, ::newer}) &&
                   offer({"bright", "brit", ::told, ::old});

}  // namespace
