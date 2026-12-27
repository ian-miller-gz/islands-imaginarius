// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/tip.hpp>

#include "../../history.hpp"
#include "../../text.hpp"
#include "history.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
using PHOTO::HISTORY::History;
using PHOTO::HISTORY::Step;

constexpr STRING::Hot EARLIER = "history.earlier", UNNAMED = "picture.untitled";
constexpr STRING::Hot INK = "ink", UNDONE = "history.undone";
constexpr Float SIZE = 14.0f, EDGES = 24.0f;

struct Seen {
  GUI::Handle page = GUI::NONE;
  Whole document = 0, count = 0, window = 0, first = 0;
};
Seen seen;

auto opened(const DOCUMENTS::Document &document) -> String {
  if (document.history.base > 0) return PHOTO::TEXT::get(::EARLIER);
  const String &name = document.origin.name;
  return name.empty() ? PHOTO::TEXT::get(::UNNAMED) : name;
}

auto called(const DOCUMENTS::Document &document, Whole place, const Step &step)
  -> String {
  if (place == 0) return ::opened(document);
  if (PHOTO::TEXT::stated(step.act)) return PHOTO::TEXT::get(step.act);
  return PHOTO::TEXT::get(PHOTO::HISTORY::named(step.kind));
}

void written(
  GUI::Handle page, Whole row, const String &name, const Step &step) {
  const String id = String(PAST::LIST) + "." + std::to_string(row);
  const String label = id + ".name";
  const Float wide = DOCK::GET::room(PAST::NAME).w - ::EDGES;
  const String shown = ROOM::cut(name, ::SIZE, wide);
  GUI::set(page, label.c_str(), GUI::Style{step.stands ? ::INK : ::UNDONE});
  GUI::set(page, label.c_str(), GUI::Text{shown});
  GUI::TIP::note(page, id.c_str(), shown == name ? "" : name);
}

void followed(GUI::Handle page, Whole document, const History &history) {
  const Whole window = GUI::GET::window(page, PAST::LIST);
  const Flag marked = GUI::GET::cursor(page, PAST::LIST) == history.done;
  const Flag other = ::seen.page != page || ::seen.document != document ||
                     ::seen.count != history.count || ::seen.window != window;
  Whole first = marked ? GUI::GET::first(page, PAST::LIST) : ::seen.first;
  if (other) {
    const Whole least =
      history.done + 1 > window ? history.done + 1 - window : 0;
    first = std::clamp(first, least, std::max(least, history.done));
  }
  if (!marked) GUI::set(page, PAST::LIST, GUI::Cursor{history.done});
  if (other || !marked) GUI::set(page, PAST::LIST, GUI::Scroll{first});
  ::seen = {
    page, document, history.count, window, GUI::GET::first(page, PAST::LIST)};
}

}  // namespace

void PHOTO::VIEWS::PAST::rows(GUI::Handle page, Whole document) {
  const DOCUMENTS::Document &front = DOCUMENTS::GET::document(document);
  const Whole count = document == 0 ? 0 : PHOTO::HISTORY::steps(front.history);
  GUI::set(page, LIST, GUI::Rows{count});
  if (count == 0) return;
  ::followed(page, document, front.history);
  const Whole first = GUI::GET::first(page, LIST);
  const Whole window = GUI::GET::window(page, LIST);
  for (Whole row = 0; row < window && first + row < count; ++row) {
    const Step step = PHOTO::HISTORY::step(front.history, first + row);
    ::written(page, row, ::called(front, first + row, step), step);
  }
}
