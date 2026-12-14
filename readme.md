# 🤖 NANOPA 2025 — Firmware Robot KRAI 2025

<p align="center">
  <img src="https://img.shields.io/badge/Event-KRAI%202025-orange?style=for-the-badge" alt="KRAI 2025" />
  <img src="https://img.shields.io/badge/MCU-ESP32%20%2B%20Arduino%20Mega%202560-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="ESP32 + Arduino Mega 2560" />
  <img src="https://img.shields.io/badge/Controller-PS3%20Bluetooth-003791?style=for-the-badge&logo=playstation&logoColor=white" alt="PS3 Controller" />
  <img src="https://img.shields.io/badge/License-MIT-green?style=for-the-badge" alt="MIT License" />
</p>

Repositori resmi riset dan firmware **Tim NANOPA** untuk **Kontes Robot ABU Indonesia (KRAI) 2025** (tema *Robot Basketball*). Proyek ini mencakup kode sumber pengendalian **Robot 1** dan **Robot 2** berbasis arsitektur **Dual-Mikrokontroler (ESP32 + Arduino Mega 2560)** dengan kendali nirkabel **DualShock 3 (PS3 Controller)**, sistem penggerak 4-roda (*omni/mecanum*), mekanisme pelontar bola (*flywheel shooter*), lengan *power window* berbatas *limit switch*, serta aktuator **pneumatik** untuk *dribbling*, *gripper*, dan pendorong tembakan.

---

## 📸 Dokumentasi Tim & Robot

| Tim / Robot NANOPA 2025 | Dokumentasi Riset Lapangan |
| :---: | :---: |
| <img src="https://res.cloudinary.com/drbivi2n4/image/upload/v1770878698/NANOPA_ne9yzd.webp" width="100%" alt="NANOPA 2025 - Dokumentasi 1" /> | <img src="https://res.cloudinary.com/drbivi2n4/image/upload/v1769842496/20250603_094721_aoayg3.png" width="100%" alt="NANOPA 2025 - Dokumentasi 2" /> |

---

## 📋 Daftar Isi

- [Arsitektur Sistem](#-arsitektur-sistem)
- [Struktur Repositori](#-struktur-repositori)
- [Perbandingan Robot 1 vs Robot 2](#-perbandingan-robot-1-vs-robot-2)
- [Spesifikasi Hardware & Pinout](#-spesifikasi-hardware--pinout)
- [Pemetaan Kontroler PS3 & Protokol Serial](#-pemetaan-kontroler-ps3--protokol-serial)
- [Sekuens Mode Otomatis (Robot 1)](#-sekuens-mode-otomatis-robot-1)
- [Instalasi & Panduan Upload](#-instalasi--panduan-upload)
- [Catatan Teknis & Known Issues](#-catatan-teknis--known-issues)
- [Kontribusi & Lisensi](#-kontribusi--lisensi)

---

## 🏗️ Arsitektur Sistem

Kedua robot menggunakan pembagian tugas dua mikrokontroler agar pembacaan Bluetooth PS3 tidak mengganggu respons kontrol motor dan aktuator:

```mermaid
flowchart LR
    PS3["Stik PS3<br/>(DualShock 3)"] -->|Bluetooth Classic| ESP["ESP32<br/>Receiver & Parser Input"]
    ESP -->|"UART Serial2<br/>115200 bps (8N1)"| MEGA["Arduino Mega 2560<br/>Main Controller"]
    MEGA -->|PWM + Enable| BASE["4x Driver Motor Roda<br/>(BTS7960: dm1 - dm4)"]
    MEGA -->|PWM + Enable| SHOOT["2x Driver Motor Pelontar<br/>(BTS7960: dm5 - dm6)"]
    MEGA -->|PWM + Enable| PW["1x Driver Power Window<br/>(BTS7960: dm7)"]
    LS["2x Limit Switch<br/>(button1 & button2)"] -->|INPUT_PULLUP| MEGA
    MEGA -->|Digital Control| RELAY["4-Ch Relay Pneumatik<br/>(Gripper, Dribble, Pendorong)"]
```

---

## 📂 Struktur Repositori

```text
NANOPA/
├── .github/                              # Template Issue & Pull Request GitHub
│   ├── ISSUE_TEMPLATE/
│   │   ├── bug_report.md
│   │   └── feature_request.md
│   └── PULL_REQUEST_TEMPLATE.md
├── ROBOT 1/
│   ├── esp32_KRAI2025/
│   │   └── esp32_KRAI2025.ino            # Firmware ESP32 Robot 1 (R2 autoMode dikomentari)
│   ├── program_robot_1/
│   │   ├── program_robot_1.ino           # Firmware Arduino Mega Robot 1 (utama)
│   │   └── pinmode.ino                   # Inisialisasi pinMode1() & motorHigh()
│   ├── ROBOT 1/                          # Varian tuning Robot 1 (lihat catatan di bawah)
│   │   ├── esp32_KRAI2025/
│   │   │   └── esp32_KRAI2025.ino        # R2 (kode 5) aktif untuk mode otomatis
│   │   └── program_robot_1/
│   │       ├── program_robot_1.ino       # Tuning PWM dm6 (180/200) & timing dribble L1
│   │       └── pinmode.ino
│   └── ROBOT 1.rar                       # Arsip backup lama
├── esp32_KRAI2025 robot 2/
│   └── esp32_KRAI2025/
│       └── esp32_KRAI2025.ino            # Firmware ESP32 Robot 2 (raw byte & onDisconnect)
├── program_robot_2.ino/
│   ├── program_robot_2.ino.ino           # Firmware Arduino Mega Robot 2
│   ├── pinmode.ino                       # Inisialisasi pinMode1() Robot 2
│   └── program_robot_2.ino.rar           # Arsip backup lama
├── ROBOT 1.zip                           # Arsip backup lama (Juli 2025)
├── esp32_KRAI2025 robot 1.zip            # Arsip backup gabungan R1 & R2 (Juni-Juli 2025)
├── .editorconfig                         # Standar format penulisan kode
├── .gitattributes                        # Pengaturan line-ending & file biner Git
├── .gitignore                            # Daftar pengecualian build artifact & arsip
├── CHANGELOG.md                          # Catatan riwayat perubahan proyek
├── CODE_OF_CONDUCT.md                    # Pedoman perilaku kontributor
├── CONTRIBUTING.md                       # Panduan kontribusi & keselamatan robot
├── LICENSE                               # Lisensi MIT
└── readme.md                             # Dokumentasi proyek ini
```

> **Catatan Varian `ROBOT 1/` vs `ROBOT 1/ROBOT 1/`:**
> Folder `ROBOT 1/ROBOT 1/` merupakan salinan hasil tuning lapangan yang lebih baru dibandingkan folder induknya (`ROBOT 1/`), dengan 3 perbedaan utama:
> 1. `esp32_KRAI2025.ino` mengaktifkan perintah `Serial2.println(5);` pada tombol **R2** untuk memicu mode otomatis.
> 2. `program_robot_1.ino` menyesuaikan PWM motor pelontar `dm6lpwm` menjadi `180` (Segitiga) dan `200` (Bulat) dari sebelumnya `170` dan `190`.
> 3. Urutan dan durasi *delay* pneumatik *dribble* pada tombol **L1** diperbarui (`relay3/4 LOW` → `100 ms` → `relay1 HIGH` `100 ms` → `relay1 LOW` → `200 ms` → `relay3/4 HIGH`).

---

## ⚖️ Perbandingan Robot 1 vs Robot 2

| Aspek | Robot 1 | Robot 2 |
| --- | --- | --- |
| **Protokol Serial (ESP32 → Mega)** | Teks berbasis baris (`Serial2.println()`), mendukung format CSV `"16,<ly>"` | Raw byte (`Serial2.write()` / `Serial2.read()`) |
| **Kontrol Maju (`ly`)** | Proporsional PWM (`map(-ly, 60, 128, 70, 200)`) | PWM tetap + eksperimen mode pelan |
| **Fail-safe Bluetooth Disconnect** | Belum diimplementasikan | Callback `onDisconnect()` mengirim kode `104` untuk stop motor |
| **Mode Otomatis (`autoMode`)** | Ada (7 tahap non-blocking berbasis `millis()`, dipicu tombol `R2`) | Tidak ada |
| **Dribble & Gripper Pneumatik** | Aktif (`L1` dribble, `L2` toggle gripper, `relay1/3/4`) | Hanya pendorong pelontar (`R1` → `relay3`) |
| **Relay Tembak Pelontar (`R1`)** | `relay2` (otomatis mematikan motor pelontar setelah menembak) | `relay3` (motor pelontar tetap aktif sampai di-toggle) |
| **Pin PWM `dm6` (Pelontar 2)** | `RPWM = 5`, `LPWM = 4` | `RPWM = 4`, `LPWM = 5` |
| **PWM Power Window (`dm7`)** | `50` | `200` (keluar) / `255` (masuk) |

---

## 🔌 Spesifikasi Hardware & Pinout

### 1. Koneksi UART (`Serial2` — `115200 bps`, `8N1`)

| ESP32 | Arduino Mega 2560 | Keterangan |
| --- | --- | --- |
| `GPIO 17 (TX2)` | `Pin 17 (RX2)` | Jalur kirim perintah ESP32 → Mega |
| `GPIO 16 (RX2)` | `Pin 16 (TX2)` | Jalur balik Mega → ESP32 (**gunakan logic level shifter / pembagi tegangan 5V → 3.3V**) |
| `GND` | `GND` | Ground bersama (*common ground*) |

### 2. Pemetaan Pin Driver Motor (Arduino Mega 2560)

Semua 7 driver motor menggunakan antarmuka dual-PWM + dual-enable (tipe **BTS7960 / IBT-2**):

| Driver | Fungsi | `RPWM` | `LPWM` | `R_EN` | `L_EN` |
| --- | --- | :---: | :---: | :---: | :---: |
| `dm1` | Motor Roda 1 | 13 | 12 | 26 | 24 |
| `dm2` | Motor Roda 2 | 11 | 10 | 30 | 28 |
| `dm3` | Motor Roda 3 | 9 | 8 | 34 | 32 |
| `dm4` | Motor Roda 4 | 7 | 6 | 38 | 36 |
| `dm5` | Motor Pelontar 1 (*Shooter*) | 3 | 2 | 25 | 23 |
| `dm6` | Motor Pelontar 2 (*Shooter*) | **5** (R1) / **4** (R2) | **4** (R1) / **5** (R2) | 29 | 27 |
| `dm7` | Motor *Power Window* (Lengan/Gripper) | 44 | 46 | 50 | 52 |

### 3. Pemetaan Pin Sensor & Relay Pneumatik (Arduino Mega 2560)

| Komponen | Variabel | Pin | Mode | Fungsi |
| --- | --- | :---: | --- | --- |
| Limit Switch 1 | `button1` | 45 | `INPUT_PULLUP` | Batas *power window* masuk (menghentikan `dm7rpwm`) |
| Limit Switch 2 | `button2` | 41 | `INPUT_PULLUP` | Batas *power window* keluar (menghentikan `dm7lpwm`) |
| Relay 1 | `relay1` | 53 | `OUTPUT` | Solenoid pneumatik *dribble* / pendorong gripper (Robot 1) |
| Relay 2 | `relay2` | 51 | `OUTPUT` | Solenoid pneumatik tembak pelontar (Robot 1) |
| Relay 3 | `relay3` | 49 | `OUTPUT` | Solenoid gripper (Robot 1) / tembak pelontar (Robot 2) |
| Relay 4 | `relay4` | 47 | `OUTPUT` | Solenoid gripper (Robot 1) |

---

## 🎮 Pemetaan Kontroler PS3 & Protokol Serial

### Kontrol Pergerakan (Analog Kiri & Kanan)

| Input PS3 | Kondisi | Kode Serial | Aksi Robot 1 | Aksi Robot 2 |
| --- | --- | :---: | --- | --- |
| **Analog Kiri ↑** | `ly < -60` (R1) / `ly < -100` (R2) | `16,<ly>` (R1) / `16` (R2) | Maju proporsional (PWM 70–200) | Maju kecepatan normal |
| **Analog Kiri ↓** | `ly > 100` | `15` | Mundur | Mundur kecepatan normal |
| **Analog Kiri ←** | `lx < -100` | `14` | Geser kiri | Geser kiri kecepatan normal |
| **Analog Kiri →** | `lx > 100` | `13` | Geser kanan | Geser kanan kecepatan normal |
| **Analog Kiri (Pelan)** | `50 < \|lx\| atau \|ly\| < 99` | `1113`–`1116` *(R2 saja)* | — | Mode pelan *(lihat Known Issues)* |
| **Analog Kanan →** | `rx > 100` | `21` | Putar kanan (PWM 150) | Putar kanan (PWM 150) |
| **Analog Kanan ←** | `rx < -100` | `22` | Putar kiri (PWM 150) | Putar kiri (PWM 150) |
| **Analog Kanan ↓** | `ry > 100` | `23` | Rotasi halus (PWM 30) | Rotasi halus (PWM 50) |
| **Analog Kanan ↑** | `ry < -100` | `24` | Rotasi halus berlawanan (PWM 30) | Rotasi halus berlawanan (PWM 50) |
| **Analog Kanan Diagonal** | `\|rx\| > 100 & \|ry\| > 100` | `17`–`20` | Placeholder (PWM 0) | Belum di-handle |
| **Semua Analog Netral** | `-90 < lx,ly,rx,ry < 90` | `27` | Berhenti (4 motor roda = 0) | Berhenti (4 motor roda = 0) |
| **PS3 Terputus** | Event `onDisconnect` | `104` *(R2 saja)* | — | Berhenti darurat (4 motor roda = 0) |

### Kontrol Mekanisme (Tombol Aksi)

| Tombol PS3 | Kode Serial | Aksi Robot 1 | Aksi Robot 2 |
| --- | :---: | --- | --- |
| **Cross (`×`)** | `1` | Toggle Pelontar Preset 1 (*3 point 1*: `dm5=250`, `dm6=200`) | Toggle Pelontar Preset 1 (`dm5=255`, `dm6=200`) |
| **Square (`□`)** | `2` / `222` | Toggle *Power Window* keluar/masuk (PWM 50) | Toggle *Power Window* keluar (200) / masuk (255) |
| **Circle (`○`)** | `3` | Toggle Pelontar Preset 3 (`dm5=200`, `dm6=190` / `200`) | Toggle Pelontar Preset 3 (`dm5=100`, `dm6=60`) |
| **Triangle (`△`)** | `4` / `44` | Toggle Pelontar Preset 2 (*3 point 2*: `dm5=250`, `dm6=170` / `180`) | Toggle Pelontar Preset 2 (`dm5=160`, `dm6=75`) |
| **R2** | `5` | Memicu **Mode Otomatis** (`autoMode`) *(aktif di varian `ROBOT 1/ROBOT 1`)* | Dikirim ESP32 (belum ada handler di Mega) |
| **L2** | `6` | Toggle Gripper Pneumatik (`relay3` & `relay4`) | Dikirim ESP32 (belum ada handler di Mega) |
| **R1** | `7` | Tembak pelontar (`relay2` 1000 ms) lalu matikan `dm5/dm6` | Tembak pelontar (`relay3` 1000 ms) |
| **L1** | `8` | Sekuens **Dribble Bola** (`relay1`, `relay3`, `relay4`) | Dikirim ESP32 (belum ada handler di Mega) |
| **D-Pad (← ↓ → ↑)** | `9/90`, `10/110`, `11/113`, `12/112` | Dicadangkan (dikirim ESP32, belum ada handler di Mega) | Dicadangkan (dikirim ESP32, belum ada handler di Mega) |

---

## ⚙️ Sekuens Mode Otomatis (Robot 1)

Saat tombol **R2** (kode `5`) diterima oleh Arduino Mega Robot 1, *state machine* non-blocking berbasis `millis()` menjalankan siklus **Dribbling Otomatis → Siap Tembak**:

1. **State 0 (`gripper keluar`):** Menjalankan `dm7` keluar (PWM 50) hingga `button2` (limit switch 2) tertekan.
2. **State 1 (+1000 ms — `gripper membuka`):** `relay1`, `relay3`, `relay4` = `HIGH`.
3. **State 2 (+500 ms — `gripper menutup`):** `relay1`, `relay3`, `relay4` = `LOW`.
4. **State 3 (+1000 ms — `gripper masuk`):** Menjalankan `dm7` masuk (PWM 50) hingga `button1` (limit switch 1) tertekan.
5. **State 4 (+1500 ms — `gripper membuka`):** `relay1` = `LOW`, `relay3` & `relay4` = `HIGH`.
6. **State 5 (+1000 ms — `gripper menutup`):** `relay1`, `relay3`, `relay4` = `LOW`.
7. **State 6 (+1000 ms — `gripper keluar untuk menembak`):** Menjalankan `dm7` keluar hingga `button2` tertekan, lalu mengakhiri `autoMode`.

---

## 🚀 Instalasi & Panduan Upload

### Prasyarat Software & Library

1. **Arduino IDE** (v1.8.x atau v2.x).
2. **Board Package ESP32** oleh Espressif Systems.
   > **Tips Kompatibilitas:** Library `esp32-ps3` umumnya berjalan stabil pada **ESP32 Arduino Core v2.0.x** (mis. `2.0.14`–`2.0.17`), karena Core v3.x mengalami perubahan API Bluetooth Classic.
3. **Library `ESP32-PS3`** (`Ps3Controller.h`) oleh Jeffrey van Pernis (`jvpernis/esp32-ps3`).
4. **SixaxisPairTool** (Windows/macOS/Linux) untuk menyamakan alamat MAC Bluetooth pada stik PS3.

### Langkah-langkah

1. **Clone repositori:**
   ```bash
   git clone https://github.com/Qhiran11/NANOPA-2025.git
   cd NANOPA-2025
   ```
2. **Konfigurasi MAC Address Stik PS3:**
   - Hubungkan stik PS3 ke PC melalui kabel USB dan buka **SixaxisPairTool**.
   - Catat atau ubah Master MAC Address stik agar cocok dengan nilai di `Ps3.begin("00:19:1d:00:00:01");` pada file `esp32_KRAI2025.ino` (pastikan Robot 1 dan Robot 2 menggunakan MAC address berbeda saat beroperasi bersamaan di lapangan!).
3. **Upload Firmware ke ESP32:**
   - Buka `ROBOT 1/ROBOT 1/esp32_KRAI2025/esp32_KRAI2025.ino` (untuk Robot 1) atau `esp32_KRAI2025 robot 2/esp32_KRAI2025/esp32_KRAI2025.ino` (untuk Robot 2).
   - Pilih board **ESP32 Dev Module** (atau sesuai board fisik), pilih port COM, lalu klik **Upload**.
4. **Upload Firmware ke Arduino Mega 2560:**
   - Buka `ROBOT 1/ROBOT 1/program_robot_1/program_robot_1.ino` (untuk Robot 1) atau `program_robot_2.ino/program_robot_2.ino.ino` (untuk Robot 2).
   - Pastikan file `pinmode.ino` berada satu folder dengan file `.ino` utama agar ikut terkompilasi sebagai tab Arduino IDE.
   - Pilih board **Arduino Mega or Mega 2560**, pilih port COM, lalu klik **Upload**.
5. **Uji Koneksi Awal (Wajib Aman):**
   - **Angkat/ganjal roda robot** dan pastikan suplai tekanan angin pneumatik dalam kondisi aman sebelum menyalakan daya penuh.
   - Buka Serial Monitor (`115200 baud`) untuk memverifikasi pesan `"Bismilla Nanopa juara"` dan status koneksi stik PS3.

---

## ⚠️ Catatan Teknis & Known Issues

Berdasarkan analisis kode sumber saat ini, berikut beberapa hal penting yang perlu diperhatikan untuk pengembangan dan pemeliharaan selanjutnya:

1. **Counter Bersama (`countr5`) pada Robot 1 & Robot 2:** Variabel `countr5` digunakan secara bersamaan oleh tombol **Cross (`value == 1`, pelontar)** dan **Square (`value == 2`, power window)**. Menekan kedua tombol secara bergantian dapat membuat state toggle tidak sinkron. Disarankan memisahkan counter (mis. `countr2` khusus untuk tombol Square).
2. **Overflow Byte pada Mode Pelan Robot 2 (`1113`–`1116`):** Di `esp32_KRAI2025 robot 2`, perintah mode pelan dikirim dengan `Serial2.write(1113..1116)`. Karena `Serial.write(int)` hanya mengirimkan 1 byte (0–255), nilai > 255 akan terpotong sehingga kondisi `if (value == 1113)` di Arduino Mega tidak pernah terpenuhi. Selain itu, rentang analog mode pelan (`50..99`) tumpang tindih dengan zona stop (`-90..90`).
3. **Bug Watchdog Timeout pada Robot 2:** Di `program_robot_2.ino.ino` baris 81, `lastSerialTime = millis();` diletakkan di luar blok `if (Serial2.available())`, sehingga kondisi fail-safe timeout `millis() - lastSerialTime > 1000` tidak pernah terpicu. Baris tersebut sebaiknya dipindahkan ke dalam blok `if (Serial2.available())`.
4. **MAC Address Identik:** Baik Robot 1 maupun Robot 2 saat ini memakai MAC address hardcoded yang sama (`00:19:1d:00:00:01`). Ganti salah satunya sebelum mengoperasikan kedua robot secara bersamaan.
5. **Arsip Backup & Duplikasi Folder:** Repositori masih menyimpan file arsip `.zip`/`.rar` dari tahap riset awal serta folder bersarang `ROBOT 1/ROBOT 1/`. File arsip baru kini telah dicegah masuk melalui `.gitignore`; untuk membersihkan arsip lama dari tracking Git tanpa menghapus file lokal, jalankan `git rm --cached "*.zip" "*.rar"`.

---

## 🤝 Kontribusi & Lisensi

- Baca panduan kontribusi dan prosedur keselamatan pengujian robot di [CONTRIBUTING.md](CONTRIBUTING.md).
- Ikuti pedoman komunitas di [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).
- Lihat riwayat perubahan pada [CHANGELOG.md](CHANGELOG.md).
- Proyek ini dirilis di bawah lisensi **MIT** — lihat file [LICENSE](LICENSE) untuk detail lengkap.
