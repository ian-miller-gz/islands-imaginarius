// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include "../session.hpp"
#include "views.surface.internal.hpp"
#include "views.surface.sight.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "surface";

struct Trial {
  String whose;
  PICTURE::Picture picture;
  Flag whole = false;
  Map<Whole, PICTURE::Picture> apart;
};

Map<Whole, Trial> trials;

void closed(Whole document) {
  ::trials.erase(document);
  SURFACE::drop(document);
}

auto taken(Whole document, STRING::Hot whose) -> Trial * {
  if (!DOCUMENTS::GET::stands(document)) return nullptr;
  const auto [held, fresh] = ::trials.try_emplace(document, Trial{whose, {}});
  return held->second.whose == whose ? &held->second : nullptr;
}

const Flag filed = DOCUMENTS::offer({.name = ::NAME, .closed = ::closed});

}  // namespace

auto PHOTO::VIEWS::SURFACE::show(
  Whole document, STRING::Hot whose, const PICTURE::Picture &picture, Whole)
  -> Flag {
  Trial *trial = ::taken(document, whose);
  if (trial == nullptr) return false;
  trial->picture = picture;
  trial->whole = true;
  trial->apart.clear();
  return true;
}

auto PHOTO::VIEWS::SURFACE::show(
  Whole document, STRING::Hot whose, Whole region,
  const PICTURE::Picture &picture) -> Flag {
  Trial *trial = ::taken(document, whose);
  if (trial != nullptr) trial->apart.insert_or_assign(region, picture);
  return trial != nullptr;
}

void PHOTO::VIEWS::SURFACE::back(Whole document, STRING::Hot whose) {
  if (std::string_view(GET::trial(document)) == whose) ::trials.erase(document);
}

void PHOTO::VIEWS::SURFACE::close() {
  screens().clear();
  ::trials.clear();
}

auto PHOTO::VIEWS::SURFACE::apart(Whole document, Whole region)
  -> const PICTURE::Picture * {
  const auto held = ::trials.find(document);
  if (held == ::trials.end()) return nullptr;
  const auto found = held->second.apart.find(region);
  return found == held->second.apart.end() ? nullptr : &found->second;
}

auto PHOTO::VIEWS::SURFACE::GET::shown(Whole document)
  -> const PICTURE::Picture & {
  const auto held = ::trials.find(document);
  return held == ::trials.end() || !held->second.whole
           ? DOCUMENTS::GET::picture(document)
           : held->second.picture;
}

auto PHOTO::VIEWS::SURFACE::GET::trial(Whole document) -> STRING::Hot {
  const auto held = ::trials.find(document);
  return held == ::trials.end() ? "" : held->second.whose.c_str();
}
