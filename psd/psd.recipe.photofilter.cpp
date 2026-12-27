// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <optional>

#include "psd.lab.hpp"
#include "psd.rule.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole VERSION = 2, LANES = 3, WORD = 257;
constexpr Whole LAB = 7;
constexpr double HUNDRED = 100;

auto coloured(const Numbers &all) -> Whole {
  const SHEET::Sheet &sheet = all.row->sheet;
  return SHEET::place(sheet, SHEET::find(sheet, "colour"), 0, all.values);
}

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  Block block{.key = "phfl", .body = {}};
  put(block.body, VERSION, 2);
  put(block.body, 0, 2);
  const Numbers all{RECIPE::row(recipe.name), recipe.values};
  const Whole at = ::coloured(all);
  for (Whole lane = 0; lane <= LANES; ++lane)
    put(
      block.body, lane == LANES ? 0 : Integer(all.values[at + lane]) * WORD, 2);
  put(block.body, PSD::told(recipe, "density"), 4);
  put(block.body, PSD::told(recipe, "keep"), 1);
  return {block};
}

auto colour(Body &body) -> std::optional<PALETTE::Colour> {
  const Whole space = whole(body, 2);
  std::array<Integer, LANES + 1> all{};
  for (Integer &one : all) one = integer(body, 2);
  const auto part = [&](Whole at) { return double(all[at]) / HUNDRED; };
  if (space == LAB) return lab(part(0), part(1), part(2));
  if (space != 0) return {};
  const auto byte = [&](Whole at) {
    return PALETTE::Channel((all[at] & 0xffff) / Integer(WORD));
  };
  return PALETTE::Colour{byte(0), byte(1), byte(2), PALETTE::WHOLE};
}

auto made(Body body) -> Taken {
  Numbers all = numbers("photofilter");
  if (whole(body, 2) != VERSION || all.row == nullptr) return {};
  const auto own = ::colour(body);
  if (!own) return {};
  const Whole at = ::coloured(all);
  all.values[at] = own->red;
  all.values[at + 1] = own->green;
  all.values[at + 2] = own->blue;
  set(all, "density", Float(whole(body, 4)));
  set(all, "keep", whole(body, 1) != 0 ? 1 : 0);
  return {body.good ? made(std::move(all)) : nullptr};
}

const Flag filed = offer({"photofilter", "phfl", ::told, ::made});

}  // namespace
