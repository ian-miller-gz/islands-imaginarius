// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <memory>

#include "../disk.hpp"
#include "../journal.hpp"
#include "session.documents.hpp"
#include "session.file.holder.hpp"
#include "session.file.hpp"

namespace PHOTO::SESSION::FILING {

struct Known {
  Whole document = 0;
  String title, image;
};

struct Asked {
  Whole document = 0;
  String path;
  Flag replace = false;
};

struct Standing {
  String unnamed, ground;
  Vector<Known> documents;
  Vector<Landed> coming, landed;
  std::array<Whole, EXPORTED + 1> working{};
  Vector<Whole> saving;
  Vector<Asked> waiting;
};

auto standing() -> Standing &;

auto known(Whole document) -> Known *;

void begin(Kind kind);

void land(const Landed &landed);

void end(Kind kind);

auto answered(DISK::Answer answer) -> Answer;

auto beside(const String &path) -> DISK::Beside;

struct Saving {
  Asked asked;
  String own;
  Flag same = true;
  Flag had = false;
  DOCUMENTS::Origin origin;
  Whole standing = 0;
  DISK::Stand known, stand;
  JOURNAL::Pen pen;
  DISK::Beside beside;
  Flag begun = false;
  Answer answer = DONE;
};

auto created(const Asked &asked) -> std::shared_ptr<Saving>;

auto turn(Saving &saving) -> Flag;

}  // namespace PHOTO::SESSION::FILING
