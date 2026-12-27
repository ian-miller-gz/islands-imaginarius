// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <utility>

#include "pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr std::array<std::string_view, 3> PAINTERS = {
  "brush", "pencil", "eraser"};
constexpr double STEP = 1;

String painter = "brush";

void remembered(STRING::Hot from, STRING::Hot) {
  if (std::ranges::contains(::PAINTERS, std::string_view(from)))
    ::painter = from;
}

const Flag filed =
  ROSTER::offer(ROSTER::Hearer{"points.painter", ::remembered});

}  // namespace

void PHOTO::VIEWS::PEN::stroke(Whole document, const PICTURE::Rule &rule) {
  const PICTURE::Picture &before =
    SESSION::DOCUMENTS::GET::picture(document);
  STROKE::Along wanted{
    .from = grounded(before), .back = before.aimed, .act = "act.path.stroke"};
  for (const PATH::Loop &loop : PATH::flat(RECIPE::VECTOR::path(*rule))) {
    Vector<TOOLS::STROKE::Place> line;
    for (const PATH::Point &at : TOOLS::ALONG::places(loop, ::STEP))
      line.push_back({Float(at.x), Float(at.y)});
    wanted.lines.push_back(std::move(line));
  }
  static_cast<void>(
    STROKE::along(document, ::painter.c_str(), std::move(wanted)));
}
