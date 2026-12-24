#include "cup.hpp"
#include "view.hpp"
#include <deque>
enum Screen {
  Home,
  Setup,
  Options,
  Controls,
  Roster,
  Bracket,
  Match,
  Paused,
  Result,
  Credits
};
const string modes[] = {"Exhibition", "Feudal Cup", "Practice", "Shootout"};
const string actions[] = {"Up",          "Down",  "Left",   "Right",
                          "Pass",        "Shoot", "Check",  "Sprint",
                          "Deke / poke", "Stop",  "Switch", "Lift puck"};
struct App : Art {
  Screen page = Home, back = Home;
  int row = 0, mode = 0, club[2]{0, 8}, venue = 0, humans = 1, length = 1,
      cam = 0, volume[3]{6, 8, 8}, res = 1;
  int keys[2][12] = {{KEY_W, KEY_S, KEY_A, KEY_D, KEY_J, KEY_K, KEY_L,
                      KEY_LEFT_SHIFT, KEY_U, KEY_SPACE, KEY_I, KEY_O},
                     {KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_KP_1, KEY_KP_2,
                      KEY_KP_3, KEY_RIGHT_SHIFT, KEY_KP_4, KEY_RIGHT_CONTROL,
                      KEY_KP_5, KEY_KP_6}};
  int buttons[8] = {7, 6, 8, 12, 10, 9, 5, 11};
  bool classic = false, capture = false, won = false, champ = false,
       quit = false;
  Game g;
  Cup cup;
  std::array<Command, 2> pending{};
  float held[2]{}, acc = 0;
  V focus;
  std::deque<V> trails;
  std::deque<Game> tape;
  float replay = -1;
  string path;
  int seconds() { return 30 << length; }
  void save() {
    Json data = {{"bracket", cup.field}, {"round", cup.round},
                 {"volume", volume},     {"keys", keys},
                 {"buttons", buttons},   {"camera", cam},
                 {"classic", classic},   {"length", length}};
    std::ofstream(path) << data.dump(2);
  }
  void load() {
    const char *dir = getenv("HOME");
#ifdef _WIN32
    dir = getenv("APPDATA");
#endif
    path = string(dir ? dir : GetApplicationDirectory()) + "/.feudal-ice.json";
    try {
      Json d;
      std::ifstream(path) >> d;
      cup.field = d.at("bracket").get<std::vector<int>>();
      cup.round = d.at("round");
      if (cup.round < 0 || cup.round > 3 ||
          (!cup.field.empty() &&
           cup.field.size() != std::array<size_t, 4>{10, 8, 4, 2}[cup.round]))
        cup.field.clear();
      for (int n : cup.field)
        if (n < 0 || n >= 10) {
          cup.field.clear();
          break;
        }
      for (int t = 0; t < 2; t++)
        for (int i = 0; i < 12; i++)
          keys[t][i] = clamp(d.at("keys").at(t).at(i).get<int>(), 1, 348);
      for (int j = 0; j < 8; j++)
        buttons[j] = clamp(d.at("buttons").at(j).get<int>(), 1, 17);
      for (int j = 0; j < 3; j++)
        volume[j] = clamp(d.at("volume").at(j).get<int>(), 0, 10);
      cam = clamp(d.at("camera").get<int>(), 0, 2);
      classic = d.at("classic");
      length = clamp(d.at("length").get<int>(), 0, 3);
    } catch (...) {
      cup.field.clear();
    }
  }
  void levels() {
    if (audio)
      for (int i = 0; i < 19; i++)
        if (IsSoundValid(sounds[i]))
          SetSoundVolume(sounds[i], volume[i == 0 || i >= 7 ? 0
                                           : i == 1         ? 2
                                                            : 1] *
                                        .085f);
  }
  void go(Screen s) {
    page = s;
    row = 0;
    capture = false;
  }
  void bracket() {
    club[0] = cup.field[0];
    club[1] = cup.field[1];
    venue = club[1];
    mode = 1;
    humans = 1;
    go(Bracket);
  }
  void start() {
    if (audio) {
      for (int i = 0; i < 19; i++)
        if (IsSoundValid(sounds[i]))
          StopSound(sounds[i]);
    }
    go(Match);
    g = Game{};
    g.practice = mode == 2;
    g.shootout = mode == 3;
    g.classic = classic;
    g.duration = g.clock = seconds();
    g.reset();
    for (int i = 0; i < 12; i++) {
      auto &p = teams[club[i / 6]]["players"][i % 6];
      g.a[i].speed = p["speed"];
      g.a[i].power = p["power"];
    }
    Json balance;
    std::ifstream("balance.json") >> balance;
    g.pace = balance.at("skating_speed");
    g.sprint = balance.at("sprint_multiplier");
    g.penaltyTime = balance.at("penalty_seconds");
    g.passSpeed = balance.at("pass_speed");
    g.wrist = balance.at("wrist_speed");
    g.bonus = balance.at("charge_bonus");
    g.goalieSpeed = balance.at("goalie_speed");
    g.bufferTime = balance.at("shot_buffer");
    g.recovery = balance.at("check_recovery");
    pending = {};
    focus = {};
    held[0] = held[1] = acc = 0;
    trails.clear();
    tape.clear();
    replay = -1;
    champ = false;
  }
  void finish() {
    won = g.shootout ? g.duel[0] > g.duel[1] : g.score[0] > g.score[1];
    if (mode == 1) {
      if (won)
        cup.advance();
      champ = won && cup.field.size() == 1;
      if (champ || !won)
        cup.field.clear();
      save();
    }
    play(won ? 7 : 8);
    go(Result);
  }
  bool pad(int b) {
    return IsGamepadAvailable(0) && IsGamepadButtonPressed(0, b);
  }
  Command read(int t) {
    int id = humans == 2 && IsGamepadAvailable(0) && !IsGamepadAvailable(1)
                 ? (t ? 0 : -1)
                 : t;
    bool has = id >= 0 && IsGamepadAvailable(id);
    auto key = [&](int k, bool once = false) {
      return (once ? IsKeyPressed(keys[t][k]) : IsKeyDown(keys[t][k])) ||
             (k >= 4 && has &&
              (once ? IsGamepadButtonPressed(id, buttons[k - 4])
                    : IsGamepadButtonDown(id, buttons[k - 4])));
    };
    Command c;
    c.move = {float(key(3) - key(2)), float(key(1) - key(0))};
    V aim;
    if (has) {
      V axis = {GetGamepadAxisMovement(id, 0), GetGamepadAxisMovement(id, 1)};
      if (axis.len() > .2)
        c.move = axis;
      aim = {GetGamepadAxisMovement(id, 2), GetGamepadAxisMovement(id, 3)};
    }
    if (c.move.len() > 1)
      c.move = c.move.unit();
    c.pass = key(4, true);
    c.swap = key(10, true);
    c.brake = key(9);
    c.hit = key(6, true);
    c.trick = key(8, true);
    c.high = key(11);
    c.sprint = key(7);
    if (key(5) || aim.len() > .55)
      held[t] = std::min(1.f, held[t] + GetFrameTime() * 1.65f);
    else if (held[t] > 0) {
      c.shoot = true;
      c.charge = held[t];
      held[t] = 0;
    }
    return c;
  }
  void update() {
    if (replay >= 0) {
      replay += GetFrameTime() * 75;
      if (replay >= tape.size())
        replay = -1;
      return;
    }
    auto &cmd = pending;
    for (int t = 0; t < humans; t++) {
      Command old = cmd[t];
      cmd[t] = read(t);
      auto &now = cmd[t];
      now.pass |= old.pass;
      now.swap |= old.swap;
      now.hit |= old.hit;
      now.trick |= old.trick;
      if (old.shoot) {
        now.shoot = true;
        now.charge = old.charge;
      }
      if (cmd[t].brake && g.a[g.active[t]].v.len() > 6 && audio &&
          !IsSoundPlaying(sounds[5]))
        play(5);
    }
    acc += std::min(.15f, GetFrameTime());
    while (acc >= Game::dt) {
      acc -= Game::dt;
      if (g.phase == Drop)
        tape.clear();
      if (g.phase == Live) {
        tape.push_back(g);
        if (tape.size() > 250)
          tape.pop_front();
      }
      g.tick(cmd, humans);
      if (g.phase == Goal && g.event == 1 && !g.practice && tape.size() > 6) {
        tape.push_back(g);
        play(1);
        replay = 0;
        acc = 0;
        break;
      }
      for (auto &c : cmd)
        c.pass = c.swap = c.shoot = c.hit = c.trick = false;
      if (g.event)
        play(g.event);
      if (g.phase == Finished) {
        finish();
        return;
      }
    }
    if (g.phase == Live)
      for (int i = 0; i < 12; i++)
        if (g.present(i) && g.a[i].v.len() > 5) {
          trails.push_back(g.a[i].p);
          if (trails.size() > 450)
            trails.pop_front();
        }
    V target = g.puck + g.vel * .11f;
    target.x = clamp(target.x, -22.f, 22.f);
    target.z = clamp(target.z, -8.f, 8.f);
    focus = focus + (target - focus) * std::min(1.f, GetFrameTime() * 6);
  }
  void box(int x, int y, int w, int h, Color c = navy) {
    DrawRectangle(x, y, w, h, Fade(c, .95f));
    DrawRectangleLines(x, y, w, h, gold);
  }
  void game() {
    bool review = replay >= 0;
    const auto &g = review ? tape[size_t(replay)] : this->g;
    V focus = review ? g.puck : this->focus;
    Camera3D camera{xyz(focus, cam == 0   ? 18.f
                               : cam == 1 ? 25.f
                                          : 11.f) +
                        Vector3{0, 0, cam == 1 ? 11.f : 17.f},
                    xyz(focus),
                    {0, 1, 0},
                    47,
                    CAMERA_PERSPECTIVE};
    if (review)
      camera.position = xyz(focus, 8) + Vector3{5, 0, 11};
    BeginMode3D(camera);
    arena(venue);
    if (!g.shootout) {
      Player referee;
      referee.face = {.23f, 1};
      referee.p = g.phase == Drop ? g.spot + V{0, -1.3f}
                                  : V{clamp(g.puck.x * .74f, -19.f, 19.f), -11};
      skater(ref, referee, 0, false, false, false, 1.16, true);
    }
    for (auto v : trails)
      DrawLine3D(xyz(v, .016), xyz(v + V{.23, .06}, .016), Fade(WHITE, .46));
    for (int i = 0; i < 12; i++)
      if (g.present(i)) {
        auto u = g.a[i];
        int t = i / 6;
        DrawCylinder(xyz(u.p, .04), .61, .61, .012, 14, Fade(navy, .24));
        if (g.active[t] == i && humans > t)
          ring(u.p, .89, t ? wine : BLUE, .065);
        skater(body[club[t]][t], u, GetTime() * 10 + i, i % 6 == 5,
               g.phase == Goal && g.puck.x * signFor(i) > 0, i % 2,
               i % 6 == 5 ? 1.36f : 1.16f + .06f * (i % 3));
      }
    DrawCylinder(xyz(g.puck, .08f + g.height), .255, .255, .17, 16, BLACK);
    EndMode3D();
    auto point =
        GetWorldToScreenEx(xyz(g.puck, .3f + g.height), camera, 1280, 720);
    DrawCircleLinesV(point, 10, navy);
    for (int t = 0; t < humans; t++) {
      auto u = g.a[g.active[t]];
      if ((g.practiceGoalie && t == 0) || (g.shootout && g.attempt % 2 != t))
        u = g.a[t * 6 + 5];
      if (g.present(g.active[t]) || g.shootout) {
        auto p = GetWorldToScreenEx(xyz(u.p, 3), camera, 1280, 720);
        DrawTriangle({p.x - 8, p.y}, {p.x, p.y + 11}, {p.x + 8, p.y},
                     t ? wine : BLUE);
      }
      int x = t ? 1120 : 160;
      box(x - 139, 653, 278, 54);
      auto &data = teams[club[t]]["players"][g.active[t] % 6];
      text("#" + to_string(data["number"].get<int>()) + "   " +
               data["name"].get<string>(),
           x, 657, 26);
      DrawRectangle(x - 120, 691, int(240 * (held[t] > 0 ? held[t] : u.energy)),
                    6, held[t] > 0 ? gold : SKYBLUE);
    }
    box(232, 12, 816, 78);
    for (int t = 0; t < 2; t++) {
      shield(club[t], t ? 1005 : 275, 51, 63);
      text(team(club[t]), t ? 875 : 405, 32, 27);
      text(to_string(g.shootout ? g.duel[t] : g.score[t]), t ? 744 : 536, 23,
           48, gold);
      for (int i = t * 6; i < t * 6 + 5; i++)
        if (g.a[i].penalty > 0)
          text("Penalty  " + to_string(int(ceil(g.a[i].penalty))),
               t ? 884 : 395, 94, 25, wine);
    }
    int sec = int(ceil(g.clock));
    text(g.practice ? "Free skate"
                    : TextFormat("%02i:%02i", sec / 60, sec % 60),
         640, 38, g.practice ? 20 : 36);
    text(g.shootout      ? "SHOT " + to_string(g.attempt + 1)
         : g.period == 4 ? "OVERTIME"
                         : "PERIOD " + to_string(g.period),
         640, 18, 17, gold);
    if (review)
      text("REPLAY     /     Enter to skip", 640, 573, 29, gold);
    if (g.practice && page == Match)
      text(g.practiceGoalie ? "G   /   Return to skating"
                            : "G   /   Train in goal",
           640, 610, 25, navy);
    if (g.shootout && page == Match)
      text("Attempt " + to_string(g.attempt + 1) + "    /    " +
               team(club[g.attempt % 2]) +
               " attack    /    Move up or down to guard",
           640, 610, 25, navy);
    if (g.phase != Live && page == Match) {
      box(450, 142, 380, 70);
      text(g.notice, 640, 150, 49, gold);
    }
  }
  string binding(int k) {
    if (k >= 32 && k <= 90)
      return k == 32 ? "Space" : string(1, char(k));
    switch (k) {
    case KEY_LEFT_SHIFT:
      return "Shift";
    case KEY_RIGHT_SHIFT:
      return "R Shift";
    case KEY_RIGHT_CONTROL:
      return "R Ctrl";
    case KEY_UP:
      return "Up";
    case KEY_DOWN:
      return "Down";
    case KEY_LEFT:
      return "Left";
    case KEY_RIGHT:
      return "Right";
    }
    return k >= 320 && k <= 329 ? "Pad " + to_string(k - 320)
                                : "Key " + to_string(k);
  }
  int col = 0;
  void menu() {
    bool ok = IsKeyPressed(KEY_ENTER) || pad(7),
         esc = IsKeyPressed(KEY_ESCAPE) || pad(6);
    int d = int(IsKeyPressed(KEY_DOWN) || pad(3)) -
            int(IsKeyPressed(KEY_UP) || pad(1));
    int h = int(IsKeyPressed(KEY_RIGHT) || pad(2)) -
            int(IsKeyPressed(KEY_LEFT) || pad(4));
    if (page == Match) {
      if (audio && IsSoundPlaying(sounds[0]))
        StopSound(sounds[0]);
      if (g.practice && humans > 0 && (IsKeyPressed(KEY_G) || pad(13)))
        g.practiceGoalie = !g.practiceGoalie;
      if (replay >= 0 && ok)
        replay = -1;
      else if (esc || pad(15) || IsKeyPressed(KEY_P))
        go(Paused);
      else
        update();
      return;
    }
    if (page == Controls && capture) {
      int k = col == 2 ? GetGamepadButtonPressed() : GetKeyPressed();
      if (esc) {
        capture = false;
        return;
      }
      if (k > 0) {
        if (col == 2)
          buttons[row - 4] = k;
        else
          keys[col][row] = k;
        capture = false;
        save();
      }
      return;
    }
    if (audio && page != Paused && page != Result && !IsSoundPlaying(sounds[0]))
      play(0);
    int n = page == Home       ? 8
            : page == Setup    ? 7
            : page == Paused   ? 4
            : page == Options  ? 7
            : page == Controls ? 12
                               : 1;
    row = (row + d + n) % n;
    if (d || h || ok || esc)
      play(6);
    if (page == Home) {
      if (ok) {
        if (row < 4) {
          mode = row;
          go(Setup);
          if (mode == 1)
            humans = 1;
        } else if (row == 4) {
          if (!cup.field.empty())
            bracket();
        } else if (row == 5) {
          back = Home;
          go(Options);
        } else if (row == 6)
          go(Credits);
        else
          quit = true;
      }
    } else if (page == Setup) {
      if (esc) {
        go(Home);
        return;
      }
      if (ok && row == 6) {
        go(Roster);
        return;
      }
      if (ok && row == 0) {
        if (mode == 1) {
          cup.start(club[0]);
          save();
          bracket();
        } else
          start();
        return;
      }
      if (ok && !h)
        h = 1;
      if (h)
        switch (row) {
        case 1:
        case 2:
          if (row == 1 || mode != 1) {
            int &j = club[row - 1];
            j = (j + h + 10) % 10;
            if (row == 1)
              venue = j;
            play(9 + j);
          }
          break;
        case 3:
          if (mode != 1)
            venue = (venue + h + 10) % 10;
          break;
        case 4:
          if (mode != 1)
            humans = (humans + h + 3) % 3;
          break;
        case 5:
          length = (length + h + 4) % 4;
          break;
        }
    } else if (page == Paused) {
      if (esc || (ok && row == 0))
        go(Match);
      else if (ok && row == 1)
        start();
      else if (ok && row == 2) {
        back = Paused;
        go(Options);
      } else if (ok)
        go(Home);
    } else if (page == Options) {
      if (esc) {
        save();
        go(back);
        return;
      }
      if (ok && row == 6) {
        go(Controls);
        return;
      }
      if (ok && !h)
        h = 1;
      if (h) {
        if (row == 0)
          classic = !classic;
        if (row == 1)
          cam = (cam + h + 3) % 3;
        if (row >= 2 && row <= 4) {
          int &v = volume[row - 2];
          v = clamp(v + h, 0, 10);
          levels();
        }
        if (row == 5) {
          res = (res + h + 4) % 4;
          if (IsWindowFullscreen())
            ToggleFullscreen();
          if (res == 3)
            ToggleFullscreen();
          else
            SetWindowSize(960 + res * 320, 540 + res * 180);
        }
      }
    } else if (page == Controls) {
      col = (col + h + 3) % 3;
      if (col == 2 && row < 4)
        col = 0;
      if (esc)
        go(Options);
      else if (ok) {
        while (GetKeyPressed()) {
        }
        capture = true;
      }
    } else if (page == Bracket) {
      if (esc)
        go(Home);
      else if (ok)
        start();
    } else if (page == Result && (esc || ok)) {
      if (mode == 1 && won && !champ)
        bracket();
      else
        go(Home);
    } else if (esc || ok)
      go(page == Roster ? Setup : Home);
  }
  void list(std::vector<string> items, float x, float y, int width,
            int gap = 52) {
    for (int i = 0; i < int(items.size()); i++) {
      bool on = row == i;
      if (on)
        box(x - width / 2, y, width, gap - 4, wine);
      text(items[i], x, y + 5, 29, on ? gold : snow);
      y += gap;
    }
  }
  void draw() {
    ClearBackground(navy);
    if (page == Match || page == Paused || page == Result) {
      game();
      if (page == Match)
        return;
      DrawRectangle(0, 0, 1280, 720, Fade(navy, .68));
    } else {
      DrawRectangleGradientV(0, 0, 1280, 720, {7, 15, 33, 255},
                             {51, 79, 106, 255});
      for (int j = 0; j < 220; j++)
        DrawCircle((j * 893) % 1280,
                   int(fmod(j * 178.3 + GetTime() * (12 + j % 31), 720)),
                   1 + j % 2, Fade(WHITE, .19));
      if (page == Home || page == Setup) {
        BeginMode3D({{0, 1.56f, 6.1f},
                     {0, 1.28f, 0},
                     {0, 1, 0},
                     36,
                     CAMERA_PERSPECTIVE});
        for (int t = 0; t < 2; t++) {
          float s = t ? 1 : -1;
          Player u;
          u.p = {s * 2.16f, 0};
          u.face = {-.46f * s + .07f * sinf(GetTime()), 1};
          DrawCylinder(xyz(u.p, -.12), 1.03, 1.04, .08, 32, navy);
          DrawCylinder(xyz(u.p, -.047), 1, 1, .015, 32, gold);
          skater(body[club[t]][t], u, 0, false, false, t == 1, 1.26);
        }
        EndMode3D();
      }
    }
    DrawRectangle(20, 20, 1240, 2, gold);
    DrawRectangle(20, 698, 1240, 2, gold);
    string hint = "Arrows   /   Select     -     Enter   /   Confirm     -     "
                  "Esc   /   Back";
    if (page == Home) {
      text("FEUDAL ICE", 640, 36, 108, {38, 94, 140, 255});
      text("FEUDAL ICE", 640, 29, 108, snow);
      text("Many Kingdoms. One Cup. No Mercy.", 640, 151, 30, gold);
      list({"Exhibition", "Feudal Cup", "Practice", "Shootout",
            cup.field.empty() ? "No saved Cup" : "Continue Cup", "Options",
            "Credits", "Exit"},
           640, 219, 334);
      hint = "Up / Down     Choose         Enter / A     Select";
    } else if (page == Setup) {
      text(modes[mode], 640, 51, 72, gold);
      for (int t = 0; t < 2; t++)
        shield(club[t], t ? 1194 : 86, 103 + sinf(GetTime() * 2) * 5, 116);
      list({mode == 1 ? "Begin new Cup" : "Drop the puck",
            "Home   " + team(club[0]),
            mode == 1 ? "Draw opponents" : "Away   " + team(club[1]),
            mode == 1 ? "Away arenas" : teams[venue]["arena"].get<string>(),
            humans == 0   ? "Watch AI vs AI"
            : humans == 1 ? "Player vs AI"
                          : "Local two player",
            to_string(seconds()) + " second periods", "Inspect rosters"},
           640, 186, 428, 57);
      hint =
          "Left / Right    Change         Enter    Choose         Esc    Back";
    } else if (page == Options) {
      text("Options", 640, 60, 72, gold);
      list({classic ? "Classic Hockey" : "Feudal Mayhem",
            cam == 0   ? "Broadcast"
            : cam == 1 ? "High arcade"
                       : "Close action",
            "Music   " + to_string(volume[0]),
            "Effects   " + to_string(volume[1]),
            "Crowd   " + to_string(volume[2]),
            std::array<string, 4>{"960 x 540", "1280 x 720", "1600 x 900",
                                  "Fullscreen"}[res],
            "Controls"},
           640, 177, 470, 58);
      hint = "Rule changes apply to new matches.     F11    Fullscreen";
    } else if (page == Controls) {
      text("Controls", 640, 32, 55, gold);
      text("Action", 340, 107, 26);
      text("Home", 580, 107, 26);
      text("Away", 774, 107, 26);
      text("Gamepad", 960, 107, 26);
      for (int j = 0; j < 12; j++) {
        int y = 148 + 39 * j;
        text(actions[j], 340, y, 25, j == row ? gold : snow);
        for (int k = 0; k < 3; k++)
          text(capture && row == j && col == k ? "..."
               : k < 2                         ? binding(keys[k][j])
               : j < 4 ? "Left stick"
                       : "Button " + to_string(buttons[j - 4]),
               580 + 190 * k, y, 25, j == row && col == k ? gold : snow);
      }
      hint = "Enter to rebind    /    Esc to return    /    Hold shoot and "
             "release";
    } else if (page == Roster) {
      for (int t = 0; t < 2; t++) {
        int x = t ? 929 : 351;
        text(team(club[t]), x, 60, 53, gold);
        text("Position     Name       Speed / Power", x, 168, 27);
        for (int j = 0; j < 6; j++) {
          auto p = teams[club[t]]["players"][j];
          text(std::array<string, 6>{"C", "LW", "RW", "LD", "RD", "G"}[j] +
                   "    " + p["name"].get<string>() + "     " +
                   TextFormat("%d / %d", int(100 * p["speed"].get<float>()),
                              int(100 * p["power"].get<float>())),
               x, 231 + j * 62, 33);
        }
      }
    } else if (page == Bracket) {
      text("Feudal Cup", 640, 43, 66, gold);
      text(std::array<string, 4>{"Qualifying round", "Quarterfinals",
                                 "Semifinals", "Final"}[cup.round],
           640, 132, 39);
      int pairs = cup.round == 0 ? 2 : cup.field.size() / 2;
      for (int i = 0; i < pairs; i++) {
        int a = cup.field[i * 2], b = cup.field[i * 2 + 1], y = 205 + i * 97;
        box(191, y, 898, 85, i ? navy : wine);
        shield(a, 254, y + 42, 71);
        shield(b, 1026, y + 42, 71);
        text(team(a) + "    vs    " + team(b), 640, y + 21, 35);
      }
      if (!cup.round)
        for (int i = 4; i < 10; i++)
          text(team(cup.field[i]) + "   (bye)", i % 2 ? 870 : 410,
               438 + (i - 4) / 2 * 52, 29);
      hint = "Enter    Play highlighted match        Esc    Save and return";
    } else if (page == Paused) {
      text("Paused", 640, 117, 75, gold);
      list({"Resume", "Restart", "Options", "Leave match"}, 640, 266, 360);
      hint = "J   Pass      K   Shoot      L   Check      I   Switch      U   "
             "Deke / poke";
    } else if (page == Result) {
      shield(club[!won], 640, 232, 227);
      text(champ ? "Feudal Cup Champions" : team(club[!won]) + " win!", 640,
           387, 65, gold);
      hint = "Enter    Continue";
    } else {
      text("Feudal Ice", 640, 140, 90, gold);
      text("Built with raylib and nlohmann JSON", 640, 308, 33);
      text("MedievalSharp by Wojciech Kalinowski", 640, 372, 33);
      text("Music and effects generated with Sound", 640, 436, 33);
    }
    text(hint, 640, 655, 22, gold);
  }
};
int main(int argc, char **argv) {
  bool smoke = argc > 1 && string(argv[1]) == "--smoke";
  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
  InitWindow(1280, 720, "Feudal Ice");
  SetTargetFPS(60);
  SetExitKey(KEY_NULL);
  string dir = GetApplicationDirectory();
#ifdef __APPLE__
  dir += "../Resources/";
#endif
  if (!ChangeDirectory((dir + "assets").c_str()))
    return 2;
  App app;
  app.init();
  app.load();
  app.levels();
  auto target = LoadRenderTexture(1280, 720);
  SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
  for (int f = 0; !WindowShouldClose() && !app.quit; f++) {
    if (IsKeyPressed(KEY_F11))
      ToggleFullscreen();
    if (smoke) {
      if (f == 1)
        app.go(Setup);
      if (f == 2) {
        app.humans = 0;
        app.start();
        app.g.pause = 0;
      }
      if (f >= 12 && f < 22) {
        app.club[0] = app.venue = f - 12;
        app.club[1] = (f - 11) % 10;
        app.start();
      }
      if (f == 22) {
        app.mode = 3;
        app.start();
      }
      if (f == 23) {
        app.cup.start(2);
        app.bracket();
      }
      if (f == 24)
        app.go(Controls);
      if (f == 25)
        app.go(Roster);
      if (f == 26)
        break;
    }
    app.menu();
    BeginTextureMode(target);
    app.draw();
    EndTextureMode();
    BeginDrawing();
    ClearBackground(BLACK);
    float w = GetScreenWidth(), h = GetScreenHeight(),
          s = std::min(w / 1280, h / 720);
    DrawTexturePro(target.texture, {0, 0, 1280, -720},
                   {(w - 1280 * s) / 2, (h - 720 * s) / 2, 1280 * s, 720 * s},
                   {}, 0, WHITE);
    EndDrawing();
    if (smoke && (f == 0 || f == 1 || f == 11))
      TakeScreenshot(TextFormat("frame%i.png", f));
  }
  UnloadRenderTexture(target);
  app.close();
  CloseWindow();
  return 0;
}
