// SPDX-License-Identifier: AGPL-3.0-or-later
#include "layers.lines.hpp"

#include <algorithm>

#include "../../session.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::TREE::Line;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Float FOLD = 24.0f, THUMB = 26.0f, FORK = 12.0f;
constexpr Float DEEPEST = 48.0f, SLOT = 45.0f, AIR = 2.0f;

Map<Whole, std::set<Whole>> folds;
Vector<Line> standing;
Flag forks = false;

const Flag filed =
  DOCUMENTS::offer({.name = "layers.lines", .closed = [](Whole document) {
                      ::folds.erase(document);
                    }});

auto groups(const PICTURE::Picture &picture, Whole group, Flag deep)
  -> Vector<Whole> {
  Vector<Whole> found = {group};
  const auto [from, count] = PICTURE::TREE::span(picture, group);
  for (Whole at = from; deep && at < from + count; ++at)
    if (picture.layers[at].form == PICTURE::GROUP)
      found.push_back(picture.layers[at].number);
  return found;
}

}  // namespace

auto PHOTO::VIEWS::LAYERS::lines() -> const Vector<Line> & {
  return ::standing;
}

void PHOTO::VIEWS::LAYERS::lined() {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return ::standing.clear();
  const PICTURE::Picture &picture = shown();
  ::standing = PICTURE::TREE::lines(picture, ::folds[front]);
  ::forks = std::ranges::any_of(::standing, [&picture](const Line &line) {
    const PICTURE::Layer &layer = PICTURE::layer(picture, line.layer);
    return layer.form == PICTURE::GROUP || layer.facts.clipped;
  });
}

auto PHOTO::VIEWS::LAYERS::line(Whole layer) -> Whole {
  const auto found = std::ranges::find(::standing, layer, &Line::layer);
  return found == ::standing.end() ? NONE : Whole(found - ::standing.begin());
}

auto PHOTO::VIEWS::LAYERS::layer(Whole line) -> Whole {
  return line < ::standing.size() ? ::standing[line].layer : 0;
}

void PHOTO::VIEWS::LAYERS::fold(Whole document, Whole group, Flag deep) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  std::set<Whole> &folded = ::folds[document];
  const Flag folds = !folded.contains(group);
  for (const Whole one : ::groups(picture, group, deep))
    folds ? void(folded.insert(one)) : void(folded.erase(one));
  const auto [from, count] = PICTURE::TREE::span(picture, group);
  const Whole aimed = PICTURE::place(picture, picture.aimed);
  if (folds && aimed >= from && aimed + 1 < from + count)
    choose(document, group, {}, PICTURE::BODY);
  lined();
}

void PHOTO::VIEWS::LAYERS::unfold(Whole document, Whole layer) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  Whole group = PICTURE::layer(picture, layer).facts.group;
  Flag any = false;
  for (; group != 0; group = PICTURE::layer(picture, group).facts.group)
    any = ::folds[document].erase(group) > 0 || any;
  if (any) lined();
}

auto PHOTO::VIEWS::LAYERS::seats(const PICTURE::Layer &layer, Whole depth)
  -> Seats {
  const Float in = std::min(Float(depth) * TOOLS::CARRY::INDENT, ::DEEPEST);
  const Float thumb = ::THUMB + in + (::forks ? ::FORK : 0.0f);
  const Float mask = thumb + ::SLOT;
  return {
    ::FOLD + in, thumb, mask,
    layer.mask ? mask + ::SLOT + ::AIR : mask + ::AIR};
}
