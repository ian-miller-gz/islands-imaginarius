// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../history.hpp"
#include "../picture.hpp"
#include "session.documents.told.hpp"

namespace PHOTO::SESSION::DOCUMENTS {

struct Origin {
  String name, path;
  Whole number = 0;
  Flag worked = false;
};

struct Document {
  Whole document = 0;
  Origin origin;
  PICTURE::Picture picture;
  HISTORY::History history;
};

enum Answer { LAID, SAME, WAIT, STALE };

auto open(
  PICTURE::Picture picture, const Origin &origin, HISTORY::History history = {})
  -> Whole;

void close(Whole document);

auto drawn() -> Whole;

void rename(Whole document, const Origin &origin);

auto apply(Whole document, PICTURE::Edit edit) -> Answer;

auto ready(Whole document) -> Flag;

auto undo(Whole document) -> Flag;

auto redo(Whole document) -> Flag;

auto walk(Whole document, Whole done) -> Flag;

void choose(
  Whole document, Whole aimed, Vector<Whole> chosen, PICTURE::Face face);

void aim(Whole document, Whole layer);

auto free(Whole document) -> Flag;

void refuse(Whole document, const PICTURE::Bar &bar);

void front(Whole document);

namespace GET {

auto all() -> Vector<Whole>;

auto stands(Whole document) -> Flag;

auto document(Whole document) -> const Document &;

auto picture(Whole document) -> const PICTURE::Picture &;

auto front() -> Whole;

}  // namespace GET

}  // namespace PHOTO::SESSION::DOCUMENTS
