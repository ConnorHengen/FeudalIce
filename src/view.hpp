#pragma once
#include "../third_party/json.hpp"
#include "game.hpp"
#include "raylib.h"
#include "raymath.h"
#include <filesystem>
#include <fstream>
using Json = nlohmann::json;
using std::string;
using std::to_string;
constexpr Color gold = {255, 201, 103, 255}, snow = {216, 243, 255, 255},
                navy = {10, 18, 36, 255}, wine = {153, 30, 52, 255};
Color paint(string hex) {
  return GetColor((unsigned)(std::stoul(hex, nullptr, 16) * 256 + 255));
}
Vector3 xyz(V p, float y = 0) { return {p.x, y, p.z}; }
void ring(V p, float radius, Color c, float y = .028) {
  for (int k = 0; k < 48; k++) {
    float a = k * PI / 24, b = a + PI / 24;
    DrawCylinderEx(xyz(p + V{cosf(a), sinf(a)} * radius, y),
                   xyz(p + V{cosf(b), sinf(b)} * radius, y), .042, .042, 4, c);
  }
}
struct Art {
  Font font;
  Shader armor, ice;
  Model rink;
  Texture2D crest[10];
  Model ref;
  Model body[10][2], hall[10], stick;
  Json teams;
  Sound sounds[19]{};
  bool audio = false;
  void init() {
    std::ifstream("teams.json") >> teams;
    font = LoadFontEx("title.ttf", 112, nullptr, 0);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    ice = LoadShader(nullptr, "ice.fs");
    rink = LoadModelFromMesh(GenMeshPlane(60, 28, 1, 1));
    rink.materials[0].shader = ice;
    armor = LoadShader("armor.vs", "armor.fs");
    armor.locs[SHADER_LOC_MATRIX_MODEL] = GetShaderLocation(armor, "matModel");
    for (int j = 0; j < 10; j++) {
      crest[j] = LoadTexture(TextFormat("%d.png", j));
      hall[j] = LoadModel(TextFormat("hall%d.glb", j));
      hall[j].materials[0].shader = armor;
      for (int b = 0; b < 2; b++) {
        Model &m = body[j][b];
        m = LoadModel(TextFormat("%d%c.glb", j, 'a' + b));
        if (m.boneCount != 23 || !m.meshes[0].boneIds)
          throw std::runtime_error("Invalid rig");
        m.materials[0].shader = armor;
      }
    }
    ref = LoadModel("10a.glb");
    ref.materials[0].shader = armor;
    stick = LoadModel("stick.glb");
    InitAudioDevice();
    audio = IsAudioDeviceReady();
    if (audio)
      for (int j = 0; j < 19; j++)
        if (FileExists(TextFormat("%d.ogg", j)))
          sounds[j] = LoadSound(TextFormat("%d.ogg", j));
  }
  void play(int j) {
    if (audio && j >= 0 && j < 19 && IsSoundValid(sounds[j]))
      PlaySound(sounds[j]);
  }
  void close() {
    if (audio) {
      for (auto s : sounds)
        if (IsSoundValid(s))
          UnloadSound(s);
      CloseAudioDevice();
    }
    for (int i = 0; i < 10; i++) {
      UnloadTexture(crest[i]);
      UnloadModel(hall[i]);
      for (auto m : body[i])
        UnloadModel(m);
    }
    UnloadModel(rink);
    UnloadShader(ice);
    UnloadModel(ref);
    UnloadModel(stick);
    UnloadShader(armor);
    UnloadFont(font);
  }
  string team(int i) { return teams[i]["name"]; }
  Color color(int i, int b = 0) { return paint(teams[i][b ? "away" : "home"]); }
  void shield(int id, float x, float y, float h) {
    DrawTexturePro(crest[id], {0, 0, 256, 288}, {x, y, h * .89f, h},
                   {h * .445f, h * .5f}, 0, WHITE);
  }
  void text(string str, float x, float y, float h, Color c = WHITE) {
    float w = MeasureTextEx(font, str.c_str(), h, 1).x;
    DrawTextEx(font, str.c_str(), {x - w / 2 + 2, y + 3}, h, 1,
               Fade(BLACK, .8));
    DrawTextEx(font, str.c_str(), {x - w / 2, y}, h, 1, c);
  }
  void skater(Model m, Player u, float phase, bool goalie, bool cheer,
              bool left, float size, bool official = false) {
    Transform pose[23];
    std::copy_n(m.bindPose, 23, pose);
    float stride = sinf(phase) * std::min(1.f, u.v.len() / 7);
    float swing = sin(clamp(u.swing / .32f, 0.f, 1.f) * PI);
    float hand = left ? -1 : 1;
    Vector3 top = {-.23f * hand, 1.24f, .46f},
            blade = {(.46f - .61f * swing) * hand, .045f, .91f + .24f * swing};
    for (int k = 0; k < 2; k++) {
      float s = k ? 1 : -1;
      int arm = 8 + 8 * k, leg = arm + 3;
      Vector3 shoulder = pose[arm].translation;
      Vector3 grip = s == hand ? Vector3Lerp(top, blade, .34f) : top;
      if (official)
        grip = {s * .38f, .86f, .2f};
      if (cheer)
        grip = {s * .56f, 2.f, .12f};
      if (goalie)
        grip = {s * .69f, 1.16f, .37f};
      Vector3 delta = grip - shoulder;
      float reach = std::min(.656f, Vector3Length(delta));
      Vector3 axis = Vector3Normalize(delta);
      grip = shoulder + axis * reach;
      Vector3 pole = {s, -.6f, -.7f};
      Vector3 elbow =
          shoulder + axis * (reach * .5f) +
          Vector3Normalize(pole - axis * Vector3DotProduct(pole, axis)) *
              sqrtf(.33f * .33f - reach * reach * .25f);
      pose[arm].rotation = QuaternionFromVector3ToVector3(
          {s, 0, 0}, Vector3Normalize(elbow - shoulder));
      pose[arm + 1].translation = elbow;
      pose[arm + 1].rotation = QuaternionFromVector3ToVector3(
          {s, 0, 0}, Vector3Normalize(grip - elbow));
      pose[arm + 2].translation = grip;
      if (s != hand)
        top = grip;
      pose[leg].rotation = QuaternionFromEuler(-.29f + s * .44f * stride, 0,
                                               s * (goalie ? .48f : .18f));
      pose[leg + 1].translation =
          pose[leg].translation +
          Vector3RotateByQuaternion({0, -.395f, 0}, pose[leg].rotation);
      pose[leg + 1].rotation =
          QuaternionFromEuler(.29f + s * .44f * stride, 0, s * .14f);
      pose[leg + 2].translation =
          pose[leg + 1].translation +
          Vector3RotateByQuaternion({0, -.399f, 0}, pose[leg + 1].rotation);
      if (goalie)
        pose[leg + 1].scale = {1.7f, 1, 1.55f};
    }
    Transform *frame = pose;
    ModelAnimation anim{23, 1, m.bones, &frame, {}};
    UpdateModelAnimation(m, anim, 0);
    float yaw = atan2f(u.face.x, u.face.z);
    Quaternion q = QuaternionFromEuler(0, yaw, 0);
    float fall = clamp(u.down * 4, 0.f, 1.f);
    if (u.down > 0)
      q = QuaternionMultiply(
          q, QuaternionFromEuler(1.47f * fall, 0, .23f * sinf(phase) * fall));
    Vector3 base = xyz(u.p, -.04f + .3f * fall);
    Vector3 rot;
    float angle;
    QuaternionToAxisAngle(q, &rot, &angle);
    DrawModelEx(m, base, rot, angle * RAD2DEG, {size, size, size}, WHITE);
    if (!official && !cheer && u.down <= 0) {
      Vector3 d = top - blade;
      Quaternion stickRot = QuaternionMultiply(
          q, QuaternionFromVector3ToVector3({0, 1, 0}, Vector3Normalize(d)));
      QuaternionToAxisAngle(stickRot, &rot, &angle);
      DrawModelEx(stick, base + Vector3RotateByQuaternion(blade * size, q), rot,
                  angle * RAD2DEG, {size, Vector3Length(d) * size, size},
                  WHITE);
    }
  }
  void arena(int id) {
    DrawModel(hall[id], {}, 1, WHITE);
    rink.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = crest[id];
    DrawModel(rink, {0, -.03f, 0}, 1, WHITE);
    for (int i = 0; i < 950; i++) {
      float x = fmodf(i * 17.47f, 59) - 29.5f, z = fmodf(i * 2.37f, 27) - 13.5f;
      DrawLine3D({x, 0, z}, {x + cosf(i) * 1.3f, 0, z + sinf(i)},
                 Fade(WHITE, .32f));
    }
    Color red = {192, 69, 80, 255}, blue = {54, 110, 173, 255};
    for (int i : {-26, -10, 0, 10, 26})
      DrawCube({float(i), 0, 0}, .16, .02, 28, abs(i) == 10 ? blue : red);
    ring({}, 4, blue);
    for (float s : {1.f, -1.f}) {
      for (float z : {7.f, -7.f}) {
        ring({18 * s, z}, 3, red);
        DrawCylinder({18 * s, 0, z}, .26, .26, .06, 16, red);
      }
      DrawCylinder({s * 26, .012f, 0}, 2.6, 2.6, .023, 32,
                   {109, 183, 222, 255});
      for (float z : {-2.f, 2.f}) {
        DrawCylinder({s * 26, 0, z}, .095, .095, 1.55, 8, red);
        for (int j = 0; j < 6; j++)
          DrawCube({s * 26.75f, .27f * j, z}, 1.5, .035, .035, WHITE);
      }
      DrawCube({26 * s, 1.55, 0}, .16, .16, 4.16, red);
      for (int j = -8; j <= 8; j++)
        DrawCube({s * 27.5f, .74f, j * .25f}, .04, 1.5, .04, WHITE);
      for (int j = 0; j < 6; j++)
        DrawCube({s * 27.5f, .27f * j, 0}, .04, .04, 4, WHITE);
      for (int i = -25; i < 25; i++) {
        DrawCube({i + .5f, .55f, s * 14}, 1, 1.1, .28, snow);
        DrawCube({i + .5f, 1.12f, s * 14}, 1, .14, .31, color(id));
      }
      for (int i = -9; i < 9; i++)
        DrawCube({s * 30, .6f, i + .5f}, .35, 1.2, 1, snow);
      for (float h : {-1.f, 1.f})
        for (int i = 0; i < 16; i++) {
          float a = i * PI / 32;
          DrawCube({s * (25 + 5 * cosf(a)), .56f, h * (9 + 5 * sinf(a))}, .56,
                   1.12, .56, snow);
        }
      for (int k : {-1, 1}) {
        DrawCube({k * 6.f, .57f, s * 14.84f}, 8, .24, .64, {119, 68, 38, 255});
        for (int edge : {-1, 1})
          DrawCube({k * 6.f + edge * 4, 1, s * 14.91f}, .16, 2, 1.6, gold);
      }
      for (int j = 0; j < 4; j++) {
        DrawCube({0, .45f * j, s * (15.7f + j)}, 61, 1.25, 1.15,
                 {60, 50, 56, 255});
        for (int i = -40; i <= 40; i++) {
          float y = 1 + j * .45f + .09f * sinf(GetTime() * 4 + i);
          DrawCube({i * .74f, y, s * (15.7f + j)}, .55, .83, .46,
                   (i + j) % 3 ? color(id, j % 2) : navy);
          DrawSphereEx({i * .74f, y + .55f, s * (15.7f + j)}, .245, 4, 5,
                       {210, 155, 110, 255});
        }
      }
    }
  }
};
