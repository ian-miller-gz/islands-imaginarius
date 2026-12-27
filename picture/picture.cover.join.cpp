// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "picture.cover.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Whole FULL = PALETTE::WHOLE;

auto greater(Whole one, Whole other) -> Whole { return std::max(one, other); }
auto lesser(Whole one, Whole other) -> Whole { return std::min(one, other); }
auto taken(Whole one, Whole other) -> Whole {
  return (one * (::FULL - other) + ::FULL / 2) / ::FULL;
}

auto even(const Shade &shade) -> Flag { return !shade || shade == whole(); }

template <auto Join>
auto laid(const Shade &one, const Shade &other, Size inside) -> Shade {
  const Cells &first = cells(one), &second = cells(other);
  if (::even(one) && ::even(other))
    return Join(first[0], second[0]) == 0 ? nullptr : whole();
  auto made = std::make_shared<Cells>();
  for (Whole at = 0; at < made->size(); ++at)
    (*made)[at] = Channel(Join(first[at], second[at]));
  if (*made == first) return one;
  if (*made == second) return other;
  return settled(std::move(made), inside);
}

template <auto Join>
auto joined(const Cover &one, const Cover &other) -> Cover {
  if (other.size != one.size)
    return ::joined<Join>(one, shifted(other, 0, 0, one.size));
  return covered(
    one.size, Channel(Join(one.rest, other.rest)), [&](Whole tile) {
      return ::laid<Join>(
        shade(one, tile), shade(other, tile), room(one.size, tile));
    });
}

}  // namespace

auto PHOTO::PICTURE::added(const Cover &one, const Cover &other) -> Cover {
  return ::joined<::greater>(one, other);
}

auto PHOTO::PICTURE::both(const Cover &one, const Cover &other) -> Cover {
  return ::joined<::lesser>(one, other);
}

auto PHOTO::PICTURE::less(const Cover &one, const Cover &other) -> Cover {
  return ::joined<::taken>(one, other);
}

auto PHOTO::PICTURE::rest(const Cover &cover) -> Cover {
  return less({cover.size, PALETTE::WHOLE, nullptr}, cover);
}
