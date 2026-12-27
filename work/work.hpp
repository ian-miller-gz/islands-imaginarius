// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <functional>
#include <memory>

#include <common.hpp>
#include <threads.hpp>

namespace PHOTO::WORK {

struct Job {
  std::function<Flag()> turn;
  std::function<void()> land;
  std::function<void()> drop;
  Flag spare = false;
};

using Part = std::function<Flag(Whole part)>;

using Share = std::function<Flag(Whole parts, const Part &part)>;

auto alone() -> const Share &;

struct Hand {
  THREADS::Shared<Flag> called{false};
  THREADS::Signal asked{THREADS::EMPTY};
  THREADS::Worker worker;
};

constexpr Whole HANDS = 7;

struct Desk {
  explicit Desk(Flag threaded) : threaded(threaded) {}
  Desk(const Desk &) = delete;
  auto operator=(const Desk &) -> Desk & = delete;
  ~Desk();
  const Flag threaded;
  Flag standing = false;
  Job job;
  Vector<Job> waiting;
  Vector<Job> dropped;
  THREADS::Signal asked{THREADS::EMPTY};
  THREADS::Signal made{THREADS::EMPTY};
  THREADS::Shared<Flag> halted{false};
  const std::function<void()> *each = nullptr;
  THREADS::Shared<Whole> gate{0};
  THREADS::Signal left{THREADS::EMPTY};
  std::array<Hand, HANDS> hands;
  THREADS::Worker worker;
};

auto create(Flag threaded) -> std::unique_ptr<Desk>;

void ask(Desk &desk, Job job);

auto halt(Desk &desk) -> Flag;

void turn(Desk &desk);

auto share(Desk &desk, Whole parts, const Part &part) -> Flag;

void settle(Desk &desk);

void close(Desk &desk);

namespace GET {

auto busy(const Desk &desk) -> Flag;

}  // namespace GET

}  // namespace PHOTO::WORK
