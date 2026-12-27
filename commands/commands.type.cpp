// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../recipe.hpp"
#include "../session.hpp"
#include "../tools.hpp"
#include "../views.hpp"
#include "commands.hpp"
#include "commands.type.hpp"

namespace {
using namespace PHOTO;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace LETTERS = RECIPE::LETTERS;

constexpr STRING::Hot NAME = "write";
constexpr STRING::Hot TOLD = "write <x> <y> <words, \\n for a new line>";
constexpr STRING::Hot AGAIN = "write again [<words>]";
constexpr Whole WORDS = 3;

auto lined(String text) -> String {
  for (Whole at = 0; (at = text.find("\\n", at)) != String::npos; ++at)
    text.replace(at, 2, "\n");
  return text;
}

auto rule(const Vector<String> &said) -> PICTURE::Rule {
  const PALETTE::Colour ink = SESSION::COLOURS::GET::first();
  const PICTURE::Rule rule = RECIPE::VECTOR::moved(
    COMMANDS::chosen(), STRING::number<Float>(said[1]),
    STRING::number<Float>(said[2]));
  return RECIPE::VECTOR::with(
    rule, "fill",
    {Float(ink.red), Float(ink.green), Float(ink.blue), Float(ink.alpha)});
}

auto ready(SHELL::Session &session, Whole front) -> Flag {
  if (front == 0) COMMANDS::refused(session, "no picture");
  if (front == 0) return false;
  const Flag idle = VIEWS::PIECE::GET::idle(front) && DOCUMENTS::ready(front);
  if (!idle) COMMANDS::refused(session, "the picture is not free");
  return idle;
}

void land(Whole front, PICTURE::Picture after, STRING::Hot act) {
  static_cast<void>(DOCUMENTS::apply(
    front, PICTURE::edit(
             PICTURE::STACKED, DOCUMENTS::GET::picture(front), std::move(after),
             act)));
}

void written(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::WORDS) return COMMANDS::refused(session, ::TOLD);
  const Whole front = DOCUMENTS::GET::front();
  if (!::ready(session, front)) return;
  const String words = ::lined(COMMANDS::joined(said, ::WORDS));
  const PICTURE::Rule made = LETTERS::said(::rule(said), LETTERS::TEXT, words);
  ::land(
    front,
    TOOLS::VECTOR::added(
      DOCUMENTS::GET::picture(front), PICTURE::TYPE,
      words.substr(0, words.find('\n')), made, WORK::alone()),
    "act.type");
}

void again(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (!::ready(session, front)) return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  const PICTURE::Layer &layer = PICTURE::layer(picture, picture.aimed);
  if (layer.form != PICTURE::TYPE || layer.rule == nullptr)
    return COMMANDS::refused(session, "the layer is no text");
  const String words = ::lined(COMMANDS::joined(session.arguments, 2));
  const PICTURE::Rule rule =
    words.empty() ? COMMANDS::dressed(layer.rule)
                  : LETTERS::said(layer.rule, LETTERS::TEXT, words);
  ::land(
    front, TOOLS::VECTOR::remade(picture, rule, WORK::alone()),
    "act.type.changed");
}

const Flag filed = COMMANDS::offer({::NAME, "", ::TOLD, ::written}) &&
                   COMMANDS::offer({::NAME, "again", ::AGAIN, ::again});

}  // namespace
