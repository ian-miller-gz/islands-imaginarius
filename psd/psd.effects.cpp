// SPDX-License-Identifier: AGPL-3.0-or-later
#include "psd.effects.hpp"

namespace {
using namespace PHOTO::PSD::EFFECTS;

constexpr STRING::Hot ANGLE = "#Ang", PIXELS = "#Pxl";

auto thrown(STRING::Hot part) -> Vector<Measure> {
  return {
    {"angle", "lagl", ::ANGLE},
    {"distance", "Dstn", ::PIXELS},
    {part, "Ckmt", ::PIXELS},
    {"size", "blur", ::PIXELS}};
}

}  // namespace

auto PHOTO::PSD::EFFECTS::all() -> const Vector<Effect> & {
  static const Vector<Effect> effects = {
    {"style.shadow", "DrSh", "dropShadowMulti", ::thrown("spread")},
    {"style.inner", "IrSh", "innerShadowMulti", ::thrown("choke")},
    {"style.glow",
     "OrGl",
     "",
     {{"spread", "Ckmt", ::PIXELS}, {"size", "blur", ::PIXELS}}},
    {"style.overlay", "SoFi", "solidFillMulti", {}},
    {"style.stroke", "FrFX", "frameFXMulti", {{"width", "Sz  ", ::PIXELS}}}};
  return effects;
}

auto PHOTO::PSD::EFFECTS::modes() -> const Vector<STRING::Hot> & {
  static const Vector<STRING::Hot> names = {"Nrml",        "Dslv",
                                            "Drkn",        "Mltp",
                                            "CBrn",        "linearBurn",
                                            "darkerColor", "Lghn",
                                            "Scrn",        "CDdg",
                                            "linearDodge", "lighterColor",
                                            "Ovrl",        "SftL",
                                            "HrdL",        "vividLight",
                                            "linearLight", "pinLight",
                                            "hardMix",     "Dfrn",
                                            "Xclu",        "blendSubtraction",
                                            "blendDivide", "H   ",
                                            "Strt",        "Clr ",
                                            "Lmns"};
  return names;
}

auto PHOTO::PSD::EFFECTS::coloured(const Numbers &numbers) -> Whole {
  const SHEET::Sheet &sheet = numbers.row->sheet;
  return SHEET::place(sheet, SHEET::find(sheet, "colour"), 0, numbers.values);
}
