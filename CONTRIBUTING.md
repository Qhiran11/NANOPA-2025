# Panduan Kontribusi — NANOPA 2025

Terima kasih telah berkontribusi pada pengembangan firmware **Tim NANOPA (KRAI 2025)**! Panduan ini membantu menjaga kualitas kode, kerapian repositori, dan keselamatan pengujian robot di lapangan.

---

## 🛠️ Alur Kerja Git

1. **Fork / Clone** repositori ini dan buat branch baru dari branch utama (`NANOPA`):
   ```bash
   git checkout -b fix/robot1-counter-square
   # atau
   git checkout -b feat/robot2-failsafe-watchdog
   ```
2. Gunakan format nama branch yang deskriptif:
   - `feat/...` — fitur baru atau mode mekanisme baru
   - `fix/...` — perbaikan bug atau tuning kontrol
   - `docs/...` — pembaruan dokumentasi / pinout / wiring
   - `refactor/...` — perapian struktur kode atau folder sketch
3. **Jangan commit arsip backup** (`.zip`, `.rar`, `.7z`) atau file hasil kompilasi (`.bin`, `.hex`, `.elf`). Gunakan riwayat commit dan tag Git untuk menyimpan versi sebelumnya.
4. Pastikan pesan commit ringkas dan jelas, misalnya:
   - `fix(robot2): pindahkan lastSerialTime ke dalam blok Serial2.available()`
   - `tune(robot1): kalibrasi PWM motor pelontar preset 3 point`
   - `docs: perbarui tabel pinout relay pneumatik`
5. Ajukan **Pull Request** dengan mengisi template PR yang tersedia.

---

## 📁 Konvensi Sketch Arduino

- Nama folder sketch **harus sama persis** dengan nama file `.ino` utamanya tanpa ekstensi ganda (hindari `program_robot_2.ino/program_robot_2.ino.ino`, gunakan `program_robot_2/program_robot_2.ino` saat refactor).
- Simpan file pendukung (seperti `pinmode.ino` atau header `config.h`) di dalam folder sketch terkait.
- Hindari menaruh file salinan folder bersarang (seperti `ROBOT 1/ROBOT 1/`); gunakan branch atau Git tag untuk eksperimen tuning lapangan.
- Ikuti standar format pada `.editorconfig` (indentasi 2 spasi, encoding UTF-8, line-ending `LF`).

---

## ⚠️ Checklist Keselamatan Pengujian Robot (Wajib)

Sebelum menguji perubahan firmware pada robot fisik:

- [ ] **Ganjal / angkat roda robot** dari lantai saat uji coba awal motor roda (`dm1`–`dm4`).
- [ ] **Matikan atau kosongkan tekanan angin pneumatik** terlebih dahulu ketika memverifikasi logika relay (`relay1`–`relay4`).
- [ ] Pastikan **limit switch** (`button1` & `button2`) terhubung dengan benar dan teruji di Serial Monitor sebelum mengoperasikan motor *power window* (`dm7`).
- [ ] Periksa kecocokan **baud rate (`115200`)** dan **protokol serial** (teks `println` vs raw byte `write`) antara ESP32 dan Arduino Mega.
- [ ] Pastikan **MAC address Bluetooth PS3** untuk Robot 1 dan Robot 2 berbeda apabila kedua robot dinyalakan bersamaan.
- [ ] Verifikasi kondisi **stop / fail-safe** (saat analog netral dan saat stik PS3 dimatikan/terputus) menghentikan seluruh motor.

---

## 🐛 Melaporkan Bug atau Mengusulkan Fitur

Gunakan halaman **Issues** di GitHub dan pilih template yang sesuai:
- **Bug Report** untuk masalah firmware, kontroler, komunikasi serial, atau aktuator.
- **Feature Request** untuk usulan peningkatan mode otomatis, kalibrasi, atau arsitektur kode.
