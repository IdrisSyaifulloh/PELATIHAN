ESP32 DHT22 → POST to Express backend

Tujuan
- Contoh sketch Arduino untuk ESP32 yang membaca DHT22 (temperature + humidity) lalu mengirim ke backend Express (/api/sensor).

Kebutuhan
- ESP32 (board yang kompatibel dengan Arduino)
- Sensor DHT22
- Library Arduino: "DHT sensor library" (by Adafruit) dan dependency "Adafruit Unified Sensor"
- Arduino Core for ESP32 terpasang di Arduino IDE, atau PlatformIO

Wiring (DHT22)
- VCC -> 3.3V
- GND -> GND
- DATA -> GPIO4 (ubah di sketch jika pakai pin lain)
- (Optional) resistor 4.7K antara VCC dan DATA (pull-up)

Langkah cepat (Arduino IDE)
1. Buka Arduino IDE
2. Pasang board ESP32 (Tools → Board → pilih ESP32 yang sesuai)
3. Install library: Library Manager → cari "DHT sensor library" (Adafruit) dan "Adafruit Unified Sensor"
4. Buka file `esp32_dht_post.ino` dari folder `esp32`
5. Edit konfigurasi di bagian atas file:
   - `ssid` dan `password` → WiFi kamu
   - `serverUrl` → alamat backend, contoh `http://192.168.1.10:4000/api/sensor`
     - Penting: tidak boleh `localhost` pada ESP32. Gunakan IP mesin yang menjalankan backend pada jaringan yang sama.
6. Upload ke ESP32
7. Buka Serial Monitor (baud 115200) untuk melihat log

Menentukan alamat backend
- Jika backend kamu jalan di PC, cari IP lokal PC dengan `ipconfig` (Windows) atau `ifconfig` (Mac/Linux).
- Contoh IP PC: `192.168.1.10` → maka `serverUrl` menjadi `http://192.168.1.10:4000/api/sensor`.

CORS
- Karena ESP32 melakukan request langsung, tidak perlu pengaturan CORS di backend untuk POST dari perangkat embedded (CORS hanya relevan di browser). Backend saat ini sudah mengizinkan origin Next.js.

Contoh output serial
- Saat berhasil mengirim akan tampil:
  - Connected, IP: 192.168.1.123
  - Payload: {"temperature": 26.4, "humidity": 71.2}
  - HTTP Response code: 200
  - Response body: {"id":1,...}

Troubleshooting
- "Failed to connect to WiFi" → periksa SSID/password dan jangkauan WiFi
- "Failed to read from DHT sensor" → cek wiring dan sensor library
- HTTP error / tidak ada response → pastikan `serverUrl` benar dan backend berjalan serta IP dapat dijangkau dari ESP32

Testing
- Setelah sketch berjalan dan POST sukses, cek backend:
  - `GET http://<BACKEND_IP>:4000/api/sensor` → harus dapat data terbaru
  - Frontend Next.js juga akan menampilkan data terbaru jika simpan di DB

Opsi lanjutan
- Gunakan PlatformIO project untuk manajemen dependency dan upload otomatis
- Tambah retry logic, exponential backoff, dan penyimpanan lokal sementara jika koneksi mati

Jika mau, saya bisa:
- Buatkan varian PlatformIO (`platformio.ini`) dan contoh project lengkap
- Tambah fitur push ke MQTT sebagai alternatif
