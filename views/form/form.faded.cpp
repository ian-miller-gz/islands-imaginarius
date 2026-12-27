// SPDX-License-Identifier: AGPL-3.0-or-later
#include "form.faded.hpp"

using namespace PHOTO;

auto PHOTO::VIEWS::FORM::fadable(
  const HISTORY::History &history, const PICTURE::Picture &now)
  -> const PICTURE::Edit * {
  const auto &[entries, done, base, next, count] = history;
  if (done == 0 || done > entries.size()) return nullptr;
  if (done < entries.size() && entries[done].edit.act != FADED) return nullptr;
  const PICTURE::Edit &last = entries[done - 1].edit;
  if (last.kind != PICTURE::LAID || last.act == FADED) return nullptr;
  if (last.before.size != now.size) return nullptr;
  const Vector<PICTURE::Touch> touched =
    PICTURE::touched(last.before, last.after);
  if (touched.size() != 1) return nullptr;
  const PICTURE::Touch &one = touched.front();
  const PICTURE::Face face =
    now.face == PICTURE::MASK ? PICTURE::MASK : PICTURE::BODY;
  const Flag ours =
    now.face != PICTURE::QUICK && one.layer == now.aimed && one.face == face;
  return ours ? &last : nullptr;
}
