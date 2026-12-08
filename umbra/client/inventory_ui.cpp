#include "client/inventory_ui.h"

#include "render/palette.h"

namespace {

uint32_t itemColor(uint16_t id) {
    using namespace palette;
    static const uint32_t kColors[] = {kAmber, kAqua, kLime, kWine, kAzure, kViolet, kSand};
    return kColors[(id - 1) % (sizeof(kColors) / sizeof(kColors[0]))];
}

}  // namespace

void drawInventory(HudRenderer& hud, const Inventory& inv, int screenW, int screenH,
                   float mouseX, float mouseY) {
    using namespace palette;

    const float sw = static_cast<float>(screenW), sh = static_cast<float>(screenH);
    const float s = sh / 720.0f;  // UI scales with window height
    const float slot = 56.0f * s, gap = 6.0f * s, pad = 18.0f * s, header = 26.0f * s;
    const float line = 2.0f * s;

    const int cols = inv.columns();
    const int rows = Inventory::kRows;
    const float gridW = cols * slot + (cols - 1) * gap;
    const float gridH = rows * slot + (rows - 1) * gap;
    const float panelW = gridW + 2.0f * pad;
    const float panelH = gridH + header + 2.0f * pad;
    const float px = (sw - panelW) * 0.5f;
    const float py = (sh - panelH) * 0.5f;

    // Dim the world, then the panel with a violet border.
    hud.rect(0.0f, 0.0f, sw, sh, rgba(kVoid, 0x99));
    hud.rect(px - line, py - line, panelW + 2.0f * line, panelH + 2.0f * line, rgba(kViolet));
    hud.rect(px, py, panelW, panelH, rgba(kNight, 0xF5));

    // Upgrade tiers: amber = unlocked, pine = still locked.
    const float pip = 10.0f * s, pipGap = 6.0f * s;
    const float pipY = py + pad + (header - pip) * 0.5f - 4.0f * s;
    for (int t = 0; t < Inventory::kTierCount; ++t) {
        hud.rect(px + pad + t * (pip + pipGap), pipY, pip, pip, rgba(t <= inv.tier() ? kAmber : kPine));
    }

    // Slots.
    const float gx = px + pad;
    const float gy = py + pad + header;
    const int cap = inv.capacity();
    for (int i = 0; i < cap; ++i) {
        const float x = gx + (i % cols) * (slot + gap);
        const float y = gy + (i / cols) * (slot + gap);
        const bool hover = mouseX >= x && mouseX < x + slot && mouseY >= y && mouseY < y + slot;

        hud.rect(x, y, slot, slot, rgba(hover ? kAqua : kPine));
        hud.rect(x + line, y + line, slot - 2.0f * line, slot - 2.0f * line, rgba(kVoid));

        const ItemStack& st = inv.slot(i);
        if (!st.empty()) {
            const float m = 8.0f * s;
            hud.rect(x + m, y + m, slot - 2.0f * m, slot - 2.0f * m - 8.0f * s, rgba(itemColor(st.id)));
            const float frac = static_cast<float>(st.count) / static_cast<float>(Inventory::kMaxStack);
            hud.rect(x + m, y + slot - m - 4.0f * s, (slot - 2.0f * m) * frac, 4.0f * s, rgba(kMist));
        }
    }
}
