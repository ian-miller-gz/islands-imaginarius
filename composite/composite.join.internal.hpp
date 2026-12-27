// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.join.hpp"
#include "composite.sheet.hpp"

namespace PHOTO::COMPOSITE::JOIN {

auto within(const PICTURE::Picture &picture, const Vector<Whole> &layers)
  -> Vector<Whole>;

auto answered(
  const PICTURE::Picture &picture, const Vector<Whole> &roots, Whole into,
  STRING::Hot act) -> Answer;

auto common(const PICTURE::Picture &picture, const Vector<Whole> &layers)
  -> Whole;

auto outermost(const PICTURE::Picture &picture, Whole layer, Whole group)
  -> Whole;

auto apart(
  const PICTURE::Picture &picture, const Vector<Whole> &layers, Whole group)
  -> PICTURE::Picture;

auto settled(
  const PICTURE::Picture &picture, const Answer &answer, PICTURE::Layer made)
  -> PICTURE::Picture;

auto spread(const Work &work, const WORK::Share &share)
  -> std::shared_ptr<const PICTURE::Beyond>;

auto rebased(const Work &work) -> Flag;

auto moved(const Work &work, Whole tile) -> Flag;

}  // namespace PHOTO::COMPOSITE::JOIN
