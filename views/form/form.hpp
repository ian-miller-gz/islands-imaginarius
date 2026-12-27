// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.form.hpp"
#include "form.tail.hpp"

namespace PHOTO::VIEWS::FORM {

struct Standing {
  Form form;
  SHEET::Sheet sheet;
  VALUES::Standing values;
  Given given;
  Whole document = 0;
  Flag tries = false;
  Flag opened = false;
  Flag owed = false;
  Flag called = false;
  Flag landed = false;
};

auto state() -> Standing &;

auto previewed() -> Flag &;

auto kept() -> Map<String, SHEET::Values> &;

auto found(const String &name) -> const Form *;

auto forms() -> const Vector<Form> &;

auto heard(const SHEET::Sheet &sheet) -> SHEET::Sheet;

auto pressed(const SHEET::Sheet &sheet, Whole field) -> const Press *;

void turn();

auto begun(const Form &form, Flag fresh) -> SHEET::Values;

void reset();

void type(GUI::Handle page);

void opened();

void sift(GUI::Handle page);

auto hear(const KEYS::Chord &struck, Flag repeated) -> HEARING::Answer;

auto reaches(GUI::Position at) -> Flag;

void withdraw();

}  // namespace PHOTO::VIEWS::FORM
