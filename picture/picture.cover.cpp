// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "picture.cover.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Channel WHOLE = PALETTE::WHOLE;

auto even(Channel value) -> const Shade & {
  static const auto made = [] {
    std::array<Shade, ::WHOLE + 1> all;
    for (Whole one = 0; one < all.size(); ++one) {
      auto cells = std::make_shared<Cells>();
      cells->fill(Channel(one));
      all[one] = std::move(cells);
    }
    return all;
  }();
  return made[value];
}

auto tabled(const Shade &shade, Channel rest) -> Shade {
  const Shade &held = shade ? shade : ::even(0);
  return held == ::even(rest) ? nullptr : held;
}

auto resolved(const Shade &held) -> Shade {
  return held == ::even(0) ? nullptr : held;
}

auto stood(Size size, Channel rest, Vector<Shade> table) -> Cover {
  if (std::ranges::none_of(table, [](const Shade &one) { return Flag(one); }))
    return {size, rest, nullptr};
  return {size, rest, std::make_shared<const Vector<Shade>>(std::move(table))};
}

}  // namespace

auto PHOTO::PICTURE::whole() -> const Shade & { return ::even(::WHOLE); }

auto PHOTO::PICTURE::cells(const Shade &shade) -> const Cells & {
  return shade ? *shade : *::even(0);
}

auto PHOTO::PICTURE::settled(const Shade &shade, Size inside) -> Shade {
  if (!shade || shade == whole()) return shade;
  Channel least = ::WHOLE, most = 0;
  for (Whole y = 0; y < inside.h; ++y)
    for (Whole x = 0; x < inside.w; ++x) {
      const Channel one = (*shade)[y * SIDE + x];
      least = std::min(least, one);
      most = std::max(most, one);
    }
  if (most == 0) return nullptr;
  return least == ::WHOLE ? whole() : shade;
}

auto PHOTO::PICTURE::shade(const Cells &cells) -> Shade {
  return settled(std::make_shared<const Cells>(cells), {SIDE, SIDE});
}

auto PHOTO::PICTURE::shade(const Cover &cover, Whole tile) -> Shade {
  if (tile >= tiles(cover.size)) return nullptr;
  if (cover.table && tile < cover.table->size())
    if (const Shade &held = (*cover.table)[tile]) return ::resolved(held);
  return ::resolved(::even(cover.rest));
}

auto PHOTO::PICTURE::covered(
  Size size, Channel rest, const std::function<Shade(Whole tile)> &made)
  -> Cover {
  Vector<Shade> table(tiles(size));
  for (Whole tile = 0; tile < table.size(); ++tile)
    table[tile] = ::tabled(made(tile), rest);
  return ::stood(size, rest, std::move(table));
}

auto PHOTO::PICTURE::with(const Cover &cover, const Vector<Dab> &dabs)
  -> Cover {
  Vector<Shade> table =
    cover.table ? *cover.table : Vector<Shade>(tiles(cover.size));
  for (const auto &[tile, laid] : dabs)
    if (tile < table.size())
      table[tile] = ::tabled(settled(laid, room(cover.size, tile)), cover.rest);
  return ::stood(cover.size, cover.rest, std::move(table));
}
