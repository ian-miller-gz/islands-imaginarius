// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "commands.hpp"
#include "commands.type.hpp"

namespace {
using namespace PHOTO;

constexpr STRING::Hot NAME = "fonts", TOLD = "fonts [<family>]";

void styled(
  SHELL::Session &session, const FONTS::Book &book, const String &family) {
  Whole count = 0;
  for (const FONTS::Face &face : book.faces) {
    if (face.family != family) continue;
    ++count;
    session.print(
      std::format(
        "{} weight {}{} {}", face.style, face.weight,
        face.slanted ? " slanted" : "", FONTS::written(face)));
  }
  if (count == 0) COMMANDS::refused(session, "no such family");
}

void listed(SHELL::Session &session) {
  const std::shared_ptr<const FONTS::Book> book = COMMANDS::shelved();
  const String family = COMMANDS::joined(session.arguments, 1);
  if (!family.empty()) return ::styled(session, *book, family);
  const Vector<String> families = FONTS::families(*book);
  session.print(
    std::format("{} families {} faces", families.size(), book->faces.size()));
  for (const String &one : families) session.print(one);
}

const Flag filed = COMMANDS::offer({::NAME, "", ::TOLD, ::listed});

}  // namespace

auto PHOTO::COMMANDS::shelved() -> std::shared_ptr<const FONTS::Book> {
  if (!FONTS::book()->whole)
    FONTS::publish(
      std::make_shared<const FONTS::Book>(
        FONTS::walked(FONTS::folders(), [] { return false; })));
  return FONTS::book();
}

auto PHOTO::COMMANDS::joined(const Vector<String> &said, Whole from) -> String {
  String text;
  for (Whole at = from; at < said.size(); ++at)
    text += (at > from ? " " : "") + said[at];
  return text;
}
