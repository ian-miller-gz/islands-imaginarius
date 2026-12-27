// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "picture.stack.internal.hpp"
#include "picture.tree.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

struct Gap {
  Whole under = 0, group = 0;
};

auto holder(const Picture &left, Whole group) -> Whole {
  const Whole found = place(left, group);
  return found == NONE ? 0 : left.layers[found].facts.group;
}

auto front(const Picture &left, Whole group) -> Gap {
  return {std::min(place(left, group), left.layers.size()), group};
}

auto back(const Picture &left, Whole group) -> Gap {
  return {group == 0 ? 0 : TREE::span(left, group).from, group};
}

auto forward(const Picture &left, Gap gap) -> Gap {
  const Whole top = ::front(left, gap.group).under;
  if (gap.under == top)
    return gap.group == 0 ? gap : Gap{top + 1, ::holder(left, gap.group)};
  while (left.layers[gap.under].facts.group != gap.group) ++gap.under;
  return {gap.under + 1, gap.group};
}

auto backward(const Picture &left, Gap gap) -> Gap {
  if (gap.under == ::back(left, gap.group).under)
    return gap.group == 0 ? gap : Gap{gap.under, ::holder(left, gap.group)};
  const Whole next = left.layers[gap.under - 1].number;
  return {TREE::span(left, next).from, gap.group};
}

}  // namespace

auto PHOTO::PICTURE::STACK::arranged(
  const Picture &picture, const Vector<Whole> &layers, Way way) -> Edit {
  const Vector<Whole> roots = TREE::roots(picture, layers);
  Picture left = picture;
  left.layers = parted(picture, roots).left;
  if (roots.empty() || left.layers.empty())
    return edit(STACKED, picture, picture, ACT::MOVE);
  const Flag up = way == FRONT || way == FORWARD;
  const auto [from, count] =
    TREE::span(picture, up ? roots.back() : roots.front());
  Gap gap{0, picture.layers[from + count - 1].facts.group};
  for (Whole each = 0; each < from; ++each)
    if (place(left, picture.layers[each].number) != NONE) ++gap.under;
  if (way == FRONT) gap = ::front(left, gap.group);
  if (way == FORWARD) gap = ::forward(left, gap);
  if (way == BACKWARD) gap = ::backward(left, gap);
  if (way == BACK) gap = ::back(left, gap.group);
  return carried(picture, layers, left.layers.size() - gap.under, gap.group);
}

auto PHOTO::PICTURE::STACK::into(
  const Picture &picture, const Vector<Whole> &layers, Whole group) -> Edit {
  const Vector<Layer> left = parted(picture, TREE::roots(picture, layers)).left;
  const auto found = std::ranges::find(left, group, &Layer::number);
  if (found == left.end() || found->form != GROUP)
    return edit(STACKED, picture, picture, ACT::MOVE);
  return carried(picture, layers, Whole(left.end() - found), group);
}
