// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../session.hpp"

namespace PHOTO::VIEWS::FILES {

void refused(const SESSION::FILING::Landed &landed);

auto named(const String &path) -> String;

void called();

void twin(Whole document);

}  // namespace PHOTO::VIEWS::FILES
