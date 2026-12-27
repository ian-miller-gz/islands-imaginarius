// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>
#include <string_view>

#include "convert.head.hpp"

namespace PHOTO::CONVERT::HEAD {

struct Reader {
  std::string_view bytes;
  Flag large = false;

  [[nodiscard]] auto number(Whole at, Whole count) const
    -> std::optional<Whole>;

  [[nodiscard]] auto from(Whole at, Whole most = std::string_view::npos) const
    -> Reader;
};

auto jpeg(const Reader &file) -> Head;

struct Exif {
  Whole turn = 1;
  Float dots = 0.0f;
};

auto exif(const Reader &part) -> Exif;

auto jfif(const Reader &part) -> Float;

auto physical(const Reader &file) -> Float;

auto inches(Whole metre) -> Float;

auto dots(Float told) -> Float;

auto tga(const Reader &file) -> Head;

}  // namespace PHOTO::CONVERT::HEAD
