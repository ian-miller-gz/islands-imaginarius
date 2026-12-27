// SPDX-License-Identifier: AGPL-3.0-or-later
#include "type.edit.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS::TYPING;
using namespace INPUT::KEYS;

constexpr STRING::Hot INDENT = "    ";

auto capital(Whole code) -> Whole {
  return code >= 'a' && code <= 'z' ? code - 'a' + 'A' : code;
}

auto chorded(Edit &edit, const Event &event) -> Flag {
  const Whole code = ::capital(event.codepoint);
  if (event.alt && code != 'Z') return false;
  if (code == 'A') return seat(edit, edit.now.words.size(), 0), true;
  if (code == 'Z')
    return static_cast<void>(event.shift ? redo(edit) : undo(edit)), true;
  if (code == 'Y') return static_cast<void>(redo(edit)), true;
  return false;
}

auto lettered(Edit &edit, const Event &event) -> Flag {
  if (event.control) return ::chorded(edit, event);
  if (event.codepoint == ESCAPE || event.codepoint == 0) return false;
  if (event.codepoint == TAB) return put(edit, ::INDENT), true;
  if (!UNICODE::control(event.codepoint))
    put(edit, UNICODE::encode(event.codepoint), LETTERS);
  return true;
}

void erased(Edit &edit, const Event &event, const FONTS::Laid &laid) {
  const Line stood = edit.now;
  const Whole steps = edit.past.size();
  if (stood.at == stood.mark) {
    Event way = event;
    way.action = event.action == ERASE ? LEFT : RIGHT;
    way.shift = true;
    const Run run = edit.run;
    walk(edit, way, laid);
    edit.run = run;
  }
  put(edit, "", ERASED);
  if (edit.past.size() > steps) edit.past.back() = stood;
}

}  // namespace

auto PHOTO::VIEWS::TYPING::typed(
  Edit &edit, const Event &event, const FONTS::Laid &laid) -> Flag {
  switch (event.action) {
    case TEXT:
      return ::lettered(edit, event);
    case ENTER:
      return put(edit, "\n", LETTERS), true;
    case ERASE:
    case DELETE:
      return ::erased(edit, event, laid), true;
    case PRIOR:
    case NEXT:
      return true;
    case HOTKEY:
      return false;
    default:
      return walk(edit, event, laid), true;
  }
}

void PHOTO::VIEWS::TYPING::word(Edit &edit, Whole at) {
  const String &words = edit.now.words;
  if (words.empty()) return;
  const auto kind = [&words](Whole byte) {
    const Char sign = words[byte];
    if (sign == '\n') return 0;
    const auto code = static_cast<unsigned char>(sign);
    const Flag letter = code >= 128 || std::isalnum(code) != 0 || sign == '\'';
    return letter ? 1 : sign == ' ' ? 2 : 3;
  };
  if (at >= words.size() || (kind(at) != 1 && at > 0 && kind(at - 1) == 1))
    at = at == 0 ? 0 : at - 1;
  const auto own = kind(at);
  Whole from = at, to = at + 1;
  while (from > 0 && kind(from - 1) == own) --from;
  while (to < words.size() && kind(to) == own) ++to;
  seat(edit, to, from);
}
