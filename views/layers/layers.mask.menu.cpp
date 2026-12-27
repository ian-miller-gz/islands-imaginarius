// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "layers.mask.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LAYERS::MASK::MENU;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace MASK = LAYERS::MASK;
namespace STACK = PICTURE::STACK;

auto front() -> Whole { return DOCUMENTS::GET::front(); }

auto picture() -> const PICTURE::Picture & {
  return DOCUMENTS::GET::picture(::front());
}

auto aimed() -> const PICTURE::Layer & {
  return PICTURE::layer(::picture(), ::picture().aimed);
}

auto idle() -> Flag { return ::front() != 0 && PIECE::GET::idle(::front()); }

template <void (*ACT)(Whole, Whole)>
void acted() {
  if (::front() != 0) ACT(::front(), ::picture().aimed);
}

template <STACK::Veil VEIL>
void added() {
  if (::front() != 0) MASK::add(::front(), ::picture().aimed, VEIL);
}

template <STACK::Veil VEIL>
auto adds() -> Flag {
  return ::idle() && STACK::veils(::picture(), ::picture().aimed, VEIL);
}

template <LENS::Kind KIND>
void looked() {
  if (::front() != 0) MASK::look(::front(), KIND);
}

template <LENS::Kind KIND>
auto looks() -> Flag {
  return LENS::GET::sight(::front()).kind == KIND;
}

void loaded(Whole document, Whole layer) {
  MASK::load(document, layer, PICTURE::MASK, TOOLS::SELECT::NEW);
}

auto masked() -> Flag { return ::idle() && ::aimed().mask; }
auto counts() -> Flag { return ::masked() && ::aimed().facts.masked; }
auto linked() -> Flag { return ::masked() && ::aimed().facts.linked; }
auto goes() -> Flag { return ::masked() && !::aimed().facts.locked; }
auto applies() -> Flag {
  return ::idle() && STACK::applies(::picture(), ::picture().aimed);
}

const MENU::Row ROWS[] = {
  {MENU, "mask.reveal", 10, ::added<STACK::REVEAL>, ::adds<STACK::REVEAL>},
  {MENU, "mask.hide", 20, ::added<STACK::HIDE>, ::adds<STACK::HIDE>},
  {MENU, "mask.chosen", 30, ::added<STACK::CHOSEN>, ::adds<STACK::CHOSEN>},
  {MENU, "mask.rest", 40, ::added<STACK::REST>, ::adds<STACK::REST>},
  {MENU, "mask.enable", 110, ::acted<MASK::turn>, ::masked, ::counts},
  {MENU, "mask.link", 120, ::acted<MASK::link>, ::masked, ::linked},
  {MENU, "mask.grey", 210, ::looked<LENS::GREY>, ::masked, ::looks<LENS::GREY>},
  {MENU, "mask.film", 220, ::looked<LENS::FILM>, ::masked, ::looks<LENS::FILM>,
   MASK::FILM},
  {MENU, "mask.apply", 310, ::acted<MASK::apply>, ::applies},
  {MENU, "mask.delete", 320, ::acted<MASK::remove>, ::goes},
  {MENU, "mask.load", 410, ::acted<::loaded>, ::masked}};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const VIEWS::MENU::Row &row) { return VIEWS::MENU::offer(row); });

}  // namespace
