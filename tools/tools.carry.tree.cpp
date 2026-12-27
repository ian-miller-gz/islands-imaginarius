// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.carry.tree.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using TOOLS::CARRY::Landing;
using Lines = Vector<TREE::Line>;

constexpr Float EDGE = 0.25f;

auto entered(const Picture &picture, const Lines &lines, Float y) -> Whole {
  if (y < 0.0f || y >= Float(lines.size())) return NONE;
  const Whole line = Whole(y);
  const Float part = y - Float(line);
  const Flag inside = part >= ::EDGE && part < 1.0f - ::EDGE;
  const Flag group = layer(picture, lines[line].layer).form == GROUP;
  return inside && group ? line : NONE;
}

auto wanted(const Lines &lines, Whole gap, Float x) -> Whole {
  const Whole least = gap < lines.size() ? lines[gap].depth : 0;
  const Whole most = gap == 0 ? least : std::max(lines[gap - 1].depth, least);
  const Float depth = std::max(std::floor(x / TOOLS::CARRY::INDENT), 0.0f);
  return std::clamp(Whole(depth), least, most);
}

auto holder(const Picture &picture, Whole number, Whole times) -> Whole {
  Whole group = layer(picture, number).facts.group;
  for (; times > 0; --times) group = layer(picture, group).facts.group;
  return group;
}

auto staying(const Picture &picture, const Vector<Whole> &roots, Whole gap)
  -> Whole {
  Whole rows = gap;
  const Whole under = picture.layers.size() - gap;
  for (const Whole root : roots) {
    const auto [from, count] = TREE::span(picture, root);
    rows -= from + count - std::clamp(under, from, from + count);
  }
  return rows;
}

auto brought(
  const Picture &picture, const Vector<Whole> &roots, Whole gap, Whole group)
  -> Edit {
  return STACK::carried(picture, roots, ::staying(picture, roots, gap), group);
}

}  // namespace

auto PHOTO::TOOLS::CARRY::landed(
  const Picture &picture, const Lines &lines, Point at) -> Landing {
  if (const Whole line = ::entered(picture, lines, at.y); line != NONE) {
    const auto &[layer, depth, members, folded] = lines[line];
    return {STACK::row(picture, layer) + 1, layer, line, depth + 1};
  }
  const Float near = std::floor(at.y + 0.5f);
  const Whole gap = Whole(std::clamp(near, 0.0f, Float(lines.size())));
  const Whole depth = ::wanted(lines, gap, at.x);
  const Flag last = gap == lines.size();
  const Whole rows =
    last ? picture.layers.size() : STACK::row(picture, lines[gap].layer);
  if (!last && depth == lines[gap].depth)
    return {rows, ::holder(picture, lines[gap].layer, 0), NONE, depth};
  if (gap == 0) return {rows, 0, NONE, 0};
  const auto &above = lines[gap - 1];
  return {
    rows, ::holder(picture, above.layer, above.depth - depth), NONE, depth};
}

auto PHOTO::TOOLS::CARRY::dropped(
  const Picture &picture, const Vector<Whole> &layers, const Landing &landing,
  Flag copy) -> Edit {
  const auto &[gap, group, line, depth] = landing;
  if (!copy)
    return ::brought(picture, TREE::roots(picture, layers), gap, group);
  const Whole below = STACK::layer(picture, gap);
  Edit made = STACK::twins(picture, layers);
  if (none(made)) return made;
  const Picture &after = made.after;
  const Whole rows =
    below == 0 ? after.layers.size() : STACK::row(after, below);
  Edit moved = ::brought(after, TREE::chosen(after), rows, group);
  if (none(moved)) return made;
  return edit(STACKED, picture, std::move(moved.after), made.act);
}
