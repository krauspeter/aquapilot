#include "Settings.h"

#include "Moisture.h"

namespace aquapilot::settings {

ZoneSettings sanitize(const ZoneSettings& in) {
  ZoneSettings z = in;
  z.thresholdPct = clamp<uint8_t>(z.thresholdPct, 5, 90);
  z.hysteresisPct = clamp<uint8_t>(z.hysteresisPct, 1, 30);
  z.dailyBudgetMl = clamp<uint16_t>(z.dailyBudgetMl, limits::kMinPortionMl, limits::kMaxDailyMl);
  z.portionMl = clamp<uint16_t>(z.portionMl, limits::kMinPortionMl, z.dailyBudgetMl);
  z.soakMin = clamp<uint16_t>(z.soakMin, limits::kMinPauseMs / 60000, 24 * 60);
  z.flowCentiMlPerS = clamp<uint16_t>(z.flowCentiMlPerS, limits::kMinFlowCentiMlPerS,
                                      limits::kMaxFlowCentiMlPerS);
  if (!moisture::validCalibration(z.rawDry, z.rawWet)) {
    const ZoneSettings defaults;
    z.rawDry = defaults.rawDry;
    z.rawWet = defaults.rawWet;
  }
  return z;
}

DeviceSettings sanitize(const DeviceSettings& in) {
  DeviceSettings s = in;
  s.quietStartHour = clamp<uint8_t>(s.quietStartHour, 0, 23);
  s.quietEndHour = clamp<uint8_t>(s.quietEndHour, 0, 23);
  for (auto& z : s.zones) z = sanitize(z);
  return s;
}

uint32_t crc32(const uint8_t* data, size_t len) {
  uint32_t crc = 0xFFFFFFFFu;
  for (size_t i = 0; i < len; ++i) {
    crc ^= data[i];
    for (int b = 0; b < 8; ++b) crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
  }
  return ~crc;
}

namespace {

class Writer {
 public:
  Writer(uint8_t* out, size_t len) : out_(out), len_(len) {}
  void u8(uint8_t v) {
    if (pos_ < len_) out_[pos_] = v;
    ++pos_;
  }
  void u16(uint16_t v) {
    u8(static_cast<uint8_t>(v));
    u8(static_cast<uint8_t>(v >> 8));
  }
  void u32(uint32_t v) {
    u16(static_cast<uint16_t>(v));
    u16(static_cast<uint16_t>(v >> 16));
  }
  size_t pos() const { return pos_; }

 private:
  uint8_t* out_;
  size_t len_;
  size_t pos_ = 0;
};

class Reader {
 public:
  explicit Reader(const uint8_t* in) : in_(in) {}
  uint8_t u8() { return in_[pos_++]; }
  uint16_t u16() {
    const uint16_t lo = u8();
    return static_cast<uint16_t>(lo | (static_cast<uint16_t>(u8()) << 8));
  }
  uint32_t u32() {
    const uint32_t lo = u16();
    return lo | (static_cast<uint32_t>(u16()) << 16);
  }

 private:
  const uint8_t* in_;
  size_t pos_ = 0;
};

}  // namespace

size_t encode(const DeviceSettings& s, uint8_t* out, size_t len) {
  if (len < kStoredSize) return 0;
  Writer w(out, len);
  w.u32(kMagic);
  w.u16(kFormatVersion);
  w.u8(s.quietStartHour);
  w.u8(s.quietEndHour);
  w.u16(0);  // reserviert
  for (const auto& z : s.zones) {
    w.u8(z.thresholdPct);
    w.u8(z.hysteresisPct);
    w.u16(z.portionMl);
    w.u16(z.soakMin);
    w.u16(z.dailyBudgetMl);
    w.u8(static_cast<uint8_t>((z.autoEnabled ? 1 : 0) | (z.fallbackEnabled ? 2 : 0)));
    w.u8(0);  // reserviert
    w.u16(z.rawDry);
    w.u16(z.rawWet);
    w.u16(z.flowCentiMlPerS);
  }
  w.u32(crc32(out, w.pos()));
  return w.pos();
}

bool decode(const uint8_t* in, size_t len, DeviceSettings& out) {
  if (len < kStoredSize) return false;
  if (crc32(in, kStoredSize - 4) != Reader(in + kStoredSize - 4).u32()) return false;
  Reader r(in);
  if (r.u32() != kMagic || r.u16() != kFormatVersion) return false;
  DeviceSettings s;
  s.quietStartHour = r.u8();
  s.quietEndHour = r.u8();
  r.u16();
  for (auto& z : s.zones) {
    z.thresholdPct = r.u8();
    z.hysteresisPct = r.u8();
    z.portionMl = r.u16();
    z.soakMin = r.u16();
    z.dailyBudgetMl = r.u16();
    const uint8_t flags = r.u8();
    z.autoEnabled = (flags & 1) != 0;
    z.fallbackEnabled = (flags & 2) != 0;
    r.u8();
    z.rawDry = r.u16();
    z.rawWet = r.u16();
    z.flowCentiMlPerS = r.u16();
  }
  out = sanitize(s);
  return true;
}

}  // namespace aquapilot::settings
