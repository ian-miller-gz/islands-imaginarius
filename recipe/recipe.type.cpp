// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using SHEET::Field;

constexpr Float FAR = 32768;
constexpr Float PART = 100;
constexpr Float ODD = 10000;

const Vector<Field> FIELDS = {
  {.id = "x", .least = -FAR, .most = FAR, .places = 1},
  {.id = "y", .least = -FAR, .most = FAR, .places = 1},
  {.id = "wide", .most = FAR, .places = 1, .bend = 3},
  {.id = "angle", .least = -180, .most = 180, .places = 1},
  {"size", SHEET::NUMBER, 1, 1296, 48, 1, 3, {}, false, 0, SHEET::SIZE},
  {.id = "leading", .most = 5000, .places = 1, .bend = 3},
  {.id = "tracking", .least = -200, .most = 1000},
  {.id = "align",
   .kind = SHEET::MARKS,
   .words = {"text.left", "text.centre", "text.right"}},
  {.id = "smooth", .kind = SHEET::TICK, .resting = 1},
  {.id = "fill", .kind = SHEET::COLOUR},
  {.id = "stretch", .least = -ODD, .most = ODD, .resting = PART, .places = 2},
  {.id = "slant", .least = -ODD, .most = ODD, .places = 2}};

auto reader(const PICTURE::Recipe &recipe) {
  return [&recipe](STRING::Hot id) { return double(RECIPE::told(recipe, id)); };
}

auto word(const PICTURE::Recipe &recipe, LETTERS::Word word) -> String {
  return Whole(word) < recipe.words.size() ? recipe.words[word] : "";
}

auto found(const PICTURE::Recipe &recipe) -> FONTS::Found {
  return FONTS::found(
    ::word(recipe, LETTERS::FAMILY), ::word(recipe, LETTERS::STYLE),
    ::word(recipe, LETTERS::PLACE));
}

auto path(const PICTURE::Recipe &recipe) -> PATH::Path {
  return PATH::turned(LETTERS::laid(recipe).path, LETTERS::turn(recipe));
}

const Flag filed = VECTOR::offer(
  {{.name = "type", .title = "type.title", .fields = ::FIELDS},
   ::path,
   LETTERS::turned});

}  // namespace

auto PHOTO::RECIPE::LETTERS::laid(const PICTURE::Recipe &recipe)
  -> FONTS::Laid {
  const auto told = ::reader(recipe);
  return FONTS::laid(
    {::word(recipe, TEXT), told("size"), told("leading"), told("tracking"),
     told("wide"), FONTS::Align(Whole(told("align")))},
    *::found(recipe).font);
}

auto PHOTO::RECIPE::LETTERS::stands(const PICTURE::Recipe &recipe) -> Flag {
  return ::found(recipe).own;
}
