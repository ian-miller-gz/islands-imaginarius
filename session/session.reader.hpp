// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "../work.hpp"
#include "session.file.hpp"

namespace PHOTO::SESSION::READER {

constexpr Whole SIGNED = 64;

struct Got {
  FILING::Answer answer = FILING::DONE;
  PICTURE::Picture picture;
  Flag lost = false;
};

struct Reader {
  STRING::Hot name = "";
  auto (*owns)(const Vector<Byte> &first) -> Flag = nullptr;
  auto (*read)(
    const Vector<Byte> &file, const WORK::Share &share,
    THREADS::Shared<Float> &done) -> Got = nullptr;
};

auto offer(const Reader &reader) -> Flag;

auto reader(const Vector<Byte> &first) -> const Reader *;

}  // namespace PHOTO::SESSION::READER
