// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "../../text.hpp"
#include "../views.discard.hpp"
#include "layers.tree.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Picture;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot ASKED = "layers.question", MANY = "layers.question.many";
enum Answer { ALL, ALONE };

struct Asked {
  Whole document = 0;
  Vector<Whole> layers;
};
Asked asked;

auto groups(const Picture &picture, const Vector<Whole> &layers) -> Whole {
  return Whole(std::ranges::count_if(layers, [&picture](Whole layer) {
    return PICTURE::TREE::span(picture, layer).count > 1;
  }));
}

auto fixed(const Picture &picture, const Vector<Whole> &layers) -> Flag {
  return std::ranges::any_of(layers, [&picture](Whole layer) {
    return PICTURE::layer(picture, layer).facts.locked;
  });
}

void turned() {
  const Whole answer = QUESTION::taken(::ASKED);
  const auto &[document, layers] = ::asked;
  if (answer > ::ALONE || !DOCUMENTS::GET::stands(document)) return;
  LAYERS::remove(document, layers, answer == ::ALL);
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::ASKED, .stage = TURN, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::LAYERS::discard(Whole document, const RAISED::Control &at) {
  const Picture &picture = DOCUMENTS::GET::picture(document);
  const Vector<Whole> layers = PICTURE::TREE::chosen(picture);
  const Whole groups = ::groups(picture, layers);
  if (groups == 0 || ::fixed(picture, layers)) return remove(document, layers);
  const String id = groups == 1 ? ::ASKED : ::MANY;
  ::asked = {document, layers};
  QUESTION::raise(
    ::ASKED,
    {.text = PHOTO::TEXT::get(id),
     .answers =
       {PHOTO::TEXT::get(id + ".all"), PHOTO::TEXT::get(id + ".group"),
        PHOTO::TEXT::get("layers.question.cancel")}},
    at);
}

void PHOTO::VIEWS::LAYERS::discard(Whole document) {
  discard(document, BAR::at("layer"));
}
