// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "brush";
constexpr STRING::Hot TOLD = "brush [<tool> <size> [<hardness>]]";
constexpr Whole TOOL = 1, SIZE = 2, HARD = 3;

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const TOOLS::STROKE::Tip tip = STROKE::GET::tip();
  const auto &[laid, frames, owed, most, sum] = STROKE::GET::told();
  const DOCUMENTS::Document &document = DOCUMENTS::GET::document(front);
  session.print(
    std::format(
      "brush {} size {} hardness {} laid {} frames {} owed {} edits {} digest "
      "{:08x} mean {:.2f} ms most {:.2f} ms",
      ROSTER::GET::hand().name, tip.size, tip.hardness, laid, frames, owed,
      document.history.count, PICTURE::digest(document.picture),
      sum / Float(std::max(frames, Whole{1})), most));
}

void chosen(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() == 1) return ::told(session);
  if (said.size() <= ::SIZE || said.size() > ::HARD + 1)
    return COMMANDS::refused(session, ::TOLD);
  ROSTER::take(said[::TOOL].c_str());
  const STRING::Hot hand = ROSTER::GET::hand().name;
  if (said[::TOOL] != hand || STROKE::GET::tip().size == 0)
    return COMMANDS::refused(session, ::TOLD);
  OWN::set(hand, "size", STRING::number<Float>(said[::SIZE]));
  if (said.size() > ::HARD)
    OWN::set(hand, "hardness", STRING::number<Float>(said[::HARD]));
}

void outlined(SHELL::Session &session) {
  constexpr STRING::Hot REGIONS[] = {"upper", "lower"};
  Flag any = false;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    const auto ring = OUTLINE::TIP::GET::drawn(region);
    if (!ring) continue;
    any = true;
    session.print(
      std::format(
        "outline {} at {:.1f},{:.1f} radius {:.1f} round {:.2f} angle {:g} "
        "square {:d} film {:d}",
        REGIONS[region], ring->at.x, ring->at.y, ring->radius, ring->roundness,
        ring->angle, ring->square, ring->film));
  }
  if (!any) session.print("outline none");
}

const Flag filed =
  COMMANDS::offer({::NAME, "", ::TOLD, ::chosen}) &&
  COMMANDS::offer(
    {::NAME, "outline", "Prints the outline under the pointer", ::outlined});

}  // namespace
