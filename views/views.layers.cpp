// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.layers.hpp"

namespace {

PHOTO::VIEWS::LAYERS::Told standing;

}  // namespace

void PHOTO::VIEWS::LAYERS::tell(const Told &told) { ::standing = told; }

auto PHOTO::VIEWS::LAYERS::GET::told() -> const Told & { return ::standing; }
