🤖 AI Arduino OLED Assistant (Dengan Bahasa Indonesia)

AI assistant futuristik berbasis Python dan Arduino dengan animasi wajah OLED, voice recognition, text-to-speech, serta kontrol perangkat menggunakan suara.

Project ini menggunakan local AI model ("Qwen2.5") melalui Ollama sehingga dapat berjalan secara lokal/offline.

⚙️ Feature:

 🎤 Voice Recognition Bahasa Indonesia
 🧠 AI Chat menggunakan Ollama + Qwen2.5
 🔊 AI berbicara menggunakan Edge TTS 👀 Animasi wajah OLED saat berbicara
 💡 Kontrol LED menggunakan perintah suara 🇮🇩 Full Bahasa Indonesia
 🤖 Futuristic AI Assistant

 🛠 TEKNOLOJIA:
 
 Bahasa Pemrograman:
 - ARDUINO IDE 
 - PYTHON
* SpeechRecognition
* Ollama
* Edge-TTS
* PySerial
* Playsound
* AsyncIO

 -Hardware

* Arduino UNO
* OLED SSD1306 128x64
* LED
* Breadboard
* Kabel jumper

 🎤 Contoh Perintah

* "Halo"
* "Apa kabar?"
* "Nyalakan lampu"
* "Matikan lampu"

 ⚡ Cara Kerja

1. User berbicara ke microphone
2. Python mengubah suara menjadi teks
3. AI model memproses pertanyaan
4. AI menjawab menggunakan suara
5. Arduino menerima data serial
6. OLED menggerakkan mulut saat AI berbicara
7. LED dapat dikontrol menggunakan voice command

 🔌 Wiring

| Komponen | Pin Arduino |
| -------- | ----------- |
| OLED SDA | A4          |
| OLED SCL | A5          |
| LED      | Pin 7       |

 🚀 Cara Menjalankan Program

 1. Install Library Python

```bash
pip install speechrecognition ollama edge-tts playsound pyserial pyaudio
```

 2. Install Ollama

Download:
https://ollama.com

 3. Download Model AI

```bash
ollama pull qwen2.5
```

 4. Upload Code Arduino

Upload file `.ino` ke Arduino UNO menggunakan Arduino IDE.

 5. Jalankan Python

```bash
py -3.11 voice_aiOled.py
```

 DESKRIPSI
Project ini adalah AI robot mini dengan wajah OLED yang dapat:

* mendengar
* berbicara
* menjawab pertanyaan
* mengontrol perangkat elektronik secara real-time.

Dibuat untuk pembelajaran:

* AI
* Embedded System
* Robotika
* Arduino
* Python
* Automation


