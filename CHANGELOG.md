# Changelog

Semua perubahan penting pada proyek **NANOPA 2025** akan didokumentasikan dalam file ini.

Format mengikuti [Keep a Changelog](https://keepachangelog.com/id/1.1.0/).

## [Unreleased]

### Added
- Menambahkan dokumentasi teknis lengkap pada `readme.md` (arsitektur sistem, pemetaan pin Arduino Mega 2560 & ESP32, tabel protokol PS3/Serial, sekuens mode otomatis Robot 1, panduan instalasi, dan *known issues*).
- Menambahkan lisensi proyek (`LICENSE` — MIT License).
- Menambahkan konfigurasi standar repositori: `.gitattributes` dan `.editorconfig`.
- Menambahkan file tata kelola proyek: `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`, dan `CHANGELOG.md`.
- Menambahkan template GitHub pada `.github/` (`bug_report.md`, `feature_request.md`, dan `PULL_REQUEST_TEMPLATE.md`).

### Changed
- Memperbaiki `.gitignore` (mengganti pola `.*` yang terlalu luas dengan daftar pengecualian khusus Arduino/ESP32, arsip `.zip`/`.rar`, IDE, log, dan file OS).

## [2025-07-29] — Riset NANOPA 2025 (Commit Awal)

### Added
- Firmware **Robot 1**:
  - Receiver PS3 Bluetooth berbasis ESP32 (`ROBOT 1/esp32_KRAI2025/esp32_KRAI2025.ino`) dengan komunikasi teks UART `Serial2` (`115200 bps`) dan kontrol maju proporsional.
  - Pengendali utama Arduino Mega 2560 (`ROBOT 1/program_robot_1/`) untuk 4 motor roda, 2 motor pelontar (3 preset PWM), motor *power window* dengan 2 *limit switch*, 4 relay pneumatik (*dribble*, *gripper*, tembak), dan mode otomatis 7 tahap (`autoMode`).
  - Varian tuning lapangan pada `ROBOT 1/ROBOT 1/` (aktivasi tombol R2 mode otomatis, tuning PWM `dm6`, dan pembaruan timing *dribble* L1).
- Firmware **Robot 2**:
  - Receiver PS3 Bluetooth berbasis ESP32 (`esp32_KRAI2025 robot 2/`) dengan komunikasi raw byte `Serial2.write()` dan callback fail-safe `onDisconnect()` (kode `104`).
  - Pengendali utama Arduino Mega 2560 (`program_robot_2.ino/`) untuk 4 motor roda, 2 motor pelontar (3 preset PWM), motor *power window* dengan 2 *limit switch*, dan relay pendorong pelontar (`relay3`).
- Dokumentasi visual awal tim/robot pada `readme.md`.
