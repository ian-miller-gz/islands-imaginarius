// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "psd.hpp"

namespace PHOTO::PSD {

enum Fault { GOOD, TORN, LARGE, STRANGE };

struct Read {
  PICTURE::Picture picture;
  Fault fault = GOOD;
  Flag lost = false;
};

auto owns(const Vector<Byte> &first) -> Flag;

auto read(
  const Vector<Byte> &file, const Share &share,
  const std::function<void(Float done)> &tell = nullptr) -> Read;

}  // namespace PHOTO::PSD
