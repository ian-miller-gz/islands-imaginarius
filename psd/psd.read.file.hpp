// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "psd.bytes.hpp"
#include "psd.marks.hpp"
#include "psd.read.hpp"

namespace PHOTO::PSD {

using Tell = std::function<void(Float done)>;
using Plane = Vector<PICTURE::Channel>;

struct File {
  PICTURE::Size size;
  Whole channels = 0, depth = 0, mode = 0;
  Body colours, resources, layers, whole;
  Fault fault = GOOD;
};
auto opened(const Bytes &bytes) -> File;

struct Notes {
  Float dots = 72.0f;
  Vector<PICTURE::Guide> guides;
  Vector<String> names;
  Whole aimed = NONE;
};
auto notes(Body body) -> Notes;

struct Packed {
  PICTURE::Window room;
  Whole method = PLAIN, depth = 8;
  Body counts, bytes;
};

auto packed(Body data, const PICTURE::Window &room, Whole depth) -> Packed;

auto unpacked(const Packed &packed, const PICTURE::Window &seen, Plane &plane)
  -> Flag;

auto channels(const File &file) -> Vector<Packed>;

}  // namespace PHOTO::PSD
