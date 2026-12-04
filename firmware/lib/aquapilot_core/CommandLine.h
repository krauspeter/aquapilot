#pragma once
// Serielle Befehle als Fallback ohne Home Assistant (F-30). Zonen werden 1-basiert eingegeben.
//
//   help                         Befehle anzeigen
//   status                       Zustand aller Zonen
//   water <z> [ml]               eine Portion gießen (Grenzen gelten)
//   flush <z>                    spülen bis zur Laufzeitgrenze
//   stop                         laufende Pumpe stoppen
//   cal <z> dry|wet              Feuchtesensor kalibrieren (UC-05)
//   flow <z> run                 Pumpe 10 s in einen Messbecher laufen lassen (UC-06)
//   flow <z> <ml>                gemessene Menge eingeben -> Förderrate
//   set <z> <key> <wert>         key: threshold|hysteresis|portion|soak|budget|auto|fallback
//   quiet <start> <ende>         Gießsperre in Stunden, z. B. quiet 22 7 (gleich = aus)
//   ack                          Leck quittieren

#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace aquapilot::cli {

enum class Cmd : uint8_t {
  Invalid,
  Help,
  Status,
  Water,
  Flush,
  Stop,
  CalDry,
  CalWet,
  FlowRun,
  FlowSet,
  Set,
  Quiet,
  Ack,
};

enum class Key : uint8_t { None, Threshold, Hysteresis, Portion, Soak, Budget, Auto, Fallback };

struct Parsed {
  Cmd cmd = Cmd::Invalid;
  uint8_t zone = 0;  // 0-basiert
  Key key = Key::None;
  long a = 0;
  long b = 0;
};

namespace detail {

inline bool number(const char* s, long& out) {
  if (s == nullptr || *s == '\0') return false;
  char* end = nullptr;
  out = strtol(s, &end, 10);
  return end != nullptr && *end == '\0';
}

inline Key key(const char* s) {
  if (s == nullptr) return Key::None;
  if (strcmp(s, "threshold") == 0) return Key::Threshold;
  if (strcmp(s, "hysteresis") == 0) return Key::Hysteresis;
  if (strcmp(s, "portion") == 0) return Key::Portion;
  if (strcmp(s, "soak") == 0) return Key::Soak;
  if (strcmp(s, "budget") == 0) return Key::Budget;
  if (strcmp(s, "auto") == 0) return Key::Auto;
  if (strcmp(s, "fallback") == 0) return Key::Fallback;
  return Key::None;
}

}  // namespace detail

// Zerlegt eine Zeile (max. 63 Zeichen). zoneCount begrenzt die gültigen Zonen.
inline Parsed parse(const char* line, uint8_t zoneCount) {
  char buf[64];
  strncpy(buf, line, sizeof buf - 1);
  buf[sizeof buf - 1] = '\0';
  const char* tok[5] = {};
  int n = 0;
  for (char* p = strtok(buf, " \t\r\n"); p != nullptr && n < 5; p = strtok(nullptr, " \t\r\n")) {
    tok[n++] = p;
  }
  Parsed r;
  if (n == 0) return r;
  const char* c = tok[0];

  auto zone = [&](const char* s) {
    long z = 0;
    if (!detail::number(s, z) || z < 1 || z > zoneCount) return false;
    r.zone = static_cast<uint8_t>(z - 1);
    return true;
  };

  if (strcmp(c, "help") == 0 && n == 1) {
    r.cmd = Cmd::Help;
  } else if (strcmp(c, "status") == 0 && n == 1) {
    r.cmd = Cmd::Status;
  } else if (strcmp(c, "stop") == 0 && n == 1) {
    r.cmd = Cmd::Stop;
  } else if (strcmp(c, "ack") == 0 && n == 1) {
    r.cmd = Cmd::Ack;
  } else if (strcmp(c, "water") == 0 && (n == 2 || n == 3) && zone(tok[1])) {
    if (n == 3 && (!detail::number(tok[2], r.a) || r.a <= 0)) return Parsed{};
    r.cmd = Cmd::Water;
  } else if (strcmp(c, "flush") == 0 && n == 2 && zone(tok[1])) {
    r.cmd = Cmd::Flush;
  } else if (strcmp(c, "cal") == 0 && n == 3 && zone(tok[1])) {
    if (strcmp(tok[2], "dry") == 0) r.cmd = Cmd::CalDry;
    if (strcmp(tok[2], "wet") == 0) r.cmd = Cmd::CalWet;
  } else if (strcmp(c, "flow") == 0 && n == 3 && zone(tok[1])) {
    if (strcmp(tok[2], "run") == 0) {
      r.cmd = Cmd::FlowRun;
    } else if (detail::number(tok[2], r.a) && r.a > 0) {
      r.cmd = Cmd::FlowSet;
    }
  } else if (strcmp(c, "set") == 0 && n == 4 && zone(tok[1])) {
    r.key = detail::key(tok[2]);
    if (r.key != Key::None && detail::number(tok[3], r.a)) r.cmd = Cmd::Set;
  } else if (strcmp(c, "quiet") == 0 && n == 3) {
    if (detail::number(tok[1], r.a) && detail::number(tok[2], r.b) && r.a >= 0 && r.a <= 23 &&
        r.b >= 0 && r.b <= 23) {
      r.cmd = Cmd::Quiet;
    }
  }
  return r;
}

}  // namespace aquapilot::cli
