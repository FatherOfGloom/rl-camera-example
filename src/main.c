#include <stdio.h>
#include <raylib.h>
#include <raymath.h>

#define WINDOW_DEFAULT_W 640
#define WINDOW_DEFAULT_H 360

typedef Vector2 V2;

#define v2(x_, y_) ((V2){.x = (x_), .y = (y_)})
#define v2_m(v2_1, v2_2) (v2((v2_1).x * (v2_2).x, (v2_1).y * (v2_2).y))
#define v2_a(v2_1, v2_2) (v2((v2_1).x + (v2_2).x, (v2_1).y + (v2_2).y))
#define v2_s(v2_1, v2_2) (v2((v2_1).x - (v2_2).x, (v2_1).y - (v2_2).y))

#define v2_mval(v2_1, val) __extension__({__typeof__ _val = (val); v2((v2_1).x * _val, (v2_1).y * _val);})
#define v2_aval(v2_1, val) __extension__({__typeof__ _val = (val); v2((v2_1).x + _val, (v2_1).y + _val);})
#define v2_sval(v2_1, val) __extension__({__typeof__ _val = (val); v2((v2_1).x - _val, (v2_1).y - _val);})

typedef Rectangle Rect;

#define rect(x_, y_, w_, h_) ((Rect){.x = (x_), .y = (y_), .width = (w_), .height = (h_)})

#define TILEMAP_W 50
#define TILEMAP_H 50
#define TILEMAP_INIT_CAP (TILEMAP_W * TILEMAP_H)

typedef struct Tilemap {
    Texture2D texture;
    int tile_wh;
    int map_width;
    int map_height;
    int tiles[TILEMAP_INIT_CAP];
} Tilemap;

Tilemap tile_map = {0};

void tile_map_init(void) {
    tile_map.tile_wh = 32;
    tile_map.map_width = TILEMAP_W;
    tile_map.map_height = TILEMAP_H; 
    tile_map.texture = LoadTexture("../assets/textures/tiles_grass.png");

    for (int i = 0; i < TILEMAP_INIT_CAP; ++i) {
        int val = (int)GetRandomValue(0, 9);
        tile_map.tiles[i] = val > 4 ? 0 : val;
    }
}

void tile_map_draw(Tilemap* m) {
    for (int y = 0; y < m->map_height; ++y) {
        for (int x = 0; x < m->map_width; ++x) {
            int tile = m->tiles[y * m->map_width + x];

            Rect r = {
                .x = tile * m->tile_wh,
                .y = 0,
                .width = m->tile_wh,
                .height = m->tile_wh,
            };

            DrawTextureRec(m->texture, r, (V2){.x = x * m->tile_wh, .y = y * m->tile_wh}, WHITE);
        }
    }
}

typedef struct Player {
    Texture2D texture_atlas;
    Rectangle draw_rect;
    V2 pos;
    float speed;
} Player;

Player player_new(void) {
    Player p = {0};
    p.texture_atlas = LoadTexture("../assets/textures/mister.png");
    p.speed = 50.0f;
    p.pos = v2(WINDOW_DEFAULT_W / 2.0f, WINDOW_DEFAULT_H / 2.0f);
    p.draw_rect = rect(0.0f, 0.0f, 64.0f, 64.0f);
    return p;
}

void player_update(Player* p) {
    V2 dir = {0};
    float dt = GetFrameTime();
        
    if (IsKeyDown(KEY_W)) { dir.y -= 1; }
    if (IsKeyDown(KEY_A)) { dir.x -= 1; }
    if (IsKeyDown(KEY_S)) { dir.y += 1; }
    if (IsKeyDown(KEY_D)) { dir.x += 1; }

    if (Vector2Length(dir) > 0.0f) {
        dir = Vector2Normalize(dir);
    }

    if (!Vector2Equals(dir, Vector2Zero())) {
        p->pos.x += dir.x * p->speed * dt; 
        p->pos.y += dir.y * p->speed * dt; 
    }
}

void player_draw(Player* p) {
    DrawTextureRec(p->texture_atlas, p->draw_rect, p->pos, WHITE);
}

Player p = {0};
Camera2D camera = {0};
RenderTexture2D render_target = {0};

void update(void) {
    player_update(&p);
    camera.target.x = p.pos.x + p.draw_rect.width * 0.5f;
    camera.target.y = p.pos.y + p.draw_rect.height * 0.5f;
}

void draw(void) {
    BeginTextureMode(render_target);
    ClearBackground(BLACK);
    BeginMode2D(camera);
    tile_map_draw(&tile_map);
    player_draw(&p);
    DrawText("LOL", WINDOW_DEFAULT_W / 2 - 20, WINDOW_DEFAULT_H / 2 - 30, 20, WHITE);
    EndMode2D();
    EndTextureMode();

    float scale = fmin((float)GetScreenWidth() / WINDOW_DEFAULT_W, (float)GetScreenHeight() / WINDOW_DEFAULT_H);

    float offset_x = (GetScreenWidth() - WINDOW_DEFAULT_W * scale) * 0.5f;
    float offset_y = (GetScreenHeight() - WINDOW_DEFAULT_H * scale) * 0.5f;

    Rectangle src = {0, 0, (float)WINDOW_DEFAULT_W, -(float)WINDOW_DEFAULT_H};
    Rectangle dst = {offset_x, offset_y, WINDOW_DEFAULT_W * scale, WINDOW_DEFAULT_H * scale};

    BeginDrawing();
    ClearBackground(BLACK);
    DrawTexturePro(render_target.texture, src, dst, v2(0, 0), 0.0f, WHITE);
    DrawText(TextFormat("scale %f window_w %d window_h %d", scale, GetScreenWidth(), GetScreenHeight()), 20, 40, 20, WHITE);
    EndDrawing();
}

Camera2D camera_new(void) {
    Camera2D camera = {0};
    camera.zoom = 1.0f;
    camera.target = p.pos;
    camera.offset = v2(WINDOW_DEFAULT_W * 0.5f, WINDOW_DEFAULT_H * 0.5f);
    return camera;
}

int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WINDOW_DEFAULT_W, WINDOW_DEFAULT_H, "malware");
    SetTargetFPS(60);

    p = player_new();
    camera = camera_new();
    tile_map_init();
    render_target = LoadRenderTexture(WINDOW_DEFAULT_W, WINDOW_DEFAULT_H);
    SetTextureFilter(render_target.texture, TEXTURE_FILTER_POINT);
    
    while (!WindowShouldClose()) {
        update();
        draw();
    }

    UnloadRenderTexture(render_target);
    CloseWindow();

    return 0;
}