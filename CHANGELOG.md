# Changelog

All notable changes to this project are documented in this file.
The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Project skeleton following the topstack conventions: CLAUDE.md, CI with `alles-gruen`, release workflow, ADRs 0001–0008, phase plans, issue and PR templates.
- Requirements: question catalogue (100 answers), use cases UC-01–UC-17, requirements specification (Lastenheft) F-01–F-49 and N-01–N-63.
- Firmware core (`aquapilot_core`, hardware independent): per-zone state machine with hard safety limits (30 s runtime, 500 ml per zone and 24 h, 10 min pause, 30 min boot lock, one pump at a time), not-aus/tank-empty/leak detection via pump rail sensing, moisture calibration and plausibility, Europe/Berlin local time and quiet hours, EEPROM settings with CRC32, MQTT contract v1 with Home Assistant discovery, serial command parser.
- Board adapters for the Uno R4 WiFi: analog moisture sensor, MOSFET pump, debounced inputs, WiFi/MQTT/NTP with last will, watchdog.
- 41 native Unity tests (`test_irrigation`, `test_basics`, `test_mqtt`).
- Home Assistant package (`infra/ha/`): push notifications for tank empty, leak, sensor fault, emergency stop and offline; dashboard draft.
- Design drafts for phase 0.5, wiring for phase 1, shopping list, safety FMEA.
- 3D printer decision: Bambu Lab X2D AMS Combo with starter kit (spare parts, filament, tools) in the shopping list, plus rules for printing ASA in a living space.
- Order plan for December 2026 (`docs/hardware/bestellplan.md`) with a combined shopping workbook, the orders placed on 09.12.2026 marked as bought, the peristaltic pump chosen over the submersible pump, and three design proposals with decisions for each side project NQ-0 to NQ-5 (`docs/nebenquests/`) (#12).
- Phase 0 guide for setting up the home server (`docs/phase0/heimserver-anleitung.md`) (#12).

### Changed

- Power supply: 12 V / 2 A wall adapter feeding the Uno R4 via VIN (needs 6–24 V) plus a 12 V → 5 V step-down for the pump rail, instead of 5 V / 3 A. Shopping list, wiring, electrics draft, requirement N-45 and FMEA updated; shopping list adds hose clamps and Qwiic cables and drops the print service (#11).

### Known limitations

- Not yet tested on real hardware.
- Leak sensor input, push button with minimum press time, ToF fill level, SHT31 and LED matrix follow in phase 1c.
- Mosquitto and Home Assistant are not part of this repo; they live in the separate `heimserver` repo, where the AquaPilot package still has to be wired in.
