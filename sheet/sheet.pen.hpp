// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "sheet.page.hpp"

namespace PHOTO::SHEET {

constexpr Float ROW = 28, AIR = 12, GAP = 4, MARK = 28;
constexpr Float BUTTON = 72, APART = 8;
constexpr Float BESIDE = 92;
constexpr Float SIGN = 7;

struct Box {
  Float x = 0, y = 0, w = 0, h = 0;
};

struct Pen {
  const Sheet &sheet;
  const Frame &frame;
  const Text &text;
  Float x = 0, y = 0;
  String made;
  Float beside = BESIDE;
};

auto stated(const Text &text, const Vector<String> &ids) -> String;
auto hinted(const Pen &pen, const String &field, const String &word = "")
  -> String;
auto signs(const String &text) -> Whole;
auto id(const Pen &pen, const Field &field) -> String;
auto shown(const Pen &pen, const Field &field) -> String;
auto cell(const Pen &pen, const Field &field) -> Float;
void spaced(Pen &pen, const Field &field);

auto shares(const Pen &pen, const Field &field, Float room) -> Vector<Float>;

auto closest(const Pen &pen, const Field &field) -> Float;

void node(
  Pen &pen, const String &head, const Box &box, const String &text = "",
  Flag inner = false);
void label(Pen &pen, const String &id, const String &text, const Box &box);
void hint(Pen &pen, const String &id, const String &text);

void slider(Pen &pen, const Field &field, const String &id, const Box &at);
void number(Pen &pen, const Field &field, const Box &at);
void tick(Pen &pen, const String &id, const Box &at);
void listed(Pen &pen, const Field &field, const Box &at);
void words(Pen &pen, const Field &field, const Box &at, Float room);
void framed(Pen &pen, const String &id, const Box &at);

void marks(Pen &pen, const Field &field, const Box &at);
void swatch(Pen &pen, const Field &field, const Box &at);
void ramp(Pen &pen, const Field &field, const Box &at);
auto act(Pen &pen, const Field &field, const Box &at) -> Float;

auto beside(const Pen &pen) -> Float;

auto titled(Pen &pen, const Field &field, const String &name, Flag alone)
  -> Float;
void row(Pen &pen, const Field &field);
void rows(Pen &pen);
void acts(Pen &pen, Float deep);
void line(Pen &pen);
void foot(Pen &pen);

}  // namespace PHOTO::SHEET
