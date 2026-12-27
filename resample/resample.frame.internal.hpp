// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "resample.frame.hpp"

namespace PHOTO::RESAMPLE::FRAMES {

struct Frame {
  PICTURE::Size from;
  const Want &want;
  const WORK::Share &share;
  Flag flat = false;
  Way way;
  Reading reading = PICTURE::BICUBIC;
};

auto begin(PICTURE::Size from, const Want &want, const WORK::Share &share)
  -> Frame;

auto depth(const Frame &frame) -> Whole;

auto laid(const Frame &frame, Planes from) -> PICTURE::Tiles;
auto laid(const Frame &frame, Covers from) -> PICTURE::Cover;

auto longer(const Frame &frame) -> Float;

auto spread(
  const PICTURE::Layer &layer, const Want &want, const WORK::Share &share)
  -> PICTURE::Layer;

auto guides(const Frame &frame, const Vector<PICTURE::Guide> &from)
  -> Vector<PICTURE::Guide>;

}  // namespace PHOTO::RESAMPLE::FRAMES
