// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::EXPORT {

constexpr STRING::Hot NAME = "export", WRITE = "export.write";
constexpr STRING::Hot CANCEL = "export.cancel";

struct Standing {
  Whole document = 0;
  String folder, name;
  SESSION::EXPORT::Choice choice;
  String size = "";
};

auto standing() -> Standing &;

auto stands() -> Flag;

auto begun(Whole document) -> Standing;

void choose(GUI::Handle page);

void numbered(SESSION::EXPORT::Choice &choice);

void size(GUI::Handle page);

void path(GUI::Handle page);

void write(GUI::Handle page);

void chosen();

void landed();

}  // namespace PHOTO::VIEWS::EXPORT
