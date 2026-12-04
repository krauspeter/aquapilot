// Regelung und Sicherheitsgrenzen (Lastenheft F-03, F-04, F-07, F-08, F-27, N-01..N-05)
#include <unity.h>

#include "../fakes.h"

using namespace aquapilot;
using namespace fakes;

void setUp() {}
void tearDown() {}

void test_pump_off_after_begin() {
  Rig r;
  r.pump[0].on = true;  // z. B. Zustand vor einem Watchdog-Reset
  r.begin();
  TEST_ASSERT_FALSE(r.pump[0].on);
}

void test_boot_lock_blocks_auto_watering_for_30_min() {
  Rig r;
  r.sensor[0].raw = kDry15;
  r.begin();
  r.advance(29 * kMin);
  TEST_ASSERT_EQUAL(0, r.pump[0].starts);
  TEST_ASSERT_EQUAL(Block::BootLock, r.irr.zone(0).lastBlock);
  r.advance(2 * kMin);
  TEST_ASSERT_EQUAL(1, r.pump[0].starts);
}

void test_auto_portion_runs_for_computed_time_then_soaks() {
  Rig r;
  r.begin();
  r.skipBootLock();
  r.sensor[0].raw = kDry15;
  r.advance(kMin);  // nächste Messung erkennt Trockenheit
  TEST_ASSERT_TRUE(r.pump[0].on);
  r.advance(5000);  // 50 ml bei 10 ml/s
  TEST_ASSERT_FALSE(r.pump[0].on);
  TEST_ASSERT_EQUAL(ZoneState::Soaking, r.irr.zone(0).state);
  const Event* w = r.rec.last(EventType::Watered);
  TEST_ASSERT_NOT_NULL(w);
  TEST_ASSERT_UINT16_WITHIN(3, 50, w->ml);
  TEST_ASSERT_EQUAL(Trigger::Auto, w->trigger);
  // während der Einsickerzeit keine neue Portion
  r.advance(29 * kMin);
  TEST_ASSERT_EQUAL(1, r.pump[0].starts);
  r.advance(2 * kMin);
  TEST_ASSERT_EQUAL(2, r.pump[0].starts);
}

void test_hysteresis_keeps_watering_until_target() {
  Rig r;
  r.begin();
  r.skipBootLock();
  r.sensor[0].raw = kDry15;
  r.advance(kMin + 6000);
  TEST_ASSERT_EQUAL(1, r.pump[0].starts);
  r.sensor[0].raw = kMid40;  // über Schwelle 35, aber unter Ziel 45
  r.advance(31 * kMin);
  TEST_ASSERT_EQUAL(2, r.pump[0].starts);
  r.sensor[0].raw = kWet85;
  r.advance(40 * kMin);
  TEST_ASSERT_EQUAL(2, r.pump[0].starts);
  TEST_ASSERT_FALSE(r.irr.zone(0).needsWater);
}

void test_max_runtime_is_30_s_even_for_large_portion() {
  Rig r;
  r.cfg.zones[0].flowCentiMlPerS = limits::kMinFlowCentiMlPerS;  // 0,5 ml/s
  r.cfg.zones[0].portionMl = 300;
  r.begin();
  r.skipBootLock();
  r.sensor[0].raw = kDry15;
  r.advance(kMin);
  TEST_ASSERT_TRUE(r.pump[0].on);
  r.advance(30000);
  TEST_ASSERT_FALSE(r.pump[0].on);
}

void test_daily_budget_stops_auto_watering() {
  Rig r;
  r.cfg.zones[0].dailyBudgetMl = 100;  // zwei Portionen
  r.cfg.zones[0].soakMin = 10;
  r.begin();
  r.skipBootLock();
  r.sensor[0].raw = kDry15;
  r.advance(3 * 60 * kMin);
  TEST_ASSERT_EQUAL(2, r.pump[0].starts);
  TEST_ASSERT_EQUAL(Block::DailyBudget, r.irr.zone(0).lastBlock);
  TEST_ASSERT_EQUAL(1, r.rec.count(EventType::Blocked));  // nur DailyBudget, einmal
  // manuell gibt es auch nichts mehr
  TEST_ASSERT_EQUAL(Block::DailyBudget, r.irr.requestWater(0, 0, Trigger::Manual, r.now));
  // nach 24 h wieder frei
  r.advance(24 * 60 * kMin);
  TEST_ASSERT_TRUE(r.pump[0].starts >= 3);
}

void test_budget_cannot_exceed_hard_limit() {
  Rig r;
  r.cfg.zones[0].dailyBudgetMl = 5000;
  r.begin();
  TEST_ASSERT_EQUAL_UINT16(limits::kMaxDailyMl, r.irr.settings().zones[0].dailyBudgetMl);
}

void test_tank_empty_stops_running_pump_and_blocks() {
  Rig r;
  r.begin();
  TEST_ASSERT_EQUAL(Block::None, r.irr.requestWater(0, 50, Trigger::Manual, r.now));
  TEST_ASSERT_TRUE(r.pump[0].on);
  r.live.value = false;  // Schwimmer offen
  r.advance(250);
  TEST_ASSERT_FALSE(r.pump[0].on);
  TEST_ASSERT_TRUE(r.irr.tankEmpty());
  TEST_ASSERT_EQUAL(Block::TankEmpty, r.rec.last(EventType::Watered)->reason);
  TEST_ASSERT_EQUAL(Block::TankEmpty, r.irr.requestWater(0, 50, Trigger::Manual, r.now));
  r.live.value = true;
  r.advance(250);
  TEST_ASSERT_FALSE(r.irr.tankEmpty());
  TEST_ASSERT_EQUAL(1, r.rec.count(EventType::TankOk));
}

void test_not_aus_blocks_and_is_not_reported_as_tank_empty() {
  Rig r;
  r.begin();
  r.armed.value = false;
  r.live.value = false;
  r.advance(250);
  TEST_ASSERT_TRUE(r.irr.notAus());
  TEST_ASSERT_FALSE(r.irr.tankEmpty());
  TEST_ASSERT_EQUAL(Block::NotArmed, r.irr.requestWater(0, 0, Trigger::Manual, r.now));
}

void test_leak_latches_until_acknowledged_when_dry() {
  Rig r;
  r.begin();
  r.irr.requestWater(0, 50, Trigger::Manual, r.now);
  r.leak.value = true;
  r.live.value = false;  // ab 1c trennt das Leck-Relais die Schiene
  r.advance(250);
  TEST_ASSERT_FALSE(r.pump[0].on);
  TEST_ASSERT_TRUE(r.irr.leakLatched());
  TEST_ASSERT_FALSE(r.irr.tankEmpty());
  r.irr.acknowledgeLeak();  // noch nass -> bleibt
  TEST_ASSERT_TRUE(r.irr.leakLatched());
  r.leak.value = false;
  r.live.value = true;
  r.advance(250);
  TEST_ASSERT_TRUE(r.irr.leakLatched());  // trocken, aber nicht quittiert
  TEST_ASSERT_EQUAL(Block::Leak, r.irr.requestWater(0, 0, Trigger::Manual, r.now));
  r.irr.acknowledgeLeak();
  TEST_ASSERT_FALSE(r.irr.leakLatched());
  TEST_ASSERT_EQUAL(1, r.rec.count(EventType::LeakCleared));
}

void test_sensor_fault_blocks_auto_but_allows_manual() {
  Rig r;
  r.begin();
  r.skipBootLock();
  r.sensor[0].raw = 5;  // Kurzschluss/Kabelbruch
  r.advance(kMin);
  TEST_ASSERT_EQUAL(ZoneState::SensorFault, r.irr.zone(0).state);
  TEST_ASSERT_EQUAL(1, r.rec.count(EventType::SensorFault));
  r.advance(60 * kMin);
  TEST_ASSERT_EQUAL(0, r.pump[0].starts);
  TEST_ASSERT_EQUAL(Block::None, r.irr.requestWater(0, 20, Trigger::Manual, r.now));
  r.advance(5000);
  r.sensor[0].raw = kWet85;
  r.advance(kMin);
  TEST_ASSERT_EQUAL(1, r.rec.count(EventType::SensorOk));
}

void test_quiet_hours_block_auto_but_not_manual() {
  Rig r;
  r.begin();
  r.skipBootLock();
  r.hour = 23;
  r.sensor[0].raw = kDry15;
  r.advance(10 * kMin);
  TEST_ASSERT_EQUAL(0, r.pump[0].starts);
  TEST_ASSERT_EQUAL(Block::QuietHours, r.irr.zone(0).lastBlock);
  TEST_ASSERT_EQUAL(Block::None, r.irr.requestWater(0, 0, Trigger::Manual, r.now));
  r.advance(6000);
  r.hour = 8;
  r.advance(31 * kMin);
  TEST_ASSERT_EQUAL(2, r.pump[0].starts);
}

void test_unknown_time_does_not_block() {
  Rig r;
  r.begin();
  r.skipBootLock();
  r.hour = -1;
  r.sensor[0].raw = kDry15;
  r.advance(kMin);
  TEST_ASSERT_TRUE(r.pump[0].on);
}

void test_only_one_pump_runs_at_a_time() {
  Rig r(2);
  r.begin();
  r.skipBootLock();
  r.sensor[0].raw = kDry15;
  r.sensor[1].raw = kDry15;
  for (int i = 0; i < 400; ++i) {
    r.advance(250);
    TEST_ASSERT_FALSE(r.pump[0].on && r.pump[1].on);
  }
  TEST_ASSERT_EQUAL(1, r.pump[0].starts);
  TEST_ASSERT_EQUAL(1, r.pump[1].starts);
  TEST_ASSERT_EQUAL(Block::None, r.irr.requestWater(0, 0, Trigger::Manual, r.now));
  TEST_ASSERT_EQUAL(Block::Busy, r.irr.requestWater(1, 0, Trigger::Manual, r.now));
}

void test_manual_request_is_clamped_to_remaining_budget() {
  Rig r;
  r.cfg.zones[0].dailyBudgetMl = 80;
  r.begin();
  TEST_ASSERT_EQUAL(Block::None, r.irr.requestWater(0, 500, Trigger::Manual, r.now));
  r.advance(30000);
  TEST_ASSERT_UINT16_WITHIN(3, 80, r.rec.last(EventType::Watered)->ml);
}

void test_flush_stops_at_max_runtime_or_on_stop() {
  Rig r;
  r.cfg.zones[0].flowCentiMlPerS = 500;  // 5 ml/s -> Budget 300 ml würde 60 s dauern
  r.begin();
  TEST_ASSERT_EQUAL(Block::None, r.irr.requestFlush(0, r.now));
  r.advance(10000);
  TEST_ASSERT_TRUE(r.pump[0].on);
  r.irr.stop(r.now);
  TEST_ASSERT_FALSE(r.pump[0].on);
  TEST_ASSERT_EQUAL(Trigger::Flush, r.rec.last(EventType::Watered)->trigger);
  r.advance(11 * kMin);
  r.irr.requestFlush(0, r.now);
  r.advance(31000);
  TEST_ASSERT_FALSE(r.pump[0].on);
  TEST_ASSERT_EQUAL(Block::MaxRuntime, r.rec.last(EventType::Watered)->reason);
}

void test_flow_calibration_sets_flow_and_does_not_use_budget() {
  Rig r;
  r.begin();
  TEST_ASSERT_FALSE(r.irr.finishFlowCalibration(0, 200));  // ohne Lauf abgelehnt
  TEST_ASSERT_EQUAL(Block::None, r.irr.startFlowCalibration(0, r.now));
  r.advance(10000);
  TEST_ASSERT_FALSE(r.pump[0].on);
  TEST_ASSERT_TRUE(r.irr.finishFlowCalibration(0, 200));
  TEST_ASSERT_EQUAL_UINT16(2000, r.irr.settings().zones[0].flowCentiMlPerS);  // 20 ml/s
  TEST_ASSERT_EQUAL_UINT16(0, r.irr.zone(0).usedMl);
}

void test_flow_calibration_rejects_implausible_values() {
  Rig r;
  r.begin();
  r.irr.startFlowCalibration(0, r.now);
  r.advance(10000);
  TEST_ASSERT_FALSE(r.irr.finishFlowCalibration(0, 5000));  // 500 ml/s
}

void test_set_calibration_rejects_invalid() {
  Rig r;
  r.begin();
  TEST_ASSERT_FALSE(r.irr.setCalibration(0, 300, 290));
  TEST_ASSERT_TRUE(r.irr.setCalibration(0, 600, 250));
  TEST_ASSERT_EQUAL_UINT16(600, r.irr.settings().zones[0].rawDry);
}

void test_ml_ms_conversion() {
  TEST_ASSERT_EQUAL_UINT32(5000, Irrigation::mlToMs(50, 1000));
  TEST_ASSERT_EQUAL_UINT16(50, Irrigation::msToMl(5000, 1000));
  TEST_ASSERT_EQUAL_UINT16(0, Irrigation::msToMl(0, 4000));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_pump_off_after_begin);
  RUN_TEST(test_boot_lock_blocks_auto_watering_for_30_min);
  RUN_TEST(test_auto_portion_runs_for_computed_time_then_soaks);
  RUN_TEST(test_hysteresis_keeps_watering_until_target);
  RUN_TEST(test_max_runtime_is_30_s_even_for_large_portion);
  RUN_TEST(test_daily_budget_stops_auto_watering);
  RUN_TEST(test_budget_cannot_exceed_hard_limit);
  RUN_TEST(test_tank_empty_stops_running_pump_and_blocks);
  RUN_TEST(test_not_aus_blocks_and_is_not_reported_as_tank_empty);
  RUN_TEST(test_leak_latches_until_acknowledged_when_dry);
  RUN_TEST(test_sensor_fault_blocks_auto_but_allows_manual);
  RUN_TEST(test_quiet_hours_block_auto_but_not_manual);
  RUN_TEST(test_unknown_time_does_not_block);
  RUN_TEST(test_only_one_pump_runs_at_a_time);
  RUN_TEST(test_manual_request_is_clamped_to_remaining_budget);
  RUN_TEST(test_flush_stops_at_max_runtime_or_on_stop);
  RUN_TEST(test_flow_calibration_sets_flow_and_does_not_use_budget);
  RUN_TEST(test_flow_calibration_rejects_implausible_values);
  RUN_TEST(test_set_calibration_rejects_invalid);
  RUN_TEST(test_ml_ms_conversion);
  return UNITY_END();
}
