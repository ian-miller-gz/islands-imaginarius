// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.select.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Cover;
using PICTURE::Mask;

template <typename Kind>
auto joined(const Kind &standing, const Kind &made, Whole join) -> Kind {
  using Joined = auto (*)(const Kind &standing, const Kind &made)->Kind;
  static constexpr Joined JOINED[] = {
    [](const Kind &, const Kind &made) { return made; }, PICTURE::added,
    PICTURE::less, PICTURE::both};
  return JOINED[join](standing, made);
}

}  // namespace

auto PHOTO::TOOLS::SELECT::joined(
  const Mask &standing, const Mask &made, Join join) -> Mask {
  return ::joined<Mask>(standing, made, join);
}

auto PHOTO::TOOLS::SELECT::joined(
  const Cover &standing, const Cover &made, Join join) -> Cover {
  return ::joined<Cover>(standing, made, join);
}

auto PHOTO::TOOLS::SELECT::rest(const Mask &standing, PICTURE::Size size)
  -> Mask {
  return PICTURE::rest(standing.size == size ? standing : Mask{size, {}});
}
