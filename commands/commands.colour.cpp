// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace HANDS = SESSION::COLOURS::GET;
namespace HSV = PHOTO::PALETTE::HSV;

constexpr STRING::Hot NAME = "colour";
constexpr STRING::Hot KINDS[] = {"first", "second", "swatch", "given"};

auto written(PHOTO::PALETTE::Colour colour) -> String {
  return "#" + PHOTO::PALETTE::HEX::written(colour, true);
}

auto mixed(const HSV::Mix &mix) -> String {
  return std::format(
    "{} {} {}", HSV::degrees(mix), HSV::percent(mix.saturation),
    HSV::percent(mix.value));
}

auto windowed() -> String {
  const COLOUR::Mark now = COLOUR::GET::now();
  const COLOUR::Subject subject = COLOUR::GET::subject();
  if (!COLOUR::GET::standing()) return "window none";
  const String swatch = std::format(
    " {} name {}", subject.swatch, now.name.empty() ? "none" : now.name);
  return std::format(
    "window {}{} trial {} old {} mix {}", ::KINDS[subject.kind],
    subject.kind == COLOUR::SWATCH ? swatch : "", ::written(now.colour),
    ::written(COLOUR::GET::first().colour), ::mixed(now.mix));
}

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  const String &note = FOOT::GET::note();
  session.print(
    std::format(
      "colour first {} second {} {} edits {} note {}",
      ::written(HANDS::first()), ::written(HANDS::second()), ::windowed(),
      DOCUMENTS::GET::document(front).history.count,
      note.empty() ? "none" : note));
}

void framed(SHELL::Session &session) {
  const auto [changed, shown] = COLOUR::GET::frames();
  session.print(std::format("colour changed {} shown {}", changed, shown));
}

void picked(SHELL::Session &session) {
  const auto &[sample, aimed] = PICK::GET::choice();
  const auto [stands, now, old] = PICK::GET::ring();
  session.print(
    std::format(
      "pick {} sample {} ring {}", aimed ? "layer" : "all", sample,
      stands ? ::written(now) + " " + ::written(old) : "none"));
}

const Flag filed =
  COMMANDS::offer(
    {::NAME, "", "Prints the colours and the window that mixes one", ::told}) &&
  COMMANDS::offer(
    {::NAME, "frames", "Prints when a colour changed and was shown",
     ::framed}) &&
  COMMANDS::offer(
    {PICK::NAME, "", "Prints where a colour is taken from", ::picked});

}  // namespace
