#pragma once
// Ortszeit Europa/Berlin aus UTC-Sekunden (NTP), für das Gießfenster (F-04).
// Sommerzeit: letzter Sonntag im März 01:00 UTC bis letzter Sonntag im Oktober 01:00 UTC.

#include <cstdint>

namespace aquapilot::localtime {

// Tage seit 1970-01-01 -> Jahr, Monat (1-12), Tag (1-31). Algorithmus nach H. Hinnant.
inline void civilFromDays(int64_t z, int& y, unsigned& m, unsigned& d) {
  z += 719468;
  const int64_t era = (z >= 0 ? z : z - 146096) / 146097;
  const unsigned doe = static_cast<unsigned>(z - era * 146097);
  const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  const unsigned mp = (5 * doy + 2) / 153;
  d = doy - (153 * mp + 2) / 5 + 1;
  m = mp < 10 ? mp + 3 : mp - 9;
  y = static_cast<int>(yoe + era * 400) + (m <= 2 ? 1 : 0);
}

inline int64_t daysFromCivil(int y, unsigned m, unsigned d) {
  y -= m <= 2 ? 1 : 0;
  const int64_t era = (y >= 0 ? y : y - 399) / 400;
  const unsigned yoe = static_cast<unsigned>(y - era * 400);
  const unsigned doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
  const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + static_cast<int64_t>(doe) - 719468;
}

// Wochentag 0 = Sonntag
inline unsigned weekday(int64_t days) {
  return static_cast<unsigned>(days >= -4 ? (days + 4) % 7 : (days + 5) % 7 + 6);
}

inline int64_t lastSundayDays(int year, unsigned month) {
  const unsigned lastDay = month == 3 || month == 10 ? 31 : 30;
  const int64_t days = daysFromCivil(year, month, lastDay);
  return days - weekday(days);
}

inline bool isSummerTime(uint32_t utc) {
  const int64_t days = utc / 86400;
  int y;
  unsigned m, d;
  civilFromDays(days, y, m, d);
  const int64_t start = lastSundayDays(y, 3) * 86400 + 3600;
  const int64_t end = lastSundayDays(y, 10) * 86400 + 3600;
  return static_cast<int64_t>(utc) >= start && static_cast<int64_t>(utc) < end;
}

// Stunde 0..23 in Berlin
inline int8_t hourBerlin(uint32_t utc) {
  const uint32_t offset = isSummerTime(utc) ? 7200 : 3600;
  return static_cast<int8_t>(((utc + offset) / 3600) % 24);
}

// Gießsperre von start bis end (Stunden, end exklusiv, über Mitternacht möglich).
// hour < 0 = Uhrzeit unbekannt -> keine Sperre (F-04). start == end -> keine Sperre.
inline bool inQuietHours(int8_t hour, uint8_t start, uint8_t end) {
  if (hour < 0 || start == end) return false;
  const uint8_t h = static_cast<uint8_t>(hour);
  return start < end ? (h >= start && h < end) : (h >= start || h < end);
}

}  // namespace aquapilot::localtime
