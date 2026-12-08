#pragma once
// The Umbra Line colour palette. Every colour in the game should come from here.
#include <cstdint>

namespace palette {

constexpr uint32_t kAmber  = 0xf0bd16;  // sun, upgrades, highlights
constexpr uint32_t kAqua   = 0x16f0cb;  // selection, friendly glow
constexpr uint32_t kPine   = 0x37615a;  // ground, calm surfaces
constexpr uint32_t kNight  = 0x111354;  // sky, panels
constexpr uint32_t kWine   = 0x851136;  // danger
constexpr uint32_t kLime   = 0x75db53;  // life, plants
constexpr uint32_t kSand   = 0xcfb942;  // dust, scorched side
constexpr uint32_t kAzure  = 0x3075bf;  // water, cold side
constexpr uint32_t kViolet = 0x70468a;  // twilight, borders
constexpr uint32_t kMist   = 0xe3d3ed;  // light text / bars
constexpr uint32_t kVoid   = 0x100417;  // deepest shadow, backgrounds

constexpr float red(uint32_t c)   { return static_cast<float>((c >> 16) & 0xFF) / 255.0f; }
constexpr float green(uint32_t c) { return static_cast<float>((c >> 8) & 0xFF) / 255.0f; }
constexpr float blue(uint32_t c)  { return static_cast<float>(c & 0xFF) / 255.0f; }

// 0xRRGGBB + alpha -> 0xRRGGBBAA
constexpr uint32_t rgba(uint32_t rgb, uint32_t alpha = 0xFF) { return (rgb << 8) | (alpha & 0xFF); }

}  // namespace palette
