// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "psd.effects.read.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;
using EFFECTS::Effect, EFFECTS::Stated;

constexpr STRING::Hot OTHERS[] = {
  "IrGl",
  "ebbl",
  "ChFX",
  "GrFl",
  "patternFill",
  "gradientFillMulti/0",
  "gradientFillMulti/1"};
constexpr Whole MOST = 10;

auto standing(const Stated &stated, const Effect &effect) -> Vector<String> {
  Vector<String> paths = {String(effect.term) + "/"};
  for (Whole at = 0; at < ::MOST && *effect.many != '\0'; ++at)
    paths.push_back(std::format("{}/{}/", effect.many, at));
  std::erase_if(paths, [&stated](const String &path) {
    return number(stated.terms, path + "enab") == 0 &&
           number(stated.terms, path + "present") == 0;
  });
  return paths;
}

void taken(const Stated &stated, const Effect &effect, EFFECTS::Read &read) {
  for (const String &path : ::standing(stated, effect)) {
    const Flag shows = number(stated.terms, path + "enab") != 0;
    Taken one = EFFECTS::made(stated, effect, path);
    const Flag second =
      RECIPE::STYLE::found(read.rules, effect.recipe) != nullptr;
    read.lost = read.lost || (shows && (second || !one.rule || one.near));
    if (one.rule && !second)
      read.rules = RECIPE::STYLE::put(std::move(read.rules), one.rule);
  }
}

}  // namespace

auto PHOTO::PSD::EFFECTS::read(Body body) -> Read {
  static_cast<void>(whole(body, 4));
  const Stated stated{terms(body), words(body)};
  Read read;
  const auto master = stated.terms.find("masterFXSwitch");
  if (master == stated.terms.end() || master->second == 0) return read;
  for (const Effect &effect : all()) ::taken(stated, effect, read);
  for (const STRING::Hot other : ::OTHERS)
    if (number(stated.terms, String(other) + "/enab") != 0) read.lost = true;
  return read;
}
