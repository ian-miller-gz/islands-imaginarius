// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "raised.hpp"
#include "raised.menu.beside.hpp"

namespace PHOTO::VIEWS::MENU {

struct Row {
  STRING::Hot menu = "";
  STRING::Hot id = "";
  Whole rank = 0;
  void (*act)() = nullptr;
  auto (*able)() -> Flag = nullptr;
  auto (*ticked)() -> Flag = nullptr;
  STRING::Hot key = "";
  STRING::Hot leads = "";
};

struct Item {
  String text;
  String key = {};
  Flag able = true, ticked = false;
  Flag begins = false;
};

struct Run {
  STRING::Hot menu = "";
  Whole rank = 0;
  auto (*items)() -> Vector<Item> = nullptr;
  void (*take)(Whole item) = nullptr;
};

auto offer(const Row &row) -> Flag;

auto offer(const Run &run) -> Flag;

void raise(STRING::Hot menu, const RAISED::Control &at);

void raise(
  STRING::Hot whose, const Vector<Item> &items, const RAISED::Control &at,
  RAISED::Seat seat = RAISED::BESIDE);

void beside(STRING::Hot menu);

void light();

void point(Whole row);

auto taken(STRING::Hot whose) -> Whole;

void lower();

namespace GET {

auto standing() -> STRING::Hot;

auto second() -> STRING::Hot;

auto raiser() -> const RAISED::Control &;

auto filed() -> const Vector<Row> &;

auto runs() -> const Vector<Run> &;

auto stocked(std::string_view menu) -> Flag;

auto under() -> Whole;

auto said() -> String;

}  // namespace GET

}  // namespace PHOTO::VIEWS::MENU
