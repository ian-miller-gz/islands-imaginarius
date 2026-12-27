// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "../../dock.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::DOCK {

constexpr STRING::Hot PAGE = "dock";
constexpr STRING::Hot HEADS = "heads";
constexpr Whole TABS = 6;
constexpr Whole ALL = 12;

struct Stand {
  Float share = 0.0f;
  Flag folded = false;
  String front;
};
using Stands = std::array<Stand, GROUPS>;

auto first() -> const Stands &;

auto stands() -> Stands &;

auto panels() -> const Vector<Panel> &;

auto panels(Whole group) -> Vector<Panel>;

auto panel(const String &name) -> const Panel *;

auto front(Whole group) -> const Panel *;

auto wants() -> Vector<PHOTO::DOCK::Want>;

void forget();

void reckon();

auto box(Whole group) -> const ROOM::Box &;

void list(const Panel &panel, Whole place);

void seat();

void press();
void heads(GUI::Handle page);

void pull();
void bars(GUI::Handle page);

void scroll();
void thumbs(GUI::Handle page);

}  // namespace PHOTO::VIEWS::DOCK
