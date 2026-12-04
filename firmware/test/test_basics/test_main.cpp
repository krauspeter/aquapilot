// Feuchte-Umrechnung, Ortszeit/Gießfenster, Settings und serielle Befehle
#include <CommandLine.h>
#include <LocalTime.h>
#include <Moisture.h>
#include <Settings.h>
#include <unity.h>

using namespace aquapilot;

void setUp() {}
void tearDown() {}

// ------------------------------------------------------------------ Moisture

void test_percent_mapping_and_clamping() {
  TEST_ASSERT_EQUAL_UINT8(0, moisture::toPercent(520, 520, 260));
  TEST_ASSERT_EQUAL_UINT8(100, moisture::toPercent(260, 520, 260));
  TEST_ASSERT_EQUAL_UINT8(50, moisture::toPercent(390, 520, 260));
  TEST_ASSERT_EQUAL_UINT8(0, moisture::toPercent(700, 520, 260));
  TEST_ASSERT_EQUAL_UINT8(100, moisture::toPercent(100, 520, 260));
  TEST_ASSERT_EQUAL_UINT8(0, moisture::toPercent(300, 260, 520));  // verdrehte Kalibrierung
}

void test_plausibility() {
  TEST_ASSERT_FALSE(moisture::plausible(0));
  TEST_ASSERT_FALSE(moisture::plausible(1023));
  TEST_ASSERT_TRUE(moisture::plausible(400));
  TEST_ASSERT_TRUE(moisture::validCalibration(520, 260));
  TEST_ASSERT_FALSE(moisture::validCalibration(300, 280));
  TEST_ASSERT_FALSE(moisture::validCalibration(260, 520));
}

// ------------------------------------------------------------------ LocalTime

void test_hour_berlin_winter_and_summer() {
  // 2026-01-15 12:00:00 UTC -> 13 Uhr MEZ
  TEST_ASSERT_EQUAL_INT8(13, localtime::hourBerlin(1768478400));
  // 2026-07-15 12:00:00 UTC -> 14 Uhr MESZ
  TEST_ASSERT_EQUAL_INT8(14, localtime::hourBerlin(1784116800));
}

void test_dst_switch_2026() {
  // Umstellung 29.03.2026 01:00 UTC
  TEST_ASSERT_FALSE(localtime::isSummerTime(1774745999));
  TEST_ASSERT_TRUE(localtime::isSummerTime(1774746000));
  // Rückstellung 25.10.2026 01:00 UTC
  TEST_ASSERT_TRUE(localtime::isSummerTime(1792889999));
  TEST_ASSERT_FALSE(localtime::isSummerTime(1792890000));
}

void test_quiet_hours_over_midnight() {
  TEST_ASSERT_TRUE(localtime::inQuietHours(23, 22, 7));
  TEST_ASSERT_TRUE(localtime::inQuietHours(3, 22, 7));
  TEST_ASSERT_FALSE(localtime::inQuietHours(7, 22, 7));
  TEST_ASSERT_FALSE(localtime::inQuietHours(12, 22, 7));
  TEST_ASSERT_TRUE(localtime::inQuietHours(12, 11, 14));
  TEST_ASSERT_FALSE(localtime::inQuietHours(-1, 22, 7));  // Uhrzeit unbekannt
  TEST_ASSERT_FALSE(localtime::inQuietHours(3, 5, 5));    // Sperre aus
}

// ------------------------------------------------------------------ Settings

void test_sanitize_clamps_to_limits() {
  ZoneSettings z;
  z.thresholdPct = 200;
  z.portionMl = 2000;
  z.dailyBudgetMl = 9999;
  z.soakMin = 0;
  z.flowCentiMlPerS = 1;
  z.rawDry = 100;
  z.rawWet = 900;
  const ZoneSettings s = settings::sanitize(z);
  TEST_ASSERT_EQUAL_UINT8(90, s.thresholdPct);
  TEST_ASSERT_EQUAL_UINT16(limits::kMaxDailyMl, s.dailyBudgetMl);
  TEST_ASSERT_EQUAL_UINT16(limits::kMaxDailyMl, s.portionMl);
  TEST_ASSERT_EQUAL_UINT16(10, s.soakMin);
  TEST_ASSERT_EQUAL_UINT16(limits::kMinFlowCentiMlPerS, s.flowCentiMlPerS);
  TEST_ASSERT_EQUAL_UINT16(520, s.rawDry);  // ungültige Kalibrierung -> Standard
}

void test_portion_never_above_budget() {
  ZoneSettings z;
  z.dailyBudgetMl = 40;
  z.portionMl = 100;
  TEST_ASSERT_EQUAL_UINT16(40, settings::sanitize(z).portionMl);
}

void test_settings_roundtrip() {
  DeviceSettings s;
  s.quietStartHour = 21;
  s.zones[0].thresholdPct = 42;
  s.zones[0].autoEnabled = false;
  s.zones[0].fallbackEnabled = true;
  s.zones[2].flowCentiMlPerS = 1234;
  uint8_t buf[settings::kStoredSize];
  TEST_ASSERT_EQUAL(settings::kStoredSize, settings::encode(s, buf, sizeof buf));
  DeviceSettings out;
  TEST_ASSERT_TRUE(settings::decode(buf, sizeof buf, out));
  TEST_ASSERT_EQUAL_UINT8(21, out.quietStartHour);
  TEST_ASSERT_EQUAL_UINT8(42, out.zones[0].thresholdPct);
  TEST_ASSERT_FALSE(out.zones[0].autoEnabled);
  TEST_ASSERT_TRUE(out.zones[0].fallbackEnabled);
  TEST_ASSERT_EQUAL_UINT16(1234, out.zones[2].flowCentiMlPerS);
}

void test_settings_corruption_detected() {
  DeviceSettings s;
  uint8_t buf[settings::kStoredSize];
  settings::encode(s, buf, sizeof buf);
  buf[12] ^= 0x01;
  DeviceSettings out;
  TEST_ASSERT_FALSE(settings::decode(buf, sizeof buf, out));
  uint8_t blank[settings::kStoredSize];
  for (auto& b : blank) b = 0xFF;  // leeres EEPROM
  TEST_ASSERT_FALSE(settings::decode(blank, sizeof blank, out));
}

// ------------------------------------------------------------------ CommandLine

void test_cli_parses_valid_commands() {
  cli::Parsed p = cli::parse("water 1 80", 1);
  TEST_ASSERT_EQUAL(cli::Cmd::Water, p.cmd);
  TEST_ASSERT_EQUAL_UINT8(0, p.zone);
  TEST_ASSERT_EQUAL(80, p.a);
  TEST_ASSERT_EQUAL(cli::Cmd::Water, cli::parse("water 1\r\n", 1).cmd);
  TEST_ASSERT_EQUAL(cli::Cmd::CalDry, cli::parse("cal 1 dry", 1).cmd);
  TEST_ASSERT_EQUAL(cli::Cmd::FlowRun, cli::parse("flow 1 run", 1).cmd);
  p = cli::parse("flow 1 185", 1);
  TEST_ASSERT_EQUAL(cli::Cmd::FlowSet, p.cmd);
  TEST_ASSERT_EQUAL(185, p.a);
  p = cli::parse("set 2 threshold 40", 2);
  TEST_ASSERT_EQUAL(cli::Cmd::Set, p.cmd);
  TEST_ASSERT_EQUAL(cli::Key::Threshold, p.key);
  TEST_ASSERT_EQUAL_UINT8(1, p.zone);
  p = cli::parse("quiet 22 7", 1);
  TEST_ASSERT_EQUAL(cli::Cmd::Quiet, p.cmd);
  TEST_ASSERT_EQUAL(7, p.b);
  TEST_ASSERT_EQUAL(cli::Cmd::Status, cli::parse("status", 1).cmd);
  TEST_ASSERT_EQUAL(cli::Cmd::Ack, cli::parse("ack", 1).cmd);
}

void test_cli_rejects_invalid_input() {
  TEST_ASSERT_EQUAL(cli::Cmd::Invalid, cli::parse("", 1).cmd);
  TEST_ASSERT_EQUAL(cli::Cmd::Invalid, cli::parse("water 2", 1).cmd);   // Zone fehlt
  TEST_ASSERT_EQUAL(cli::Cmd::Invalid, cli::parse("water 0", 1).cmd);
  TEST_ASSERT_EQUAL(cli::Cmd::Invalid, cli::parse("water 1 -5", 1).cmd);
  TEST_ASSERT_EQUAL(cli::Cmd::Invalid, cli::parse("water 1 abc", 1).cmd);
  TEST_ASSERT_EQUAL(cli::Cmd::Invalid, cli::parse("cal 1 moist", 1).cmd);
  TEST_ASSERT_EQUAL(cli::Cmd::Invalid, cli::parse("set 1 color 3", 1).cmd);
  TEST_ASSERT_EQUAL(cli::Cmd::Invalid, cli::parse("quiet 25 7", 1).cmd);
  TEST_ASSERT_EQUAL(cli::Cmd::Invalid, cli::parse("pump on", 1).cmd);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_percent_mapping_and_clamping);
  RUN_TEST(test_plausibility);
  RUN_TEST(test_hour_berlin_winter_and_summer);
  RUN_TEST(test_dst_switch_2026);
  RUN_TEST(test_quiet_hours_over_midnight);
  RUN_TEST(test_sanitize_clamps_to_limits);
  RUN_TEST(test_portion_never_above_budget);
  RUN_TEST(test_settings_roundtrip);
  RUN_TEST(test_settings_corruption_detected);
  RUN_TEST(test_cli_parses_valid_commands);
  RUN_TEST(test_cli_rejects_invalid_input);
  return UNITY_END();
}
