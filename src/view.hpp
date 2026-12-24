#pragma once
#include "../third_party/json.hpp"
#include "game.hpp"
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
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
  Font font, caps;
  Texture2D splash, numbers[100];
  Shader armor, ice;
  Model rink;
  Texture2D crest[10];
  Model ref;
  Model body[10][2], hall[10], stick;
  Json teams;
  Sound sounds[21]{};
  bool audio = false;
  void init() {
    std::ifstream("teams.json") >> teams;
    font = LoadFontEx("title.ttf", 64, nullptr, 0);
    caps = LoadFontEx("Cinzel.ttf", 64, nullptr, 0);
    SetTextureFilter(caps.texture, TEXTURE_FILTER_BILINEAR);
    splash = LoadTexture("crown.png");
    SetTextureFilter(splash, TEXTURE_FILTER_BILINEAR);
    for (int i = 0; i < 100; i++) {
      auto image = GenImageColor(256, 96, BLANK);
      Image emblem = LoadImage(TextFormat("%d.png", i == 0 ? 0 : (i - 1) / 10));
      ImageDraw(&image, emblem, {0, 0, 256, 288}, {147, 4, 90, 88}, WHITE);
      UnloadImage(emblem);
      auto label = TextFormat("%d", i);
      float x = (128 - MeasureTextEx(caps, label, 79, 1).x) * .5f;
      for (int dx : {-3, 3})
        for (int dy : {-3, 3})
          ImageDrawTextEx(&image, caps, label, {x + dx, 8.f + dy}, 79, 1, navy);
      for (int dx = -2; dx <= 2; dx++)
        ImageDrawTextEx(&image, caps, label, {x + dx, 8}, 79, 1,
                        {255, 242, 181, 255});
      numbers[i] = LoadTextureFromImage(image);
      UnloadImage(image);
    }
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    ice = LoadShader(nullptr, "ice.fs");
    rink = LoadModelFromMesh(GenMeshPlane(60, 28, 1, 1));
    rink.materials[0].shader = ice;
    armor = LoadShader("armor.vs", "armor.fs");
    armor.locs[SHADER_LOC_MATRIX_MODEL] = GetShaderLocation(armor, "matModel");
    for (int j = 0; j < 10; j++) {
      crest[j] = LoadTexture(TextFormat("%d.png", j));
      hall[j] = LoadModel(TextFormat("hall%d.glb", j));
      hall[j].materials[hall[j].meshMaterial[0]].shader = armor;
      for (int b = 0; b < 2; b++) {
        Model &m = body[j][b];
        m = LoadModel(TextFormat("%d%c.glb", j, 'a' + b));
        if (m.boneCount != 23 || !m.meshes[0].boneIds)
          throw std::runtime_error("Invalid rig");
        m.materials[m.meshMaterial[0]].shader = armor;
      }
    }
    ref = LoadModel("10a.glb");
    ref.materials[ref.meshMaterial[0]].shader = armor;
    stick = LoadModel("stick.glb");
    InitAudioDevice();
    audio = IsAudioDeviceReady();
    if (audio)
      for (int j = 0; j < 21; j++)
        if (FileExists(TextFormat("%d.ogg", j)))
          sounds[j] = LoadSound(TextFormat("%d.ogg", j));
  }
  void play(int j) {
    if (audio && j >= 0 && j < 21 && IsSoundValid(sounds[j]))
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
    UnloadTexture(splash);
    for (auto tex : numbers)
      UnloadTexture(tex);
    UnloadFont(caps);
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
  void heading(string str, float x, float y, float h, Color c = gold) {
    float w = MeasureTextEx(caps, str.c_str(), h, 1).x;
    DrawTextEx(caps, str.c_str(), {x - w / 2 + 2, y + 2}, h, 1, BLACK);
    DrawTextEx(caps, str.c_str(), {x - w / 2, y}, h, 1, c);
    DrawTextEx(caps, str.c_str(), {x - w / 2 + 1, y}, h, 1, c);
  }
  void viewLight(Vector3 position) {
    for (Shader sh : {armor, ice})
      SetShaderValue(sh, GetShaderLocation(sh, "eye"), &position,
                     SHADER_UNIFORM_VEC3);
  }
  void skater(Model m, Player u, float phase, bool goalie, bool cheer,
              bool left, float size, bool official = false, int number = 0,
              bool mirror = false) {
    Transform pose[23];
    std::copy_n(m.bindPose, 23, pose);
    float stride = sinf(phase) * std::min(1.f, u.v.len() / 7);
    float speed = std::min(1.f, u.v.len() / 9);
    float crouch =
        goalie ? .24f : .115f + .058f * speed + .022f * sinf(phase * 2);
    float pitch =
        goalie ? .49f : .40f + .37f * speed + .09f * std::max(0.f, u.swing);
    if (cheer) {
      pitch = 0;
      crouch = 0;
    }
    auto lean = QuaternionFromEuler(pitch, 0, -.16f * stride);
    Vector3 hip = {0, .94f, 0};
    for (int j : {1, 2, 3, 4, 5, 6, 7, 8, 15, 16}) {
      pose[j].translation =
          hip + Vector3RotateByQuaternion(pose[j].translation - hip, lean) -
          Vector3{0, crouch, 0};
      pose[j].rotation =
          j == 6 ? QuaternionFromEuler(pitch * .22f, 0, -.08f * stride) : lean;
    }
    float swing = sin(clamp(u.swing / .32f, 0.f, 1.f) * PI);
    float hand = left ? -1 : 1;
    Vector3 top = {-.23f * hand, 1.08f - crouch, .64f + .14f * speed},
            blade = {((u.dodge > 0 ? .84f : .38f) - .61f * swing) * hand, .045f,
                     1.0f + .22f * swing};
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
      // Solve each skate edge against the ice, then place the knee forward.
      Vector3 thigh = pose[leg].translation - Vector3{0, crouch, 0};
      float reachBack = std::max(0.f, s * stride);
      Vector3 foot = {s * (goalie ? .50f : .33f + .24f * reachBack),
                      .156f + .13f * reachBack * reachBack, -.32f * s * stride};
      Vector3 axisLeg = Vector3Normalize(foot - thigh);
      Vector3 forward = {s * .22f, 0, 1};
      Vector3 knee =
          (thigh + foot) * .5f +
          Vector3Normalize(forward -
                           axisLeg * Vector3DotProduct(forward, axisLeg)) *
              sqrtf(
                  std::max(0.f, .16f - Vector3DistanceSqr(foot, thigh) * .25f));
      pose[leg].translation = thigh;
      pose[leg].rotation = QuaternionFromVector3ToVector3(
          {0, -1, 0}, Vector3Normalize(knee - thigh));
      pose[leg + 1].translation = knee;
      pose[leg + 1].rotation = QuaternionFromVector3ToVector3(
          {0, -1, 0}, Vector3Normalize(foot - knee));
      pose[leg + 2].translation = foot;
      pose[leg + 2].rotation =
          QuaternionFromEuler(.24f * reachBack, .24f * s, 0);
      if (goalie)
        pose[leg + 1].scale = {1.7f, 1, 1.55f};
    }
    Transform *frame = pose;
    ModelAnimation anim{23, 1, m.bones, &frame, {}};
    // The generated rig has one influence per vertex. Translation never affects
    // a normal.
    UpdateModelAnimationBones(m, anim, 0);
    Mesh &mesh = m.meshes[0];
    for (int j = 0; j < mesh.vertexCount; j++) {
      auto matrix = mesh.boneMatrices[mesh.boneIds[4 * j]];
      int k = j * 3;
      auto *v = mesh.vertices + k;
      auto *n = mesh.normals + k;
      Vector3 point = Vector3Transform({v[0], v[1], v[2]}, matrix);
      matrix.m12 = matrix.m13 = matrix.m14 = 0;
      Vector3 normal = Vector3Transform({n[0], n[1], n[2]}, matrix);
      for (int axis = 0; axis < 3; axis++) {
        mesh.animVertices[k + axis] = axis == 0   ? point.x
                                      : axis == 1 ? point.y
                                                  : point.z;
        mesh.animNormals[k + axis] = axis == 0   ? normal.x
                                     : axis == 1 ? normal.y
                                                 : normal.z;
      }
    }
    UpdateMeshBuffer(mesh, 0, mesh.animVertices,
                     mesh.vertexCount * 3 * sizeof(float), 0);
    UpdateMeshBuffer(mesh, 2, mesh.animNormals,
                     mesh.vertexCount * 3 * sizeof(float), 0);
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
    auto &tex =
        m.materials[m.meshMaterial[0]].maps[MATERIAL_MAP_DIFFUSE].texture;
    auto prev = tex;
    if (number > 0)
      tex = numbers[number % 100];
    if (mirror) {
      base.y = -base.y - .08f;
      rlDisableBackfaceCulling();
    }
    DrawModelEx(m, base, rot, angle * RAD2DEG,
                {size, mirror ? -size : size, size}, WHITE);
    tex = prev;
    if (mirror) {
      rlEnableBackfaceCulling();
      return;
    }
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
  void galleries(int id, float s) {
    float now = GetTime();
    Color stone[]{{66, 60, 73, 255},
                  {84, 77, 88, 255},
                  {98, 87, 89, 255},
                  {73, 72, 89, 255}};
    for (int j = 0; j < 8; j++)
      for (int i = -8; i <= 8; i++)
        DrawCube({s * 35.8f, j * .96f + .45f, i * 2.f + (j % 2)}, 1.2, .93,
                 1.97, stone[(i * 31 + 256 + j * 7) % 4]);
    for (int i = -3; i <= 3; i++) {
      float z = i * 4.6f;
      DrawCylinder({s * 35, 0, z}, .7, .69, 8.6, 8, stone[1]);
      DrawCylinder({s * 35, 7.6f, z}, .83, .85, .5, 8, stone[2]);
      if (i % 2 == 0) {
        DrawCube({s * 34.1f, 5.2f, z}, .18f, 4.6f, 2.68f, gold);
        DrawCube({s * 33.96f, 5.26f, z}, .18f, 4.52f, 2.52f, color(id));
        DrawBillboard({{0, 5.2f, z},
                       {s * 34, 5.2f, z},
                       {0, 1, 0},
                       45,
                       CAMERA_PERSPECTIVE},
                      crest[id], {s * 33.7f, 5.25f, z}, 2.35f, WHITE);
      } else {
        DrawCylinder({s * 33.6f, 3.65f, z}, .31f, .65f, .66f, 7,
                     {79, 42, 24, 255});
        for (int j = 0; j < 6; j++) {
          float angle = j * 1.05f + now;
          DrawCylinder(
              {s * 33.6f + .3f * cosf(angle), 4.28f, z + .3f * sinf(angle)},
              .35, .015, 1.25f + .5f * sinf(now * 9 + 2 * j + i), 6,
              j % 2 ? ORANGE : YELLOW);
          DrawSphereEx({s * 33.6f + .32f * cosf(angle),
                        4.7f + fmodf(now * 2 + j * .415f, 2.3f),
                        z + .47f * sinf(angle)},
                       .048, 3, 4, gold);
        }
      }
    }
    for (int j = 0; j < 4; j++) {
      float x = s * (30.95f + j * .87f);
      DrawCube({x, j * .45f, 0}, .92, 1.25, 30, {74, 43, 30, 255});
      for (int k = -18; k <= 18; k++) {
        float beat = now * (3 + (k + 18) % 3) + k * 7 + j * 23;
        float y = 1.05f + j * .47f + .09f * sinf(beat),
              z = k * .795f + .17f * (j % 2);
        Color cloth =
            (k + j) % 3 ? color(id, (k + j + 20) % 2) : stone[(k + j + 20) % 4];
        DrawCylinder({x, y - .44f, z}, .31f, .36f, .79f, 7, cloth);
        DrawSphereEx({x, y + .54f, z}, .264, 4, 7, {204, 143, 98, 255});
        DrawCylinder({x, y + .65f, z}, .281, .155, .21, 7,
                     k % 3 ? navy : cloth);
        for (int h : {-1, 1}) {
          Vector3 end{x - s * .23f, y + .4f + .53f * sinf(beat + h * .28f),
                      z + .39f * h};
          DrawCylinderEx({x, y + .14f, z + .22f * h}, end, .114, .09, 4, cloth);
          DrawSphereEx(end, .105f, 3, 4, {231, 170, 125, 255});
        }
      }
    }
  }
  void arena(int id) {
    DrawModel(hall[id], {}, 1, WHITE);
    rink.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = crest[id];
    DrawModel(rink, {0, -.03f, 0}, 1, WHITE);
    Color red = {192, 69, 80, 255}, blue = {54, 110, 173, 255};
    for (int i : {-26, -10, 0, 10, 26})
      DrawCube({float(i), 0, 0}, .16, .02, 28, abs(i) == 10 ? blue : red);
    ring({}, 4, blue);
    for (float s : {1.f, -1.f}) {
      galleries(id, s);
      for (int side : {-1, 1}) {
        DrawCube({s * 28.6f, -.33f, side * 15.f}, 6, .5, 12, {68, 49, 48, 255});
        for (int j = 0; j < 4; j++) {
          float x = s * (26.25f + j * 1.15f), z = side * (15.5f - j * .5f);
          DrawCylinder({x, 0, z}, .51, .36, 1.8, 8, {84, 53, 40, 255});
          DrawCylinder({x, 1.8f, z}, .42, .53, .29, 7, gold);
          DrawCylinder({x, 2.05f, z}, .34, .02,
                       1.1f + .34f * sinf(GetTime() * 11 + j), 6, ORANGE);
          DrawCylinder({x, 2.08f, z}, .225, .015,
                       1.f + .23f * sinf(GetTime() * 13 + j), 7, YELLOW);
        }
      }
      for (int k = -2; k <= 2; k++) {
        float z = k * 3.5f;
        DrawCube({s * 29.79f, .64f, z}, .075, 1, 2.54, color(id));
        DrawBillboard({{0, .64f, z},
                       {s * 30, .64f, z},
                       {0, 1, 0},
                       45,
                       CAMERA_PERSPECTIVE},
                      crest[id], {s * 29.72f, .66f, z}, .94f, WHITE);
      }
      for (float z : {7.f, -7.f}) {
        for (float left : {-1.f, 1.f})
          for (float top : {-1.f, 1.f}) {
            DrawCube({18 * s + left * .57f, .026f, z + top * .98f}, .82, .017,
                     .08, red);
            DrawCube({18 * s + left * .96f, .026f, z + top * .72f}, .08, .017,
                     .6, red);
          }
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
      for (int i = -9; i < 9; i++) {
        DrawCube({s * 30, .6f, i + .5f}, .35, 1.2, 1, snow);
        DrawCube({s * 30, 1.22f, i + .5f}, .42, .11, 1, {117, 65, 36, 255});
        DrawCube({s * 29.82f, .1f, i + .5f}, .1, .2, 1, gold);
      }
      for (float h : {-1.f, 1.f})
        for (int i = 0; i < 16; i++) {
          float a = i * PI / 32;
          rlPushMatrix();
          rlTranslatef(s * (25 + 5 * cosf(a)), 0, h * (9 + 5 * sinf(a)));
          rlRotatef(-s * h * a * RAD2DEG, 0, 1, 0);
          DrawCube({0, .6f, 0}, .35, 1.2, .57, snow);
          DrawCube({0, 1.22f, 0}, .42, .11, .59, {117, 65, 36, 255});
          DrawCube({-s * .18f, .1f, 0}, .1, .2, .57, gold);
          rlPopMatrix();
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
          DrawCylinder({i * .74f, y - .42f, s * (15.7f + j)}, .29, .35, .84, 7,
                       (i + j) % 3 ? color(id, j % 2) : navy);
          DrawCylinder({i * .74f, y + .65f, s * (15.7f + j)}, .24, .14, .18, 7,
                       i % 3 ? navy : color(id));
          DrawSphereEx({i * .74f, y + .55f, s * (15.7f + j)}, .245, 4, 5,
                       {210, 155, 110, 255});
        }
      }
    }
  }
};
