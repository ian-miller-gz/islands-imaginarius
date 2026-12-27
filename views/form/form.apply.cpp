// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <string_view>
#include <utility>

#include "../../session.hpp"
#include "../../views.hpp"
#include "form.last.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using Clock = std::chrono::steady_clock;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "form.apply";

struct Asked {
  Whole document = 0;
  PICTURE::Rule rule;
  String act;
  Clock::time_point since;
};
Asked asked;
Float taken = 0;

void opened() {
  const TRIAL::Answer answer = TRIAL::open(::asked.document, ::NAME);
  if (answer == TRIAL::WAIT) return;
  if (answer == TRIAL::REFUSED) return void(::asked = {});
  FORM::keep(*::asked.rule);
  TRIAL::show(BAKE::Want{.rule = std::exchange(::asked.rule, nullptr)});
  TRIAL::land(PICTURE::LAID, ::asked.act);
}

void turned() {
  if (::asked.document == 0) return;
  if (::asked.rule) return ::opened();
  if (std::string_view(TRIAL::GET::whose()) == ::NAME) return;
  ::taken = std::chrono::duration<Float>(Clock::now() - ::asked.since).count();
  ::asked = {};
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = TURN, .turn = ::turned}) &&
  STEPS::offer(
    STEPS::Step{
      .name = ::NAME,
      .rank = STEPS::ACT,
      .stands = FORM::GET::applying,
      .ends = true});

}  // namespace

auto PHOTO::VIEWS::FORM::apply(PICTURE::Rule rule, const String &act) -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0 || ::asked.document != 0) return false;
  ::asked = {front, std::move(rule), act, Clock::now()};
  return true;
}

auto PHOTO::VIEWS::FORM::GET::applying() -> Flag {
  return ::asked.document != 0;
}

auto PHOTO::VIEWS::FORM::GET::took() -> Float { return ::taken; }
