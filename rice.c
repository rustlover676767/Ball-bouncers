#include "raylib.h"
#include "raymath.h"
//change the numbers for crazier effects!!!
#define SAND_DENSITY 40
#define MAX_SAND 2500
#define GRAVITY 0.2
#define FRICTION 0.97
#define MOUSE_RADIUS 50
#define MOUSE_FORCE 5.5

typedef struct {
    Vector2 pos;
    Vector2 vel;
    Color color;
} SandParticle;

typedef struct {
    Vector2 pos;
    Vector2 vel;
    int size;
    Color color;
} HeavyBlock;

SandParticle particles[MAX_SAND];
HeavyBlock blocks[8];
int screen_w = 1280;
int screen_h = 720;
int mouse_radius = MOUSE_RADIUS;
float mouse_force = MOUSE_FORCE;

void InitSand() {
    for (int i = 0; i < MAX_SAND; i++) {
        particles[i].pos = (Vector2){
            (float)(GetRandomValue(screen_w / 4, screen_w * 3 / 4)),
            (float)(GetRandomValue(screen_h / 3, screen_h - 20))
        };
        particles[i].vel = (Vector2){0, 0};
        particles[i].color = Fade(GOLD, 0.3f + GetRandomValue(50, 128) / 255.0f);
    }
    
    // Initialize heavy blocks
    int block_sizes[] = {12, 10, 14, 8, 16, 10, 12, 14};
    Color block_colors[] = {
        RED, BLUE, GREEN, ORANGE, PURPLE, YELLOW, MAROON, DARKGRAY
    };
    
    for (int i = 0; i < 8; i++) {
        blocks[i].pos = (Vector2){
            (float)(GetRandomValue(20, screen_w - 20)),
            (float)(GetRandomValue(50, 150))
        };
        blocks[i].vel = (Vector2){(float)GetRandomValue(-5, 5) * 0.3f, 0};
        blocks[i].size = block_sizes[i];
        blocks[i].color = block_colors[i];
    }
}

void UpdateSand(int mouse_x, int mouse_y, bool mouse_pressed) {
    for (int i = 0; i < MAX_SAND; i++) {
        // Mouse interaction
        float dx = particles[i].pos.x - mouse_x;
        float dy = particles[i].pos.y - mouse_y;
        float dist = Vector2Distance((Vector2){mouse_x, mouse_y}, particles[i].pos);
        
        if (mouse_pressed && dist < mouse_radius) {
            float force = (1 - dist / mouse_radius) * mouse_force;
            particles[i].vel.x += dx * force * 0.04;
            particles[i].vel.y += dy * force * 0.04 - force * 0.7;
        }
        
        // Physics
        particles[i].vel.x *= FRICTION;
        particles[i].vel.y *= FRICTION;
        particles[i].vel.y += GRAVITY * 0.4;
        
        particles[i].pos.x += particles[i].vel.x;
        particles[i].pos.y += particles[i].vel.y;
        
        // Boundaries
        if (particles[i].pos.x < 2) {
            particles[i].pos.x = 2;
            particles[i].vel.x *= -0.5;
        }
        if (particles[i].pos.x > screen_w - 2) {
            particles[i].pos.x = screen_w - 2;
            particles[i].vel.x *= -0.5;
        }
        if (particles[i].pos.y > screen_h - 2) {
            particles[i].pos.y = screen_h - 2;
            particles[i].vel.y *= -0.3;
            particles[i].vel.x *= 0.9;
            // Reset if settled
            if (fabs(particles[i].vel.y) < 0.1) {
                particles[i].pos.y = GetRandomValue(20, screen_h / 3);
                particles[i].pos.x = (float)GetRandomValue(2, screen_w - 2);
                particles[i].vel = (Vector2){0, 0};
            }
        }
    }
}

void UpdateBlocks(int mouse_x, int mouse_y, bool mouse_pressed) {
    for (int i = 0; i < 8; i++) {
        // Mouse interaction (weaker effect)
        float dx = blocks[i].pos.x - mouse_x;
        float dy = blocks[i].pos.y - mouse_y;
        float dist = Vector2Distance((Vector2){mouse_x, mouse_y}, blocks[i].pos);
        
        if (mouse_pressed && dist < mouse_radius * 1.5) {
            float force = (1 - dist / (mouse_radius * 1.5)) * (mouse_force * 0.5);
            blocks[i].vel.x += dx * force * 0.015;
            blocks[i].vel.y += dy * force * 0.015 - force * 0.3;
        }
        
        // Heavier physics
        blocks[i].vel.x *= 0.95;
        blocks[i].vel.y *= 0.95;
        blocks[i].vel.y += GRAVITY * 0.5;
        
        blocks[i].pos.x += blocks[i].vel.x;
        blocks[i].pos.y += blocks[i].vel.y;
        
        // Wall collisions - scatter everywhere!
        if (blocks[i].pos.x - blocks[i].size/2 < 0) {
            blocks[i].pos.x = blocks[i].size/2;
            blocks[i].vel.x *= -1.2;
            // Scatter particles!
            for (int p = 0; p < MAX_SAND; p++) {
                particles[p].vel.x += blocks[i].vel.x * 0.8;
                particles[p].vel.y -= blocks[i].vel.y * 0.5;
            }
        }
        if (blocks[i].pos.x + blocks[i].size/2 > screen_w) {
            blocks[i].pos.x = screen_w - blocks[i].size/2;
            blocks[i].vel.x *= -1.2;
            // Scatter particles!
            for (int p = 0; p < MAX_SAND; p++) {
                particles[p].vel.x += blocks[i].vel.x * 0.8;
                particles[p].vel.y -= blocks[i].vel.y * 0.5;
            }
        }
        if (blocks[i].pos.y + blocks[i].size/2 > screen_h) {
            blocks[i].pos.y = screen_h - blocks[i].size/2;
            blocks[i].vel.y *= -0.8;
            blocks[i].vel.x *= 0.9;
        }
        
        // Keep blocks in bounds
        blocks[i].pos.x = Clamp(blocks[i].pos.x, blocks[i].size/2, screen_w - blocks[i].size/2);
        blocks[i].pos.y = Clamp(blocks[i].pos.y, blocks[i].size/2, screen_h - blocks[i].size/2);
    }
}

int main(void) {
    InitWindow(screen_w, screen_h, "Sand Particle Simulation");
    SetTargetFPS(60);
    
    InitSand();
    SetMouseCursor(MOUSE_CURSOR_ARROW);
    
    while (!WindowShouldClose()) {
        int mouse_x = GetMouseX();
        int mouse_y = GetMouseY();
        bool mouse_pressed = IsMouseButtonDown(MOUSE_LEFT_BUTTON);
        
        // keybinds
        if (IsKeyPressed(KEY_R)) InitSand();
        if (IsKeyDown(KEY_LEFT_SHIFT)) mouse_radius += GetFrameTime() * 20;
        if (IsKeyDown(KEY_LEFT_CONTROL)) mouse_radius -= GetFrameTime() * 20;
        mouse_radius = Clamp(mouse_radius, 5, 50);
        
        UpdateSand(mouse_x, mouse_y, mouse_pressed);
        UpdateBlocks(mouse_x, mouse_y, mouse_pressed);
        
        BeginDrawing();
        ClearBackground(BLACK);
        
        // Draw blocks
        for (int i = 0; i < 8; i++) {
            DrawRectangleRec((Rectangle){
                blocks[i].pos.x - blocks[i].size/2,
                blocks[i].pos.y - blocks[i].size/2,
                blocks[i].size, blocks[i].size
            }, blocks[i].color);
            DrawRectangleLines((int)(blocks[i].pos.x - blocks[i].size/2), 
                              (int)(blocks[i].pos.y - blocks[i].size/2),
                              blocks[i].size, blocks[i].size, WHITE);
        }
        
        // Draw sand
        for (int i = 0; i < MAX_SAND; i++) {
            DrawCircleV(particles[i].pos, 2, particles[i].color);
        }
        
        // Draw mouse influence area
        DrawCircle(mouse_x, mouse_y, mouse_radius, Fade(MAROON, 0.15f));
        DrawCircleLines(mouse_x, mouse_y, mouse_radius, Fade(MAROON, 0.3f));
        
        // UI
        DrawText("Click & drag to scatter!", 10, 10, 20, WHITE);
        DrawText(TextFormat("Particles: %d", MAX_SAND), 10, 35, 16, GRAY);
        DrawText(TextFormat("Radius: %d", (int)mouse_radius), 10, 55, 16, GRAY);
        DrawText("R: Reset | SHIFT: Grow | CTRL: Shrink", 10, screen_h - 30, 16, GRAY);
        
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}
