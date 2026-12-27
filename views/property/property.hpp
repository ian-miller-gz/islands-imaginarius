// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::PROPERTY {

auto seen() -> const PICTURE::Picture &;

auto found(const PICTURE::Picture &picture) -> const Case *;

struct Stands {
  const Case *held = nullptr;
  const SHEET::Sheet *sheet = nullptr;
  Float wide = 0.0f, deep = 0.0f;
  Whole told = NONE;
  Whole turn = NONE;
  String text;
};
auto stands() -> const Stands &;

void renew();

auto page(const Stands &one) -> String;

auto deep(const Stands &one) -> Float;

void head(GUI::Handle page);

auto veiled(const PICTURE::Picture &picture) -> Flag;

void sides(GUI::Handle page);

void foot(GUI::Handle page);

void pull(GUI::Handle page);

void drop();

auto values() -> const SHEET::Values &;

void land(SHEET::Values values);

auto locked(const PICTURE::Picture &picture) -> Flag;

auto pared(const RECIPE::Row &row) -> const SHEET::Sheet *;

auto seeded(GUI::Handle page, VALUES::Standing &standing) -> VALUES::Told;

}  // namespace PHOTO::VIEWS::PROPERTY
