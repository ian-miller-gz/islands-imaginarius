// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.internal.hpp"

namespace PHOTO::VIEWS::LAYERS {

constexpr STRING::Hot VIA_COPY = "Layer via copy", VIA_CUT = "Layer via cut";
constexpr STRING::Hot MERGE = "Merge down", VISIBLE = "Merge visible";
constexpr STRING::Hot STAMPS = "Stamp visible";

void duplicate(Whole document);

void copied(Whole document);

void cut(Whole document);

void copy(Whole document);

void paste(Whole document, Flag home);

void pasted(Whole document, PICTURE::Size size);

void merge(Whole document);

void visible(Whole document);

void stamp(Whole document);

void flatten(Whole document);

void flat(Whole document);

auto roomy(Whole document) -> Flag;

namespace GET {

auto cuts(Whole document) -> Flag;

}  // namespace GET

}  // namespace PHOTO::VIEWS::LAYERS
