// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#pragma GCC optimize("no-trapping-math")
#include "composite.lay.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::COMPOSITE;
using PICTURE::Strip;

struct Shares {
  Amount bare, mixed, under;
};

void shared(const Float *alpha, const Float *above, Flag atop, Shares &shares) {
  const Float open = atop ? 0.0f : 1.0f;
  Float *bare = shares.bare.data(), *mixed = shares.mixed.data();
  Float *under = shares.under.data();
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at) {
    bare[at] = above[at] * (1.0f - alpha[at]) * open;
    mixed[at] = above[at] * alpha[at];
    under[at] = 1.0f - above[at];
  }
}

void added(
  Float *under, const Float *top, const Float *mixed, const Shares &shares) {
  const Float *bare = shares.bare.data(), *both = shares.mixed.data();
  const Float *rest = shares.under.data();
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at)
    under[at] =
      bare[at] * top[at] + both[at] * mixed[at] + rest[at] * under[at];
}

void covered(Float *alpha, const Float *above) {
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at)
    alpha[at] = above[at] + alpha[at] * (1.0f - above[at]);
}

void joined(
  Strip &under, const Strip &top, const Strip &mixed, const Amount &above,
  Flag atop) {
  Shares shares;
  ::shared(under.alpha.data(), above.data(), atop, shares);
  ::added(under.red.data(), top.red.data(), mixed.red.data(), shares);
  ::added(under.green.data(), top.green.data(), mixed.green.data(), shares);
  ::added(under.blue.data(), top.blue.data(), mixed.blue.data(), shares);
  if (!atop) ::covered(under.alpha.data(), above.data());
}

}  // namespace

void PHOTO::COMPOSITE::lay(
  Strip &under, const Strip &top, const Amount &by, const Mode &mode,
  Flag atop) {
  Amount above;
  const Float *alpha = top.alpha.data(), *weight = by.data();
  Float *to = above.data();
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at) to[at] = alpha[at] * weight[at];
  if (mode.blend == GRAINED) grain(above, under.from);
  if (none(above)) return;
  if (mode.mix == nullptr || none(under.alpha))
    return plain(under, top, above, atop);
  Strip base = under, mixed;
  straighten(base);
  mode.mix(base, top, mixed);
  ::joined(under, top, mixed, above, atop);
}

void PHOTO::COMPOSITE::adjust(
  Strip &under, const PICTURE::Point &point, const Amount &by,
  const Mode &mode) {
  Strip made = under;
  straighten(made);
  point(made);
  made.alpha.fill(1.0f);
  lay(under, made, by, mode, true);
}
