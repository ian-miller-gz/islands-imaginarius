// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../text.hpp"
#include "layers.mask.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot ASKED = "layers.mask.ask";
enum Answer { APPLY, DELETE };

struct Asked {
  Whole document = 0, layer = 0;
};
Asked asked;

void turned() {
  const Whole answer = QUESTION::taken(::ASKED);
  if (answer == NONE || !DOCUMENTS::GET::stands(::asked.document)) return;
  if (answer == ::APPLY) LAYERS::MASK::apply(::asked.document, ::asked.layer);
  if (answer == ::DELETE) LAYERS::MASK::remove(::asked.document, ::asked.layer);
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::ASKED, .stage = TURN, .turn = ::turned});

}  // namespace

auto PHOTO::VIEWS::LAYERS::MASK::ask(Whole document) -> Flag {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (picture.face != PICTURE::MASK || !picture.chosen.empty()) return false;
  if (!PICTURE::STACK::applies(picture, picture.aimed)) return false;
  ::asked = {document, picture.aimed};
  QUESTION::raise(
    ::ASKED,
    {.text = PHOTO::TEXT::get("mask.question"),
     .answers =
       {PHOTO::TEXT::get("mask.question.apply"),
        PHOTO::TEXT::get("mask.question.delete"),
        PHOTO::TEXT::get("mask.question.cancel")}},
    {PAGE, DELETES});
  return true;
}
