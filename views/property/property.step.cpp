// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "property.pull.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Edit;
using PICTURE::Picture;
using PROPERTY::hand;
using PROPERTY::Pull;

auto wanted(const Picture &picture) -> BAKE::Want {
  const PROPERTY::Case &held = *hand().held;
  if (held.want == nullptr) return {};
  return held.want(picture, PROPERTY::standing().values);
}

auto made(const Picture &picture) -> Edit {
  const PROPERTY::Case &held = *hand().held;
  if (held.made == nullptr)
    return PICTURE::edit(PICTURE::STACKED, picture, picture);
  return held.made(picture, PROPERTY::standing().values);
}

auto opened(Flag drawn) -> Flag {
  Pull &pull = hand();
  if (PROPERTY::ours()) return true;
  const TRIAL::Answer answer =
    TRIAL::open(pull.document, PROPERTY::NAME, drawn);
  if (answer == TRIAL::REFUSED) pull = {.deaf = !pull.landing};
  if (answer == TRIAL::OPEN) pull.trying = true;
  return answer == TRIAL::OPEN;
}

void baked(const BAKE::Want &want) {
  if (hand().fresh) TRIAL::show(want);
  const PICTURE::Kind kind = want.kept ? PICTURE::STACKED : PICTURE::LAID;
  if (hand().landing) TRIAL::land(kind, hand().held->worked);
}

void stacked(const Edit &edit) {
  if (hand().fresh) TRIAL::show(edit.after);
  if (hand().landing) TRIAL::land(edit.kind, edit.act);
}

}  // namespace

auto PHOTO::VIEWS::PROPERTY::hand() -> Pull & {
  static Pull one;
  return one;
}

auto PHOTO::VIEWS::PROPERTY::standing() -> VALUES::Standing & {
  static VALUES::Standing one;
  return one;
}

auto PHOTO::VIEWS::PROPERTY::ours() -> Flag {
  return std::string_view(TRIAL::GET::whose()) == NAME &&
         !TRIAL::GET::landing();
}

void PHOTO::VIEWS::PROPERTY::step() {
  Pull &pull = hand();
  if (!pull.stands || (!pull.fresh && !pull.landing)) return;
  const Picture &picture = SESSION::DOCUMENTS::GET::picture(pull.document);
  const BAKE::Want want = ::wanted(picture);
  if (!::opened(want.rule != nullptr && !want.kept)) return;
  if (want.rule != nullptr)
    ::baked(want);
  else
    ::stacked(::made(picture));
  pull.fresh = false;
  if (pull.landing) pull = {};
}
