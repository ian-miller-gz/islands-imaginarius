// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>
#include <threads/shared.hpp>

#include "../export.hpp"
#include "../work.hpp"
#include "session.export.hpp"

namespace PHOTO::SESSION::EXPORT {

struct Plate {
  PICTURE::Picture picture;
  Flag read = false;
  Flag clear = false;
  Vector<PICTURE::Colour> colours;
};
using Plated = std::shared_ptr<Plate>;

struct Coding {
  PICTURE::Picture picture;
  Choice choice;
  Plated whole = nullptr;
  Plated sized = nullptr;
  Vector<PICTURE::Patch> patches = {};
  PHOTO::EXPORT::Writer writer = {};
  Whole row = 0;
  Float from = 0.0f;
};

auto sides(PICTURE::Size size, const Choice &choice) -> PICTURE::Size;

auto alike(const PICTURE::Picture &one, const PICTURE::Picture &other) -> Flag;

auto alike(
  const PICTURE::Picture &one, const PICTURE::Picture &other,
  const Choice &choice) -> Flag;

auto turn(
  Coding &coding, const WORK::Share &share, Vector<Byte> &out,
  THREADS::Shared<Float> &done) -> Flag;

auto plated(
  Coding &coding, const WORK::Share &share, THREADS::Shared<Float> &done)
  -> Flag;

void read(Plate &plate);

auto rows(const Plate &plate, Whole y, Whole count) -> Vector<PICTURE::Colour>;

struct Hand {
  Plated whole = nullptr, sized = nullptr;
  std::shared_ptr<const Vector<Byte>> file = nullptr;
};
auto hand(const PICTURE::Picture &picture, const Choice &choice) -> Hand;

void still();

}  // namespace PHOTO::SESSION::EXPORT
