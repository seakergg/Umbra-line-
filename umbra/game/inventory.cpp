#include "game/inventory.h"

bool Inventory::upgrade() {
    if (!canUpgrade()) return false;
    ++tier_;
    return true;
}

int Inventory::usedSlots() const {
    int used = 0;
    const int cap = capacity();
    for (int i = 0; i < cap; ++i)
        if (!slots_[static_cast<size_t>(i)].empty()) ++used;
    return used;
}

int Inventory::add(uint16_t id, int count) {
    if (id == 0 || count <= 0) return count > 0 ? count : 0;
    const int cap = capacity();

    // 1) top up existing stacks of the same item
    for (int i = 0; i < cap && count > 0; ++i) {
        ItemStack& s = slots_[static_cast<size_t>(i)];
        if (s.id == id && s.count < kMaxStack) {
            const int room = kMaxStack - s.count;
            const int moved = count < room ? count : room;
            s.count = static_cast<uint16_t>(s.count + moved);
            count -= moved;
        }
    }
    // 2) use empty slots
    for (int i = 0; i < cap && count > 0; ++i) {
        ItemStack& s = slots_[static_cast<size_t>(i)];
        if (s.empty()) {
            const int moved = count < kMaxStack ? count : kMaxStack;
            s.id = id;
            s.count = static_cast<uint16_t>(moved);
            count -= moved;
        }
    }
    return count;
}
