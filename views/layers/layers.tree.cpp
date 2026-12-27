// SPDX-License-Identifier: AGPL-3.0-or-later
#include "layers.tree.hpp"

#include <algorithm>

#include "../../session.hpp"
#include "layers.copies.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::PICTURE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot LOCKED = "note.locked", LEAST = "note.least";

auto locked(const Picture &picture, const Vector<Whole> &layers, Flag members)
  -> Whole {
  for (const Whole root : TREE::roots(picture, layers)) {
    auto [from, count] = TREE::span(picture, root);
    if (!members) from += count - 1, count = 1;
    for (Whole at = from; at < from + count; ++at)
      if (picture.layers[at].facts.locked) return picture.layers[at].number;
  }
  return 0;
}

}  // namespace

void PHOTO::VIEWS::LAYERS::clip(Whole document, Whole layer) {
  static_cast<void>(edit(document, [layer](const Picture &picture) {
    const Flag on = !PICTURE::layer(picture, layer).facts.clipped;
    return STACK::clipped(picture, layer, on);
  }));
}

void PHOTO::VIEWS::LAYERS::clip(Whole document) {
  static_cast<void>(edit(document, [](const Picture &picture) {
    const Flag on = !PICTURE::layer(picture, picture.aimed).facts.clipped;
    return STACK::clipped(picture, TREE::chosen(picture), on);
  }));
}

void PHOTO::VIEWS::LAYERS::rasterize(Whole document) {
  static_cast<void>(edit(document, [](const Picture &picture) {
    return STACK::rasterized(picture, picture.aimed);
  }));
}

void PHOTO::VIEWS::LAYERS::group(Whole document) {
  if (!DOCUMENTS::GET::picture(document).chosen.empty())
    return gather(document);
  if (!roomy(document)) return;
  static_cast<void>(edit(document, [](const Picture &picture) {
    return STACK::made(picture, PICTURE::GROUP, nullptr);
  }));
}

void PHOTO::VIEWS::LAYERS::gather(Whole document) {
  if (!roomy(document)) return;
  static_cast<void>(edit(document, [](const Picture &picture) {
    return STACK::grouped(picture, TREE::chosen(picture));
  }));
}

void PHOTO::VIEWS::LAYERS::ungroup(Whole document) {
  static_cast<void>(edit(document, [](const Picture &picture) {
    return STACK::ungrouped(picture, picture.aimed);
  }));
}

void PHOTO::VIEWS::LAYERS::remove(
  Whole document, const Vector<Whole> &layers, Flag members) {
  const Picture &picture = DOCUMENTS::GET::picture(document);
  if (const Whole stays = ::locked(picture, layers, members); stays != 0) {
    FOOT::note(FOOT::TOLD, ::LOCKED);
    return light(document, stays, true);
  }
  if (PICTURE::none(STACK::removed(picture, layers, members)))
    return FOOT::note(FOOT::TOLD, ::LEAST);
  const Flag many = layers.size() > 1;
  if (edit(document, [layers, members](const Picture &picture) {
        return STACK::removed(picture, layers, members);
      }))
    FOOT::note(FOOT::TOLD, many ? "note.deleted.many" : "note.deleted");
}
