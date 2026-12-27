// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../picture.hpp"

namespace PHOTO::SESSION::EXPORT {

constexpr Float LEAST = 1.0f, MOST = 400.0f, FULL = 100.0f;

struct Choice {
  String format = "png";
  Whole quality = 90;
  Float percent = FULL;
  auto operator==(const Choice &) const -> Flag = default;
};

struct Last {
  String path;
  Choice choice;
};

void measure(Whole document, const Choice &choice);

void forget();

void write(
  Whole document, const String &path, const Choice &choice, Flag replace);

void halt(Whole document);

void last(Whole document, const Last &last);

void turn();

void close();

namespace GET {

auto asked(Whole document) -> Last;

auto last(Whole document) -> Last;

auto choice(Whole document) -> Choice;

auto working(Whole document) -> Flag;

auto done(Whole document) -> Float;

auto done() -> Float;

auto measured(Whole document, const Choice &choice) -> std::optional<Whole>;

auto wanted() -> const Choice &;

auto sides(Whole document, const Choice &choice) -> PICTURE::Size;

auto fits(PICTURE::Size sides, const Choice &choice) -> Flag;

}  // namespace GET

}  // namespace PHOTO::SESSION::EXPORT
