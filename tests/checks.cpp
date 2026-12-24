#include "../src/cup.hpp"
#include "../src/game.hpp"
#include <iostream>
#define CHECK(cond)                                                            \
  do {                                                                         \
    if (!(cond)) {                                                             \
      std::cerr << "Failure at " << __LINE__ << "   " << #cond << "\n";        \
      return 1;                                                                \
    }                                                                          \
  } while (0)
int main() {
  // Close pressure is allowed immediately, but steals and hits have a grace
  // period.
  Game novice;
  novice.owner = 0;
  novice.puck = {0, 0};
  novice.a[6].p = {.6f, 0};
  for (int frame = 0; frame < 98; frame++) {
    novice.possession = frame * Game::dt;
    auto c = novice.bot(6, 6, true);
    CHECK(!c.hit && !c.trick);
    CHECK(c.move.len() <= .851f);
    CHECK(novice.reads[6].think > 0);
  }
  novice.possession = 1.2f;
  bool challenge = false;
  for (int frame = 0; frame < 1200; frame++) {
    auto c = novice.bot(6, 6, true);
    challenge |= c.hit || c.trick;
  }
  CHECK(challenge);
  Game lane;
  lane.owner = 0;
  lane.puck = {13, 7};
  lane.a[1].p = {10, -5};
  lane.a[2].p = {10, 5};
  CHECK(lane.bot(1, 0).move.z < 0);
  lane.puck.x = 16;
  lane.reads[1].think = 0;
  CHECK(lane.bot(1, 0).move.z > 0);
  CHECK(lane.bot(2, 0).move.z > 0);
  CHECK(lane.bot(3, 0).move.x > 0);
  V p{31, 0}, v{100, 0};
  CHECK(boards(p, v) && v.x < 0 && p.x == 30);
  p = {29, 13};
  v = {6, 6};
  CHECK(boards(p, v) && v.z < 0);
  Game line;
  line.phase = Live;
  line.puck = {25.95f, 0};
  line.vel = {16, 0};
  line.physics();
  CHECK(line.score[0] == 0);
  line.physics();
  line.physics();
  CHECK(line.score[0] == 1);
  Game above;
  above.phase = Live;
  above.height = 2;
  above.puck = {25, 0};
  above.vel = {300, 0};
  above.physics();
  CHECK(above.score[0] == 0);
  Game hit;
  hit.phase = Live;
  hit.owner = 6;
  hit.puck = hit.a[6].p;
  Command check;
  check.hit = true;
  hit.act(0, check);
  CHECK(hit.owner == -1 && hit.a[6].down > 0);
  Game foul;
  foul.phase = Live;
  foul.classic = true;
  foul.act(0, check);
  CHECK(foul.phase == Whistle && foul.a[0].penalty > 0);
  Game practice;
  practice.practice = true;
  practice.phase = Live;
  practice.tick();
  CHECK(practice.clock == 60);
  Game g;
  g.phase = Live;
  g.puck = {25, 0};
  g.vel = {350, 0};
  g.physics();
  CHECK(g.score[0] == 1 && g.phase == Goal);
  g.goal(0);
  CHECK(g.score[0] == 1);
  g.reset();
  CHECK(g.puck.x == 0 && g.owner < 0 && g.phase == Drop);
  g.pause = 0;
  g.tick();
  CHECK(g.phase == Live);
  g.tick();
  CHECK(g.clock < 60 && g.owner >= 0);
  int i = g.owner;
  Command c;
  c.pass = true;
  g.act(i, c);
  CHECK(g.owner == -1 && g.vel.len() > 18);
  g.owner = i;
  c = {};
  c.charge = 1;
  c.shoot = true;
  g.act(i, c);
  CHECK(g.vel.len() > 33);
  c = {};
  c.move = {0, 1};
  g.act(i, c);
  CHECK(g.a[i].v.z > 0);
  g.reset();
  g.phase = Live;
  g.puck = {9, 0};
  g.a[2].penalty = .4;
  std::array<Command, 2> cmd{};
  cmd[0].swap = true;
  g.tick(cmd, 2);
  CHECK(g.active[0] != 0 && g.a[2].penalty < .4);
  g.clock = 0;
  g.tick();
  CHECK(g.phase == Break);
  g.pause = 0;
  g.tick();
  CHECK(g.period == 2);
  g.phase = Live;
  g.period = 3;
  g.clock = 0;
  g.score[1] = 1;
  g.tick();
  g.pause = 0;
  g.tick();
  CHECK(g.period == 4);
  g.phase = Live;
  g.clock = 0;
  g.tick();
  g.pause = 0;
  g.tick();
  CHECK(g.shootout);
  for (int j = 0; j < 6; j++) {
    g.endShot(j == 0);
    g.pause = 0;
    g.tick();
  }
  CHECK(g.phase == Finished && g.duel[0] == 1);
  for (int k = 0; k < 10; k++) {
    Cup cup;
    cup.start(k);
    for (int n : {10, 8, 4, 2}) {
      CHECK(int(cup.field.size()) == n && cup.field[0] == k);
      cup.advance();
    }
    CHECK(cup.field.size() == 1);
    Game sim;
    sim.seed += k * 71;
    sim.shootout = k == 0;
    sim.classic = k % 2;
    sim.duration = sim.clock = 15;
    sim.reset();
    for (int j = 0; j < 12; j++)
      sim.a[j].speed = 1 + (j % 4) * .02f;
    for (int j = 0; j < 45000 && sim.phase != Finished; j++) {
      sim.tick();
      CHECK(std::isfinite(sim.puck.x) && std::abs(sim.puck.z) <= 14.02);
    }
    if (sim.phase != Finished)
      std::cerr << "case " << k << " attempts " << sim.attempt << " score "
                << sim.duel[0] << "-" << sim.duel[1] << "\n";
    CHECK(sim.phase == Finished);
  }
}
