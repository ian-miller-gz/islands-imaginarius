// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sheet.pen.hpp"

auto PHOTO::SHEET::stated(const Text &text, const Vector<String> &ids)
  -> String {
  if (!text) return {};
  for (const String &id : ids)
    if (const String found = text(id); found != id && !found.empty())
      return found;
  return {};
}

auto PHOTO::SHEET::name(
  const Sheet &sheet, const Field &field, const Text &text) -> String {
  const String id = field.id, own = String(sheet.name) + "." + id;
  return stated(
    text, {own + ".name", own, "field." + id + ".name", "form." + id});
}

auto PHOTO::SHEET::unit(
  const Sheet &sheet, const Field &field, const Text &text) -> String {
  const String tail = String(field.id) + ".unit";
  const String made =
    stated(text, {String(sheet.name) + "." + tail, "field." + tail});
  const Flag letters = !made.empty() && made.front() >= 'a' && made.front() <= 'z';
  return letters ? " " + made : made;
}

auto PHOTO::SHEET::word(
  const Sheet &sheet, const Field &field, Whole word, const Text &text)
  -> String {
  if (word >= field.words.size()) return {};
  const String id = field.id, one = field.words[word];
  const String own = String(sheet.name) + "." + id + "." + one;
  const String common = "field." + id + "." + one;
  const String found = stated(
    text, {own + ".name", own, common + ".name", common, one + ".name", one});
  return found.empty() ? one : found;
}

auto PHOTO::SHEET::hinted(
  const Pen &pen, const String &field, const String &word) -> String {
  const String tail = field + (word.empty() ? "" : "." + word) + ".hint";
  return stated(
    pen.text, {String(pen.sheet.name) + "." + tail, "field." + tail});
}

auto PHOTO::SHEET::signs(const String &text) -> Whole {
  Whole count = 0;
  for (const Char sign : text) count += (sign & 0xc0) != 0x80;
  return count;
}
