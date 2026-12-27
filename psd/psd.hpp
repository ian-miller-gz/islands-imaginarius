// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>
#include <memory>

#include "../picture.hpp"

namespace PHOTO::PSD {

using Part = std::function<Flag(Whole part)>;
using Share = std::function<Flag(Whole parts, const Part &part)>;

constexpr Whole WIDEST = 30000;

struct Work;
auto begin(const PICTURE::Picture &picture) -> std::shared_ptr<Work>;

auto parts(const Work &work) -> Whole;

auto turn(Work &work, Whole part) -> Flag;

auto done(Work &work) -> Vector<Byte>;

auto lost(const PICTURE::Picture &picture) -> Flag;

}  // namespace PHOTO::PSD
