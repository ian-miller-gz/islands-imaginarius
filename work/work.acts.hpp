// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "work.hpp"

namespace PHOTO::WORK::ACTS {

struct Act {
  Whole document = 0;
  STRING::Hot note = "";
  Job job;
};

auto ask(Act act) -> Flag;

auto again(Act act) -> Flag;

auto halt(Whole document) -> Flag;

void turn();

void close();

auto share(Whole parts, const Part &part) -> Flag;

void tell(Float done);

namespace GET {

auto done() -> Float;

auto busy(Whole document) -> Flag;

auto busy() -> Flag;

auto note() -> STRING::Hot;

}  // namespace GET

}  // namespace PHOTO::WORK::ACTS
