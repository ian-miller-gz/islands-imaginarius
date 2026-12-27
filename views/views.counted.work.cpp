// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../composite.hpp"
#include "../disk.hpp"
#include "../session.hpp"
#include "../work.hpp"
#include "views.counted.internal.hpp"
#include "views.surface.hpp"
#include "views.texture.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::COUNTED;

constexpr Whole LATELY = 3;

auto desk() -> WORK::Desk & {
  static WORK::Desk one{true};
  return one;
}

struct Made {
  Question question;
  PICTURE::Picture picture;
  RECIPE::Count count;
};

void landed(const Made &made) {
  static Whole turns = 0;
  Asked *one = found(made.question);
  if (one == nullptr) return;
  one->answer = {
    std::make_shared<const RECIPE::Count>(made.count), made.picture.level == 0,
    ++turns};
}

void begin(Asked &one) {
  one.stale = false;
  one.answer.exact = false;
  one.since = DISK::GET::clock();
  one.lays = SURFACE::GET::lays();
  one.tried = *SURFACE::GET::trial(one.question.document) != '\0';
  const auto made =
    std::make_shared<Made>(Made{one.question, subject(one.question), {}});
  WORK::ask(
    ::desk(),
    {.turn =
       [made] {
         const WORK::Share share = [](Whole parts, const WORK::Part &part) {
           return WORK::share(::desk(), parts, part);
         };
         return COMPOSITE::counted(
           made->picture, made->question.source != TARGET, share, made->count);
       },
     .land =
       [made] {
         scaled(made->count, made->picture.level);
         ::landed(*made);
       },
     .drop = [] {}});
}

auto due(const Asked &one) -> Flag {
  return one.stale && one.seen + ::LATELY >= TEXTURE::GET::frame() &&
         DISK::GET::clock() - one.since >= pause(one.question);
}

}  // namespace

void PHOTO::VIEWS::COUNTED::work() {
  WORK::turn(::desk());
  if (WORK::GET::busy(::desk())) return;
  const auto next = std::ranges::find_if(asked(), ::due);
  if (next != asked().end()) ::begin(*next);
}

void PHOTO::VIEWS::COUNTED::close() {
  WORK::close(::desk());
  asked().clear();
}
