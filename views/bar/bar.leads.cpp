// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "bar.hpp"

namespace {
using namespace PHOTO::VIEWS;

struct Lead {
  STRING::Hot menu = "";
  Whole rank = 0;
  STRING::Hot leads = "", id = "";
};
constexpr Lead LEADS[] = {
  {"file", 30, "file.recent", "leads.file.recent"},
  {"edit", 320, "edit.transform", "leads.edit.transform"},
  {"image", 10, "image.adjust", "leads.image.adjust"},
  {"image", 230, "image.rotate", "leads.image.rotate"},
  {"layer", 110, "layer.fill", "leads.layer.fill"},
  {"layer", 120, "layer.adjust", "leads.layer.adjust"},
  {"layer", 130, "layer.style", "leads.layer.style"},
  {"layer", 210, "layer.mask", "leads.layer.mask"},
  {"layer", 410, "layer.arrange", "leads.layer.arrange"},
  {"layer", 420, "layer.align", "leads.layer.align"},
  {"layer", 430, "layer.path", "leads.layer.path"},
  {"select", 210, "select.modify", "leads.select.modify"},
  {"select", 420, "select.saved", "leads.select.saved"},
  {"select", 430, "select.delete", "leads.select.delete"},
  {"filter", 110, "filter.blur", "leads.filter.blur"},
  {"filter", 120, "filter.distort", "leads.filter.distort"},
  {"filter", 130, "filter.noise", "leads.filter.noise"},
  {"filter", 140, "filter.pixelate", "leads.filter.pixelate"},
  {"filter", 150, "filter.render", "leads.filter.render"},
  {"filter", 160, "filter.sharpen", "leads.filter.sharpen"},
  {"filter", 170, "filter.stylize", "leads.filter.stylize"},
  {"filter", 180, "filter.other", "leads.filter.other"}};

const Flag filed = std::ranges::all_of(::LEADS, [](const Lead &one) {
  return MENU::offer(
    MENU::Row{
      .menu = one.menu, .id = one.id, .rank = one.rank, .leads = one.leads});
});

}  // namespace
