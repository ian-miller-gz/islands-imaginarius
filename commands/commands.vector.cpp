// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"
#include "commands.vector.hpp"

namespace {
using namespace PHOTO;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FIGURE = RECIPE::FIGURE;
using COMMANDS::Fields;

constexpr STRING::Hot SHAPE =
  "shape <rectangle | ellipse | polygon | line> <x> <y> <w> <h> [<field> <value>]...";
constexpr STRING::Hot PATH = "path <M L C Z and numbers> [<field> <value>]...";
constexpr Whole FIELDS = 6;

void added(SHELL::Session &session, const PICTURE::Rule &rule) {
  const Whole front = DOCUMENTS::GET::front();
  const Flag idle =
    front != 0 && VIEWS::PIECE::GET::idle(front) && DOCUMENTS::ready(front);
  if (!idle) return COMMANDS::refused(session, "the picture is not free");
  const PICTURE::Picture &before = DOCUMENTS::GET::picture(front);
  PICTURE::Picture after = TOOLS::VECTOR::added(
    before, PICTURE::SHAPE, "", rule, WORK::CREW::share(0.0f));
  static_cast<void>(DOCUMENTS::apply(
    front,
    PICTURE::edit(
      PICTURE::STACKED, before, std::move(after), rule->name + ".title")));
}

void shaped(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Vector<String> known = {
    FIGURE::RECTANGLE, FIGURE::ELLIPSE, FIGURE::POLYGON, FIGURE::LINE};
  if (said.size() < ::FIELDS || !std::ranges::contains(known, said[1]))
    return COMMANDS::refused(session, ::SHAPE);
  Fields fields = {
    {"x", said[2]}, {"y", said[3]}, {"w", said[4]}, {"h", said[5]}};
  const auto more = COMMANDS::paired(said, ::FIELDS);
  fields.insert(fields.end(), more.begin(), more.end());
  const PICTURE::Rule rule = COMMANDS::told(RECIPE::made(said[1], {}), fields);
  rule ? ::added(session, rule) : COMMANDS::refused(session, ::SHAPE);
}

void outlined(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const SHEET::Sheet &sheet = RECIPE::row(FIGURE::PATH)->sheet;
  String text;
  Whole at = 1;
  for (; at < said.size() && SHEET::find(sheet, said[at]) == NONE; ++at)
    text += said[at] + " ";
  const Flag read = !text.empty() && PATH::read(text).has_value();
  const PICTURE::Rule rule =
    read ? COMMANDS::told(
             RECIPE::made(FIGURE::PATH, {}, {text}), COMMANDS::paired(said, at))
         : nullptr;
  rule ? ::added(session, rule) : COMMANDS::refused(session, ::PATH);
}

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  const PICTURE::Rule rule = VIEWS::VECTOR::GET::rule();
  if (!rule) return COMMANDS::refused(session, "no type and no shape");
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  const PICTURE::Layer &layer = PICTURE::layer(picture, picture.aimed);
  PICTURE::Picture alone = picture;
  alone.layers = {layer};
  String line = std::format(
    "vector {} \"{}\" digest {:08x}", rule->name, layer.facts.name,
    PICTURE::digest(alone));
  const SHEET::Sheet &sheet = RECIPE::VECTOR::figure(rule->name)->sheet;
  for (const SHEET::Field &field : sheet.fields)
    line += std::format(" {} {}", field.id, COMMANDS::stated(*rule, field));
  session.print(line);
}

const Flag filed =
  COMMANDS::offer({"shape", "", ::SHAPE, ::shaped}) &&
  COMMANDS::offer({"path", "", ::PATH, ::outlined}) &&
  COMMANDS::offer({"vector", "", "Prints the shape or type in hand", ::told});

}  // namespace
