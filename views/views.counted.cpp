// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.counted.hpp"

#include <algorithm>

#include "../session.hpp"
#include "views.counted.internal.hpp"
#include "views.face.hpp"
#include "views.form.hpp"
#include "views.frame.hpp"
#include "views.surface.hpp"
#include "views.texture.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using COUNTED::Asked;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "counted";
constexpr Whole MOST = 6;

Vector<Asked> held;

void changed(Whole document) {
  for (Asked &one : ::held)
    if (one.question.document == document) one.stale = true;
}

void closed(Whole document) {
  std::erase_if(::held, [document](const Asked &one) {
    return one.question.document == document;
  });
}

const Flag filed =
  DOCUMENTS::offer(
    {.name = ::NAME,
     .told = [](const DOCUMENTS::Told &told) { ::changed(told.document); },
     .aimed = ::changed,
     .closed = ::closed}) &&
  VIEWS::offer(Turn{.name = ::NAME, .stage = HEAD, .turn = COUNTED::work});

auto begun(const COUNTED::Question &question) -> Asked & {
  if (::held.size() >= ::MOST)
    ::held.erase(std::ranges::min_element(::held, {}, &Asked::seen));
  return ::held.emplace_back(Asked{.question = question});
}

auto moved(const Asked &one) -> Flag {
  const Flag tries = *SURFACE::GET::trial(one.question.document) != '\0';
  return (tries || one.tried) && one.lays != SURFACE::GET::lays();
}

}  // namespace

auto PHOTO::VIEWS::COUNTED::asked() -> Vector<Asked> & { return ::held; }

auto PHOTO::VIEWS::COUNTED::found(const Question &question) -> Asked * {
  const auto at = std::ranges::find(::held, question, &Asked::question);
  return at == ::held.end() ? nullptr : &*at;
}

auto PHOTO::VIEWS::COUNTED::count(Whole document, Source source, Whole layer)
  -> Answer {
  if (!DOCUMENTS::GET::stands(document)) return {};
  const Question question{document, source, layer};
  Asked *one = found(question);
  if (one == nullptr) one = &::begun(question);
  one->seen = TEXTURE::GET::frame();
  if (source == SHOWN && ::moved(*one)) one->stale = true;
  Answer answer = one->answer;
  answer.exact = answer.exact && !one->stale;
  return answer;
}

auto PHOTO::VIEWS::COUNTED::input(GUI::Handle page) -> Answer {
  const Whole front = DOCUMENTS::GET::front();
  if (page == FACE::GET::page(FORM::NAME)) return count(front, TARGET);
  return count(front, BENEATH, DOCUMENTS::GET::picture(front).aimed);
}
