// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../views.hpp"
#include "commands.layer.hpp"

using namespace PHOTO;
namespace DOCUMENTS = SESSION::DOCUMENTS;

void PHOTO::COMMANDS::applied(
  SHELL::Session &session,
  const std::function<PICTURE::Edit(const PICTURE::Picture &)> &maker) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return refused(session, "no picture");
  if (!VIEWS::PIECE::GET::idle(front) || !DOCUMENTS::ready(front))
    return refused(session, "the picture is not free");
  if (
    DOCUMENTS::apply(front, maker(DOCUMENTS::GET::picture(front))) !=
    DOCUMENTS::LAID)
    refused(session, "nothing is changed by it");
}

auto PHOTO::COMMANDS::rows(
  const PICTURE::Picture &picture, const Vector<String> &said, Whole from)
  -> Vector<Whole> {
  const Whole count = picture.layers.size();
  Vector<Whole> layers;
  for (Whole each = from; each < said.size(); ++each) {
    const Whole row = STRING::number<Whole>(said[each], count);
    if (row >= count) return {};
    layers.push_back(PICTURE::STACK::layer(picture, row));
  }
  return layers;
}
