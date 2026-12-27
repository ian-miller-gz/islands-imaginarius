// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.hpp"

namespace PHOTO::VIEWS::LAYERS {

constexpr STRING::Hot OPACITY = "layers.opacity", FILL = "layers.fill";
constexpr STRING::Hot BLEND = "layers.blend";
constexpr STRING::Hot ADD = "layers.add", FIELD = "layers.name";

namespace HOLD {

auto take(Whole document) -> Flag;

void show(const Vector<PICTURE::STACK::Change> &changes);

void land();

auto drop() -> Flag;

void lay();

auto stands() -> Flag;

}  // namespace HOLD

void settle();

auto waits() -> Flag;

void naming();

auto named() -> Whole;

void presses();

auto taken(const Press &press) -> const Taker *;

void clicked(const Press &press);

auto spent() -> Flag;

auto drop() -> Flag;
void opacity();

void fade(Whole document, Whole percent, Flag fill);

void blends();
void menus();
void foot();
void locks();

void clear(Whole document);

void head(GUI::Handle page, Whole document, const PICTURE::Picture &picture);
void rows();

void follow(GUI::Handle page, const PICTURE::Picture &picture);

auto alone(Whole document, const PICTURE::Picture &picture, Whole layer)
  -> Vector<PICTURE::STACK::Change>;

void thumbs();
void thumbed(GFX::Pass &pass);

auto shown() -> const PICTURE::Picture &;

auto aimed(const PICTURE::Picture &picture) -> Whole;

}  // namespace PHOTO::VIEWS::LAYERS
