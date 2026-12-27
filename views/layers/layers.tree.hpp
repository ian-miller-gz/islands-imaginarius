// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.internal.hpp"

namespace PHOTO::VIEWS::LAYERS {

constexpr STRING::Hot GROUPS = "layers.group", MASKS = "layers.mask";
constexpr STRING::Hot ADJUSTS = "layers.adjust", STYLES = "layers.style";
constexpr STRING::Hot DELETES = "layers.delete";

constexpr STRING::Hot GATHERS = "Group layers", PARTS = "Ungroup";
constexpr STRING::Hot CLIPS = "Clipping mask";
constexpr STRING::Hot CLEARS = "Lock transparent pixels";

void clip(Whole document, Whole layer);

void clip(Whole document);

void rasterize(Whole document);

void group(Whole document);

void gather(Whole document);

void ungroup(Whole document);

void remove(Whole document, const Vector<Whole> &layers, Flag members = true);

void discard(Whole document, const RAISED::Control &at);

}  // namespace PHOTO::VIEWS::LAYERS
