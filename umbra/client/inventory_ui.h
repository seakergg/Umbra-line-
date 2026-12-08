#pragma once
#include "game/inventory.h"
#include "render/hud_renderer.h"

// Queues the inventory screen into the HUD batch (call between begin/flush).
// mouseX/mouseY are in the same pixel space as screenW/screenH.
void drawInventory(HudRenderer& hud, const Inventory& inv, int screenW, int screenH,
                   float mouseX, float mouseY);
