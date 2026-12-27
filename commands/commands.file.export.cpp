// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <format>
#include <optional>

#include "../export.hpp"
#include "../palette.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace SENT = SESSION::EXPORT;

constexpr STRING::Hot USAGE =
  "file export <path> [format] [quality] [percent]";
constexpr Whole PATH = 2;

auto numbered(Vector<String> &said) -> std::optional<Whole> {
  const auto digit = [](Byte one) { return one >= '0' && one <= '9'; };
  if (said.size() < 2 || !std::ranges::all_of(said.back(), digit)) return {};
  const Whole number = STRING::number<Whole>(said.back());
  said.pop_back();
  return number;
}

auto typed(Vector<String> &said) -> String {
  if (said.size() > 1 && PHOTO::EXPORT::format(said.back()) != nullptr) {
    const String name = said.back();
    said.pop_back();
    return name;
  }
  const std::filesystem::path path(said.back());
  const auto *format = PHOTO::EXPORT::ended(
    PALETTE::NAMES::folded(path.extension().string()));
  return format == nullptr ? "png" : format->name;
}

void sent(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  const Vector<String> &all = session.arguments;
  if (front == 0) return COMMANDS::refused(session, "no picture");
  if (all.size() <= ::PATH) return COMMANDS::refused(session, ::USAGE);
  Vector<String> said(all.begin() + ::PATH, all.end());
  const std::optional<Whole> last = ::numbered(said);
  const std::optional<Whole> first = last ? ::numbered(said) : last;
  SENT::Choice choice;
  choice.format = ::typed(said);
  choice.quality =
    std::clamp<Whole>(first.value_or(last.value_or(choice.quality)), 1, 100);
  if (first)
    choice.percent = std::clamp(Float(*last), SENT::LEAST, SENT::MOST);
  String path = said.front();
  for (Whole at = 1; at < said.size(); ++at) path += " " + said[at];
  SENT::write(front, path, choice, false);
}

void measured(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  const SENT::Choice choice = SENT::GET::wanted();
  const auto [w, h] = SENT::GET::sides(front, choice);
  const std::optional<Whole> bytes = SENT::GET::measured(front, choice);
  session.print(
    std::format(
      "measured {} {} {} {}x{} {}", choice.format, choice.quality,
      choice.percent, w, h, bytes ? std::to_string(*bytes) : "unknown"));
}

const Flag offered =
  COMMANDS::offer(
    {"file", "export", "Writes the picture as a file of another type",
     ::sent}) &&
  COMMANDS::offer(
    {"file", "measured", "Prints the file that the Export window would write",
     ::measured});

}  // namespace
