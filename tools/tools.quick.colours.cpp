// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <array>
#include <cmath>

#include "tools.quick.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::QUICK;

constexpr Float DUST = 0.0005f;
constexpr Float RARE = 0.01f;
constexpr Float FIRM = 4;
constexpr Float OWN = 0.7f;

struct Counts {
  Vector<Float> bins = Vector<Float>(CLEAR + 1);
  Vector<Float> grades = Vector<Float>(GRADES);
  Float sum = 0;
};

void spread(Vector<Float> &bins, Whole step, Whole count, Whole all) {
  const Vector<Float> before = bins;
  for (Whole at = 0; at < all; ++at) {
    const Whole place = at / step % count;
    const Float less = place > 0 ? before[at - step] : before[at];
    const Float more = place + 1 < count ? before[at + step] : before[at];
    bins[at] = (less + before[at] * 2 + more) / 4;
  }
}

void settle(Counts &counts) {
  for (const Whole step : {Whole{1}, BINS, BINS * BINS})
    for (int twice = 0; twice < 2; ++twice)
      ::spread(counts.bins, step, BINS, CLEAR);
  for (int twice = 0; twice < 2; ++twice)
    ::spread(counts.grades, 1, GRADES, GRADES);
  const Float sum = std::max(counts.sum, 1.0f);
  for (Float &one : counts.bins) one = one / sum + ::DUST;
  for (Float &one : counts.grades) one = one / sum + ::RARE;
}

void liken(
  Field &field, const Vector<Whole> &bins, const Vector<Byte> &grades,
  const Counts &in, const Counts &out) {
  std::array<Float, GRADES> odds{};
  for (Whole one = 0; one < GRADES; ++one)
    odds[one] = std::sqrt(in.grades[one] / out.grades[one]);
  const Float often = std::ranges::max(in.bins);
  field.likes.resize(bins.size());
  for (Whole at = 0; at < bins.size(); ++at) {
    const Float own = in.bins[bins[at]], other = out.bins[bins[at]];
    const Float here = own * odds[grades[at]];
    const Float even = std::min(2 * own / (own + other), 1.0f);
    field.likes[at] =
      std::max(here / (here + other), ::OWN * even * own / often);
  }
}

}  // namespace

void PHOTO::TOOLS::QUICK::weigh(Field &field, Flag taken) {
  const Vector<Byte> grades = grained(field);
  Vector<Whole> bins(field.lies.size());
  Counts in, out;
  for (Whole at = 0; at < bins.size(); ++at) {
    bins[at] = hued(field.calm[at]);
    const Byte lie = field.lies[at];
    const Flag tip = (lie & TIP) != 0;
    if (!tip && ((lie & FAR) == 0 || ((lie & HELD) != 0) != taken)) continue;
    const Float weight = (lie & CORE) != 0 ? ::FIRM : 1;
    Counts &counts = tip ? in : out;
    counts.bins[bins[at]] += weight;
    counts.grades[grades[at]] += weight;
    counts.sum += weight;
  }
  ::settle(in);
  ::settle(out);
  ::liken(field, bins, grades, in, out);
  evened(field.likes, 1);
  evened(field.likes, field.wide);
  broaden(field);
}
