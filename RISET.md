---
title: "NANOPA 2025 — Sistem Kendali Dual-MCU Robot Basket KRAI 2025"
category: NANOPA
year: "2025"
authors: Tim NANOPA — UKM Robotech Tadulako (Qhiran11, dkk.)
description: Pengembangan firmware dan sistem kendali dual-mikrokontroler (ESP32 & Arduino Mega 2560) untuk dua unit robot basket KRAI 2025 dengan kendali Bluetooth PS3, penggerak 4-roda, pelontar bola multi-preset, serta aktuator pneumatik dribbling dan penembakan otomatis.
tags: [KRAI 2025, ESP32, Arduino Mega 2560, PS3 Controller, BTS7960, Pneumatik]
status: published
version: v1.0.0
cover: https://res.cloudinary.com/drbivi2n4/image/upload/v1770878698/NANOPA_ne9yzd.webp
demo_url: ""
---

# NANOPA 2025 — Sistem Kendali Dual-MCU Robot Basket KRAI 2025

> Dokumen `RISET.md` ini dirancang khusus untuk ditampilkan pada portal **Inovasi & Riset UKM Robotech Tadulako** (terpisah dari `README.md` teknis di GitHub).

## 1. Latar Belakang & Tujuan

Pada ajang **Kontes Robot ABU Indonesia (KRAI) 2025** bertema *Robot Basketball*, tim dituntut merancang dan mengoperasikan dua unit robot (**Robot 1** dan **Robot 2**) yang mampu bermanuver cepat ke segala arah, melakukan mekanisme *dribbling* bola, memposisikan lengan *gripper* secara presisi, serta melontarkan bola basket ke ring dari berbagai titik tembak (termasuk area *3-point*).

Secara teknis, menggabungkan penerimaan Bluetooth stik PS3 dengan pengendalian 7 driver motor berdaya tinggi, pembacaan sensor *limit switch*, dan aktuasi 4-channel pneumatik pada satu mikrokontroler menimbulkan keterbatasan jumlah pin PWM/IO serta risiko latensi pada kontrol aktuator. Oleh karena itu, riset **NANOPA 2025** bertujuan untuk:

1. Membangun arsitektur kendali **Dual-MCU (ESP32 + Arduino Mega 2560)** yang memisahkan akuisisi input nirkabel Bluetooth PS3 dari eksekusi aktuator secara *real-time*.
2. Mengimplementasikan kontrol pergerakan 4-roda (*omni/mecanum*) termasuk kendali kecepatan maju proporsional berbasis input analog stik PS3.
3. Merancang sistem pelontar bola (*dual-flywheel shooter*) dengan beberapa preset kecepatan PWM sesuai jarak lemparan serta mekanisme *dribbling* otomatis berbasis *state machine* non-blocking (`millis()`).
4. Menyediakan proteksi perangkat keras melalui *limit switch* pada lengan *power window* dan mekanisme *fail-safe* saat koneksi Bluetooth kontroler terputus.

## 2. Arsitektur Sistem

| Subsistem | Komponen / Stack | Keterangan |
| :--- | :--- | :--- |
| Receiver & Input Nirkabel | ESP32 + DualShock 3 (PS3 Controller) | Penerimaan input tombol & analog via Bluetooth Classic (`Ps3Controller.h`) |
| Komunikasi Antar-MCU | UART `Serial2` (`115200 bps`, `8N1`) | Koneksi ESP32 (GPIO 16/17) ke Mega (Pin 16/17); format teks/CSV pada Robot 1 & raw byte pada Robot 2 |
| Kontrol Utama | Arduino Mega 2560 | Eksekusi PWM 7 driver motor, pembacaan *limit switch*, kontrol relay, dan *state machine* mode otomatis |
| Penggerak & Pelontar | 7x Driver Motor BTS7960 (Dual-PWM) | 4 motor penggerak roda (`dm1`–`dm4`), 2 motor pelontar bola (`dm5`–`dm6`), 1 motor *power window* (`dm7`) |
| Sensor & Pneumatik | 2x Limit Switch + 4-Ch Relay Solenoid | Pembatas gerak lengan (`INPUT_PULLUP` pin 41 & 45) serta pneumatik *dribble*, *gripper*, dan pendorong tembak (pin 47, 49, 51, 53) |
| Firmware / Software | C/C++ (Arduino Framework), `esp32-ps3` | Sketch terpisah untuk ESP32 & Mega pada Robot 1 dan Robot 2, pairing MAC via SixaxisPairTool |

## 3. Metode & Implementasi

Pengembangan firmware difokuskan pada tiga mekanisme utama:

1. **Komunikasi Serial & Pemetaan PWM Proporsional (Robot 1):** ESP32 menerjemahkan posisi stik analog kiri (`ly < -60`) menjadi paket teks `"16,<nilai_ly>"` melalui `Serial2.println()`. Arduino Mega mem-parsing nilai tersebut dan memetakannya secara linear ke rentang PWM `70–200` dengan kompensasi offset untuk menjaga lintasan lurus robot.
2. **Mode Otomatis Non-Blocking (`millis()`) untuk *Dribbling* → Siap Tembak:** Pada Robot 1 (dipicu tombol `R2` / kode `5`), proses keluarnya lengan *power window* hingga menyentuh *limit switch*, pembukaan dan penutupan *gripper* pneumatik untuk *dribbling*, penarikan kembali bola, hingga posisi siap tembak dijalankan dalam 7 tahap (*state* 0–6) berbasis `millis()`.
3. **Multi-Preset Pelontar & Proteksi Keamanan:** Tiga tombol aksi (`Cross`, `Triangle`, `Circle`) dipetakan ke kombinasi PWM berbeda pada motor pelontar `dm5` dan `dm6` untuk berbagai jarak lemparan, tombol `R1` memicu solenoid pendorong tembakan, serta Robot 2 menambahkan callback `onDisconnect()` (kode `104`) untuk menghentikan motor roda secara otomatis jika stik PS3 terputus.

```cpp
// Cuplikan inti Robot 1 (program_robot_1.ino):
// 1. Pemetaan kecepatan maju proporsional dari analog kiri (kode 16)
if (value == 16) {
  int temp = nilai2 * -1;
  int pwmValue = map(temp, 60, 128, 70, 200);

  analogWrite(dm1rpwm, pwmValue);      analogWrite(dm1lpwm, 0);
  analogWrite(dm2rpwm, pwmValue - 25); analogWrite(dm2lpwm, 0);
  analogWrite(dm3rpwm, pwmValue);      analogWrite(dm3lpwm, 0);
  analogWrite(dm4rpwm, pwmValue - 25); analogWrite(dm4lpwm, 0);
  value = 0;
}

// 2. State machine non-blocking Mode Otomatis (gripper keluar -> dribble -> siap tembak)
if (autoMode) {
  unsigned long currentMillis = millis();
  if (autoState == 0) {
    analogWrite(dm7rpwm, 0);
    analogWrite(dm7lpwm, 50); // gripper keluar
    if (digitalRead(button2) == LOW) {
      analogWrite(dm7lpwm, 0);
      autoPreviousMillis = currentMillis;
      autoState = 1;
    }
  } else if (autoState == 1 && currentMillis - autoPreviousMillis >= stepDelay1) {
    digitalWrite(relay1, HIGH); digitalWrite(relay3, HIGH); digitalWrite(relay4, HIGH);
    autoPreviousMillis = currentMillis;
    autoState = 2;
  }
  // ... berlanjut hingga autoState == 6 (siap menembak)
}
```

## 4. Hasil Pengujian

### Status Validasi Sistem
- [x] Integrasi komunikasi Bluetooth PS3 ke ESP32 dan penerusan UART `Serial2` (`115200 bps`) ke Arduino Mega 2560 pada Robot 1 & Robot 2
- [x] Pengujian pergerakan 4-roda (*maju, mundur, geser kiri/kanan, rotasi cepat/halus*) dan kompensasi PWM tiap roda
- [x] Kalibrasi 3 preset PWM motor pelontar (*flywheel*) dan aktuasi pneumatik pendorong tembakan (`R1`)
- [x] Validasi pembatas gerak *power window* menggunakan 2 *limit switch* (`button1` & `button2`) serta tuning sekuens *dribble* (`L1`) dan mode otomatis (`R2`) pada Robot 1
- [ ] Penyeragaman protokol serial, perbaikan bug *watchdog* timeout (`lastSerialTime`) & *overflow* byte mode pelan (`1113`–`1116`) pada Robot 2, serta pemisahan variabel *counter* tombol `Cross`/`Square` (`countr5`) untuk iterasi lanjutan

### Ringkasan Hasil Kalibrasi Preset Pelontar (PWM)

| Preset Tombol PS3 | Robot 1 (`dm5` / `dm6`) | Robot 1 — Varian Tuning (`dm5` / `dm6`) | Robot 2 (`dm5` / `dm6`) |
| :--- | :---: | :---: | :---: |
| **Cross (`×`) — 3 Point 1** | `250` / `200` | `250` / `200` | `255` / `200` |
| **Triangle (`△`) — 3 Point 2** | `250` / `170` | `250` / `180` | `160` / `75` |
| **Circle (`○`) — Jarak Dekat / Tengah** | `200` / `190` | `200` / `200` | `100` / `60` |

## 5. Dokumentasi & Media

![Tim dan Robot NANOPA 2025](https://res.cloudinary.com/drbivi2n4/image/upload/v1770878698/NANOPA_ne9yzd.webp)

![Dokumentasi Riset Lapangan NANOPA 2025](https://res.cloudinary.com/drbivi2n4/image/upload/v1769842496/20250603_094721_aoayg3.png)

## 6. Tim & Referensi

- **Divisi:** NANOPA
- **Laboratorium:** Sekretariat UKM Robotech Tadulako, Universitas Tadulako
- **Repositori Kode Sumber:** [github.com/Qhiran11/NANOPA-2025](https://github.com/Qhiran11/NANOPA-2025)
- **Dokumentasi Teknis (Pinout & Protokol Lengkap):** [readme.md](./readme.md)
- **Referensi Library & Perangkat Lunak:**
  - `jvpernis/esp32-ps3` (`Ps3Controller.h`) — Library Bluetooth DualShock 3 untuk ESP32
  - Espressif ESP32 Arduino Core & Arduino AVR Core (Arduino Mega 2560)
  - SixaxisPairTool — Utilitas konfigurasi Master MAC Address kontroler PS3
