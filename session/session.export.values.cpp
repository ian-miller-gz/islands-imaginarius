// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "session.export.internal.hpp"
#include "session.values.held.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;
namespace SENT = SESSION::EXPORT;
using SENT::Choice;
using SENT::Last;

using Set = Flag (*)(Choice &choice, const String &text);

auto typed(Choice &choice, const String &text) -> Flag {
  if (PHOTO::EXPORT::format(text) == nullptr) return false;
  choice.format = text;
  return true;
}

auto refined(Choice &choice, const String &text) -> Flag {
  const auto quality = VALUES::held(text, Whole{1}, Whole{100});
  if (quality) choice.quality = *quality;
  return quality.has_value();
}

auto scaled(Choice &choice, const String &text) -> Flag {
  const auto percent = VALUES::held(text, SENT::LEAST, SENT::MOST);
  if (percent) choice.percent = *percent;
  return percent.has_value();
}

template <Set SET>
auto placed(Whole document, const String &text) -> Flag {
  Last last = SENT::GET::last(document);
  if (!SET(last.choice, text)) return false;
  SENT::last(document, last);
  return true;
}

template <Set SET>
auto used(Whole, const String &text) -> Flag {
  return SET(SENT::standing().used, text);
}

auto last(Whole document) -> Choice {
  return SENT::GET::last(document).choice;
}

const VALUES::Row ROWS[] = {
  {"export.path", "", VALUES::PICTURE,
   [](Whole document) {
     const String path = SENT::GET::last(document).path;
     return VALUES::lasting(path) ? path : String();
   },
   [](Whole document, const String &path) {
     SENT::last(document, {path, ::last(document)});
     return true;
   }},
  {"export.format", "png", VALUES::PICTURE,
   [](Whole document) { return ::last(document).format; }, ::placed<::typed>},
  {"export.quality", "90", VALUES::PICTURE,
   [](Whole document) { return std::to_string(::last(document).quality); },
   ::placed<::refined>},
  {"export.percent", "100", VALUES::PICTURE,
   [](Whole document) { return std::format("{}", ::last(document).percent); },
   ::placed<::scaled>},
  {"export.used.format", "png", VALUES::USER,
   [](Whole) { return SENT::standing().used.format; }, ::used<::typed>},
  {"export.used.quality", "90", VALUES::USER,
   [](Whole) { return std::to_string(SENT::standing().used.quality); },
   ::used<::refined>}};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const VALUES::Row &row) { return VALUES::offer(row); });

}  // namespace
