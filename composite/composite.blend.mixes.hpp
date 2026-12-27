// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.blend.hpp"

namespace PHOTO::COMPOSITE::BLEND {

using PICTURE::Strip;

void darken(const Strip &under, const Strip &top, Strip &made);
void multiply(const Strip &under, const Strip &top, Strip &made);
void burn(const Strip &under, const Strip &top, Strip &made);
void linearburn(const Strip &under, const Strip &top, Strip &made);

void lighten(const Strip &under, const Strip &top, Strip &made);
void screen(const Strip &under, const Strip &top, Strip &made);
void dodge(const Strip &under, const Strip &top, Strip &made);
void add(const Strip &under, const Strip &top, Strip &made);

void overlay(const Strip &under, const Strip &top, Strip &made);
void soft(const Strip &under, const Strip &top, Strip &made);
void hard(const Strip &under, const Strip &top, Strip &made);
void vivid(const Strip &under, const Strip &top, Strip &made);
void linear(const Strip &under, const Strip &top, Strip &made);
void pin(const Strip &under, const Strip &top, Strip &made);
void mix(const Strip &under, const Strip &top, Strip &made);

void difference(const Strip &under, const Strip &top, Strip &made);
void exclusion(const Strip &under, const Strip &top, Strip &made);
void subtract(const Strip &under, const Strip &top, Strip &made);
void divide(const Strip &under, const Strip &top, Strip &made);

void darker(const Strip &under, const Strip &top, Strip &made);
void lighter(const Strip &under, const Strip &top, Strip &made);
void hue(const Strip &under, const Strip &top, Strip &made);
void saturation(const Strip &under, const Strip &top, Strip &made);
void colour(const Strip &under, const Strip &top, Strip &made);
void luminosity(const Strip &under, const Strip &top, Strip &made);

}  // namespace PHOTO::COMPOSITE::BLEND
