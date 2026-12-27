// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.lines.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Float DOWN = 10.0f;

void typed(GUI::Handle page, const PICTURE::Picture &picture) {
  const Whole line = LAYERS::line(LAYERS::named());
  if (line == NONE) return;
  const PICTURE::TREE::Line &row = LAYERS::lines()[line];
  const Float step =
    GUI::GET::pitch(page, LAYERS::LIST) + GUI::GET::pad(page, LAYERS::LIST);
  const Whole first = GUI::GET::first(page, LAYERS::LIST);
  const PICTURE::Layer &layer = PICTURE::layer(picture, row.layer);
  GUI::set(
    page, LAYERS::FIELD,
    GUI::Position{
      LAYERS::seats(layer, row.depth).name,
      (Float(line) - Float(first)) * step + ::DOWN});
}

}  // namespace

void PHOTO::VIEWS::LAYERS::rows() {
  const GUI::Handle page = GET::page();
  const PICTURE::Picture &picture = shown();
  const Vector<PICTURE::TREE::Line> &lines = LAYERS::lines();
  head(page, SESSION::DOCUMENTS::GET::front(), picture);
  GUI::set(page, LIST, GUI::Rows{lines.size()});
  if (!lines.empty()) follow(page, picture);
  const Whole first = GUI::GET::first(page, LIST);
  const Whole window = GUI::GET::window(page, LIST);
  for (Whole place = 0; place < window && first + place < lines.size(); ++place)
    dress(page, place, picture, lines[first + place]);
  ::typed(page, picture);
}
