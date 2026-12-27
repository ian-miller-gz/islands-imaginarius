// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#pragma GCC optimize("no-trapping-math")
#include "composite.lay.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::COMPOSITE;

void covered(
  Amount &under, const Amount &top, const Amount &part, const Amount &rest) {
  Float *to = under.data();
  const Float *from = top.data(), *over = part.data(), *below = rest.data();
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at)
    to[at] = over[at] * from[at] + below[at] * to[at];
}

void raised(Amount &alpha, const Amount &above, const Amount &rest) {
  Float *to = alpha.data();
  const Float *part = above.data(), *below = rest.data();
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at) to[at] = part[at] + to[at] * below[at];
}

auto held(const Amount &above, const Amount &alpha) -> Amount {
  Amount made;
  Float *to = made.data();
  const Float *part = above.data(), *under = alpha.data();
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at) to[at] = part[at] * under[at];
  return made;
}

}  // namespace

void PHOTO::COMPOSITE::plain(
  PICTURE::Strip &under, const PICTURE::Strip &top, const Amount &above,
  Flag atop) {
  Amount part = above, rest;
  if (atop) part = ::held(above, under.alpha);
  const Float *from = above.data();
  Float *to = rest.data();
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at) to[at] = 1.0f - from[at];
  ::covered(under.red, top.red, part, rest);
  ::covered(under.green, top.green, part, rest);
  ::covered(under.blue, top.blue, part, rest);
  if (!atop) ::raised(under.alpha, above, rest);
}
