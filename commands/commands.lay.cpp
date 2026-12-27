// SPDX-License-Identifier: AGPL-3.0-or-later
#include <optional>
#include <utility>

#include "../session.hpp"
#include "commands.hpp"
#include "commands.ink.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot TOLD = "lay <x> <y> <width> <height> <#rrggbbaa>";
constexpr Whole COUNT = 6, X = 1, Y = 2, WIDE = 3, HIGH = 4, INK = 5;

auto boxed(const Picture &picture, Cell from, Size size) -> Mask {
  Mask box{picture.size, {}};
  Vector<Whole> touched;
  put(box, rectangle(from, size, window(picture.size)), {0, 0}, touched);
  return box;
}

auto laid(const Picture &picture, const Mask &box, Colour colour) -> Edit {
  const Tile full = colour.alpha == PALETTE::WHOLE ? tile(colour) : nullptr;
  Vector<Patch> patches;
  for (const auto &[tile, held] : box.tiles) {
    const Tile made = full && held == PICTURE::FULL
                        ? full
                        : lay(target(picture, tile), held, colour, false);
    patches.push_back({tile, mixed(picture, tile, made, whole())});
  }
  return edit(LAID, picture, put(picture, patches));
}

void lay(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const auto ink = said.size() == ::COUNT ? COMMANDS::inked(said[::INK])
                                          : std::optional<Colour>{};
  if (!ink) return COMMANDS::refused(session, ::TOLD);
  const Whole front = DOCUMENTS::GET::front();
  if (const String why = COMMANDS::refusal(front); !why.empty())
    return COMMANDS::refused(session, why);
  const Picture &picture = DOCUMENTS::GET::picture(front);
  const Mask box = ::boxed(
    picture,
    {STRING::number<Integer>(said[::X]), STRING::number<Integer>(said[::Y])},
    {STRING::number<Whole>(said[::WIDE]), STRING::number<Whole>(said[::HIGH])});
  static_cast<void>(DOCUMENTS::apply(front, ::laid(picture, box, *ink)));
}

const Flag offered =
  COMMANDS::offer({"lay", "", "Lays a box of a colour", ::lay});

}  // namespace
