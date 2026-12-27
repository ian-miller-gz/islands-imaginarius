// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../composite.hpp"
#include "../session.hpp"
#include "split/split.hpp"
#include "views.counted.internal.hpp"
#include "views.surface.hpp"
#include "views.trial.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr double PAUSE = 0.1;
constexpr double SPEED = 6e7;

auto seen(Whole document) -> PICTURE::Picture {
  return TRIAL::GET::document() == document
           ? TRIAL::GET::shown(SPLIT::GET::focus())
           : SURFACE::GET::shown(document);
}

}  // namespace

auto PHOTO::VIEWS::COUNTED::subject(const Question &question)
  -> PICTURE::Picture {
  const auto &[document, source, layer] = question;
  if (source == SHOWN) return ::seen(document);
  const PICTURE::Picture &own = DOCUMENTS::GET::picture(document);
  return source == TARGET ? own : COMPOSITE::beneath(own, layer);
}

void PHOTO::VIEWS::COUNTED::scaled(RECIPE::Count &count, Whole level) {
  for (auto &channel : count.channels)
    for (Whole &one : channel) one <<= 2 * level;
}

auto PHOTO::VIEWS::COUNTED::pause(const Question &question) -> double {
  if (question.source != SHOWN) return ::PAUSE;
  const auto &[w, h] = DOCUMENTS::GET::picture(question.document).size;
  return ::PAUSE + double(w * h) / ::SPEED;
}
