// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include <island/input.hpp>

#include "../../type.hpp"

namespace PHOTO::VIEWS::TYPING {

struct Line {
  String words;
  Whole at = 0, mark = 0;
  auto operator==(const Line &) const -> Flag = default;
};

enum Run { APART, LETTERS, ERASED };

struct Edit {
  Line now;
  Vector<Line> past, next;
  Run run = APART;
  std::optional<double> across;
};

auto chosen(const Line &line) -> std::pair<Whole, Whole>;

void put(Edit &edit, const String &words, Run run = APART);

void seat(Edit &edit, Whole at, Whole mark);

void word(Edit &edit, Whole at);

void walk(Edit &edit, const INPUT::KEYS::Event &event, const FONTS::Laid &laid);

auto typed(Edit &edit, const INPUT::KEYS::Event &event, const FONTS::Laid &laid)
  -> Flag;

auto undo(Edit &edit) -> Flag;
auto redo(Edit &edit) -> Flag;

auto blank(const String &words) -> Flag;

auto headed(const String &words) -> String;

}  // namespace PHOTO::VIEWS::TYPING
