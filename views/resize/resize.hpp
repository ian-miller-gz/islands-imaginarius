// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <atomic>
#include <memory>

#include "../../session.hpp"
#include "../../views.hpp"
#include "../../work.hpp"

namespace PHOTO::VIEWS::RESIZE {

constexpr STRING::Hot NAME = "resize", TURN = "rotate";

struct Made {
  PICTURE::Picture before;
  COMPOSITE::Levels levels;
  PICTURE::Edit edit;
  STRING::Hot note = "";
  Whole parts = 1;
  std::atomic<Whole> done{0};
};

using Make = std::function<Flag(Made &made, const WORK::Share &share)>;

void begin(Whole document, Make make);

struct Standing {
  Whole document = 0;
  PICTURE::Size size;
  Integer dots = 72;
  Flag linked = true, percent = false;
  PICTURE::Reading reading = PICTURE::BICUBIC;
};
auto standing() -> Standing &;

void read(GUI::Handle page);
void write(GUI::Handle page);

void seat(GUI::Handle page, STRING::Hot id);

auto typed(GUI::Handle page, STRING::Hot id) -> Flag;

auto entered(GUI::Handle page) -> Flag;

void note(GUI::Handle page);

template <Whole COUNT>
void choose(
  GUI::Handle page, const STRING::Hot (&words)[COUNT], Whole &chosen) {
  for (Whole one = 0; one < COUNT; ++one)
    if (GUI::GET::clicked(page, words[one])) chosen = one;
  for (Whole one = 0; one < COUNT; ++one)
    GUI::set(
      page, words[one], GUI::Style{one == chosen ? "selected" : "word"});
}

auto weighed(PICTURE::Size size) -> String;

auto free() -> Whole;

}  // namespace PHOTO::VIEWS::RESIZE
