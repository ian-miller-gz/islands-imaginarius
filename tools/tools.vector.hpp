// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "../work.hpp"

namespace PHOTO::TOOLS::VECTOR {

auto added(
  const PICTURE::Picture &picture, PICTURE::Form form, const String &name,
  const PICTURE::Rule &rule, const WORK::Share &share) -> PICTURE::Picture;

auto remade(
  const PICTURE::Picture &picture, const PICTURE::Rule &rule,
  const WORK::Share &share) -> PICTURE::Picture;

auto laid(
  const PICTURE::Picture &picture, const PICTURE::Rule &rule,
  const WORK::Share &share) -> PICTURE::Picture;

auto follow(
  PICTURE::Edit &edit, const PICTURE::Matrix &lie, const WORK::Share &share)
  -> Whole;

auto follow(
  PICTURE::Picture &picture, Whole layer, const PICTURE::Rule &old,
  const PICTURE::Matrix *lie, const WORK::Share &share) -> Flag;

auto flattened(const PICTURE::Edit &edit) -> Flag;

}  // namespace PHOTO::TOOLS::VECTOR
