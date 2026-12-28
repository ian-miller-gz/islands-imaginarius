// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <memory>

#include <island/graphics/sprites/sprites.hpp>
#include <island/graphics/text/text.hpp>

#include "../../text.hpp"
#include "../../work.hpp"
#include "type.fonts.hpp"
#include "type.sampled.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::TYPING;
namespace ATLASES = GFX::SPRITES::ATLASES;

WORK::Desk desk{true};
Map<String, String> bound;

struct Making {
  Vector<FONTS::Face> faces;
  Vector<Vector<Byte>> made;
  PICTURE::Size size;
  double scale = 1;
  String words;
};

auto scaled() -> double {
  return std::max(1.0, double(GFX::TEXT::GET::scale()));
}

auto key(const String &family) -> String {
  return family + "|" + std::to_string(std::llround(::scaled() * 100));
}

void landed(const Making &making) {
  for (Whole one = 0; one < making.made.size(); ++one) {
    const auto &[w, h] = making.size;
    const String name = "fonts.sample." + std::to_string(::bound.size());
    GUI::bind(name.c_str(), ATLASES::create(w, h, {w, h}, making.made[one]));
    ::bound[::key(making.faces[one].family)] = name;
  }
}

const Flag filed =
  VIEWS::offer(Turn{.name = "type.samples", .stage = HEAD, .turn = [] {
                      WORK::turn(::desk);
                    }});

}  // namespace

auto PHOTO::VIEWS::TYPING::LIST::sample(const String &family) -> STRING::Hot {
  const auto at = ::bound.find(::key(family));
  return at == ::bound.end() ? "" : at->second.c_str();
}

void PHOTO::VIEWS::TYPING::LIST::draw(const Vector<String> &families) {
  if (families.empty() || WORK::GET::busy(::desk)) return;
  const auto making = std::make_shared<Making>();
  making->scale = ::scaled();
  making->size = {
    Whole(std::llround(WIDE * making->scale)),
    Whole(std::llround(DEEP * making->scale))};
  making->words = PHOTO::TEXT::get("fonts.sample");
  const auto book = FONTS::book();
  for (const String &one : families)
    if (const FONTS::Face *face = FONTS::face(*book, one, ""))
      making->faces.push_back(*face);
  WORK::ask(
    ::desk, {.turn =
               [making] {
                 const Whole next = making->made.size();
                 if (next < making->faces.size())
                   making->made.push_back(
                     TYPING::sampled(
                       making->faces[next], making->words, making->size,
                       making->scale));
                 return next + 1 >= making->faces.size();
               },
             .land = [making] { ::landed(*making); },
             .drop = [] {}});
}

void PHOTO::VIEWS::TYPING::LIST::close() { WORK::close(::desk); }
