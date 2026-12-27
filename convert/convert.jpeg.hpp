// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>
#include <memory>

#include "../picture.hpp"
#include "convert.share.hpp"

namespace PHOTO::CONVERT::JPEG {

struct Image {
  PICTURE::Size size;
  std::unique_ptr<Byte[]> rgba;
};

auto read(
  const Vector<Byte> &file, const Share &share,
  const std::function<void(Float done)> &told) -> Image;

}  // namespace PHOTO::CONVERT::JPEG
