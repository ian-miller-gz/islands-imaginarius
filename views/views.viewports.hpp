// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../viewport.hpp"

namespace PHOTO::VIEWS::VIEWPORTS {

void stand(Whole region, const VIEWPORT::Stand &stand);

void stand(Whole region, Whole document, const VIEWPORT::Stand &stand);

void zoom(Whole region, VIEWPORT::Point at, Float scale);

void zoom(Whole region, Float scale);

void pan(Whole region, VIEWPORT::Point by);

void shift(Whole document, VIEWPORT::Point by, VIEWPORT::Size old);

void fit(Whole document);

namespace GET {

auto standing(Whole region) -> VIEWPORT::Stand;

auto told(Whole region, Whole document) -> VIEWPORT::Stand;

auto screen(Whole region) -> VIEWPORT::Span;

auto aired(Whole region) -> VIEWPORT::Span;

auto window(Whole region) -> VIEWPORT::Window;

auto at(Whole region, Float x, Float y) -> VIEWPORT::Point;

}  // namespace GET

}  // namespace PHOTO::VIEWS::VIEWPORTS
