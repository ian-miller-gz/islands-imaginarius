// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>
#include <threads/shared.hpp>

#include "session.export.coding.hpp"
#include "session.file.internal.hpp"

namespace PHOTO::SESSION::EXPORT {

struct Wrote {
  String own;
  DISK::Stand stand;
};

struct Making {
  THREADS::Shared<Flag> halted{false};
  THREADS::Shared<Float> done{0.0f};
  Whole document = 0;
  Last last;
  String own;
  Flag replace = false;
  Vector<Wrote> wrote;
  DISK::Stand stand;
  Flag begun = false, ended = false;
  Coding coding;
  std::shared_ptr<const Vector<Byte>> file;
  DISK::Beside beside;
  FILING::Answer answer = FILING::DONE;
};
using Held = std::shared_ptr<Making>;

struct Sent {
  Whole document = 0;
  Last asked, last;
  Vector<Wrote> wrote;
};

struct Standing {
  Vector<Sent> sent;
  Vector<Held> making;
  Choice used;
};

auto standing() -> Standing &;

auto sent(Whole document) -> Sent *;

auto making(Whole document) -> Held;

auto turn(Making &making) -> Flag;

}  // namespace PHOTO::SESSION::EXPORT
