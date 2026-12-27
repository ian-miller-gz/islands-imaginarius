// SPDX-License-Identifier: AGPL-3.0-or-later
#include "retouch.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using STROKE::Engine;
using STROKE::Press;

constexpr Float CENT = 100.0f;
constexpr Float SLOW = 25;

auto told(STRING::Hot tool, STRING::Hot field) -> Float {
  return OWN::value(tool, field) / ::CENT;
}

auto laid(const Press &press, TOOLS::Source source, STRING::Hot act) -> Engine {
  Engine engine = STROKE::engine(
    press, {.source = std::move(source), .manner = TOOLS::REPLACE}, ::SLOW);
  engine.act = act;
  return engine;
}

template <const STRING::Hot &TOOL, Flag BURNS>
auto toned(const Press &press) -> Engine {
  const Flag burns = BURNS != press.alt;
  const auto range = TOOLS::DODGE::Range(Whole(OWN::value(TOOL, "range")));
  return ::laid(
    press,
    TOOLS::DODGE::source(
      TOOLS::DODGE::curve(range, ::told(TOOL, "exposure"), burns),
      OWN::value(TOOL, "keeps") > 0.0f),
    burns ? "act.burn" : "act.dodge");
}

auto sponged(const Press &press) -> Engine {
  const Flag saturates = OWN::value(RETOUCH::SPONGE, "way") > 0.0f;
  return ::laid(
    press, TOOLS::DODGE::sponge(::told(RETOUCH::SPONGE, "flow"), saturates),
    "act.sponge");
}

template <const STRING::Hot &TOOL, Flag SHARPENS>
auto focused(const Press &press) -> Engine {
  const Flag sharpens = SHARPENS != press.alt;
  const Float strength = ::told(TOOL, "strength");
  auto reader = TOOLS::CLONE::reader(
    press.picture,
    OWN::value(TOOL, "all") > 0.0f ? TOOLS::CLONE::ALL : TOOLS::CLONE::CURRENT);
  const PICTURE::Size size = press.picture.size;
  if (sharpens)
    return ::laid(
      press, TOOLS::FOCUS::sharpened(std::move(reader), size, strength),
      "act.sharpen");
  return ::laid(
    press, TOOLS::FOCUS::blurred(std::move(reader), size, strength),
    "act.blur");
}

const Flag filed =
  STROKE::offer(
    {.tool = RETOUCH::DODGE,
     .act = "act.dodge",
     .begin = ::toned<RETOUCH::DODGE, false>,
     .alt = true}) &&
  STROKE::offer(
    {.tool = RETOUCH::BURN,
     .act = "act.burn",
     .begin = ::toned<RETOUCH::BURN, true>,
     .alt = true}) &&
  STROKE::offer(
    {.tool = RETOUCH::SPONGE, .act = "act.sponge", .begin = ::sponged}) &&
  STROKE::offer(
    {.tool = RETOUCH::BLUR,
     .act = "act.blur",
     .begin = ::focused<RETOUCH::BLUR, false>,
     .alt = true}) &&
  STROKE::offer(
    {.tool = RETOUCH::SHARPEN,
     .act = "act.sharpen",
     .begin = ::focused<RETOUCH::SHARPEN, true>,
     .alt = true});

}  // namespace
