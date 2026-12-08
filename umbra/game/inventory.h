#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

struct ItemStack {
    uint16_t id = 0;     // 0 = empty
    uint16_t count = 0;
    bool empty() const { return id == 0 || count == 0; }
};

// Slot-based inventory. Starts with 16 slots and can be upgraded in tiers.
// The UI shows 4 rows, so the grid gets wider with every upgrade.
class Inventory {
public:
    static constexpr int kRows = 4;
    static constexpr int kMaxStack = 64;
    static constexpr int kTierCount = 4;
    static constexpr int kTierCapacity[kTierCount] = {16, 24, 32, 40};
    static constexpr int kMaxSlots = 40;

    int tier() const { return tier_; }
    int capacity() const { return kTierCapacity[tier_]; }
    int columns() const { return capacity() / kRows; }
    bool canUpgrade() const { return tier_ + 1 < kTierCount; }
    bool upgrade();  // returns false when already at the top tier

    const ItemStack& slot(int i) const { return slots_[static_cast<size_t>(i)]; }
    int usedSlots() const;

    // Adds items, filling existing stacks first. Returns how many did NOT fit.
    int add(uint16_t id, int count);

private:
    std::array<ItemStack, kMaxSlots> slots_{};
    int tier_ = 0;
};
