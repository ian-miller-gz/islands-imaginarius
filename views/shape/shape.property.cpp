// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../../text.hpp"
#include "../../work.hpp"
#include "../views.property.hpp"
#include "shape.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::PICTURE;

auto rule(const Picture &picture) -> Rule {
  const Layer &layer = PICTURE::layer(picture, picture.aimed);
  const Flag drawn =
    layer.form == PICTURE::TYPE || layer.form == PICTURE::SHAPE;
  const Flag known =
    drawn && layer.rule && RECIPE::VECTOR::figure(layer.rule->name) != nullptr;
  return known ? layer.rule : nullptr;
}

auto sheet(const Picture &picture) -> const SHEET::Sheet * {
  return &RECIPE::VECTOR::figure(::rule(picture)->name)->sheet;
}

auto changed(const Picture &picture, const SHEET::Values &values) -> Edit {
  const Rule now = ::rule(picture);
  const Rule next = RECIPE::made(now->name, values, now->words);
  return PICTURE::edit(
    STACKED, picture,
    TOOLS::VECTOR::remade(picture, next, WORK::CREW::share(0.0f)),
    PICTURE::layer(picture, picture.aimed).form == PICTURE::TYPE
      ? "act.type.changed"
      : "act.shape.changed");
}

auto headed(const Picture &picture) -> PROPERTY::Head {
  const String &figure = ::rule(picture)->name;
  return {
    PICTURE::layer(picture, picture.aimed).facts.name,
    "mark." + (figure == RECIPE::FIGURE::PATH ? String("pen") : figure)};
}

auto placed(const Picture &picture) -> String {
  const auto [from, to] =
    PHOTO::PATH::extent(RECIPE::VECTOR::path(*::rule(picture)));
  const auto whole = [](double one) {
    return std::to_string(std::lround(one));
  };
  return PHOTO::TEXT::fill(
    "property.place", {whole(to.x - from.x), whole(to.y - from.y),
                       whole(from.x), whole(from.y)});
}

const Flag filed = PROPERTY::offer(
  PROPERTY::Case{
    .name = "shape",
    .rank = 30,
    .suits = [](const Picture &picture) { return ::rule(picture) != nullptr; },
    .head = ::headed,
    .said = ::placed,
    .sheet = ::sheet,
    .got = [](const Picture &picture) { return ::rule(picture)->values; },
    .made = ::changed});

}  // namespace
