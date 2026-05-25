
import speech_recognition as sr
import ollama
import edge_tts
import asyncio
from playsound import playsound 
import serial
import os
import time

# =========================
# SERIAL ARDUINO
# =========================

arduino = serial.Serial('COM3', 9600)

time.sleep(2)

# =========================
# SPEECH RECOGNITION
# =========================

r = sr.Recognizer()

# =========================
# SPEAK FUNCTION
# =========================

async def speak(text):

    filename = "temp_voice.mp3"

    # hapus file lama
    if os.path.exists(filename):

        try:
            os.remove(filename)

        except:
            pass

    # TEXT TO SPEECH
    communicate = edge_tts.Communicate(
        text=text,
      

voice="id-ID-ArdiNeural"




    )

    await communicate.save(filename)

    # DELAY
    time.sleep(0.9)

    # OLED TALKING
    arduino.write(b'1')

    # PLAY AUDIO
    playsound(filename)

    # STOP TALKING
    arduino.write(b'0')

# =========================
# MAIN LOOP
# =========================

while True:

    with sr.Microphone() as source:

        print("Mendengarkan...")

        audio = r.listen(source)

    try:

        # SPEECH TO TEXT
        text = r.recognize_google(audio, language='id-ID')

        print("Adryan:", text)

        lowerText = text.lower()

        # =========================
        # LED CONTROL
        # =========================

        if "nyalakan lampu" in lowerText:
            arduino.write(b'L')
            reply = "Okee, lampu dinyalakan." 
            print("AI:", reply) 
            asyncio.run(speak(reply)) 
            continue

        if "matikan lampu" in lowerText:

            arduino.write(b'D')
            reply = "Okee, lampu dimatikan." 
            print("AI:", reply) 
            asyncio.run(speak(reply)) 
            continue

        # =========================
        # AI RESPONSE
        # =========================

        response = ollama.chat(

           model='qwen2.5',

            messages=[

                {
                    'role': 'system',
'content': '''
Kamu adalah AI assistant bernama Oled.

WAJIB:
- selalu jawab menggunakan Bahasa Indonesia yang natural
- jangan campur English kecuali istilah teknis
- jelas dan tidak mengarang

Jika user menyapa, balas dengan sopan dan sederhana.
'''
                },

                {
                    'role': 'user',
                    'content': text
                }
            ]
        )

        reply = response['message']['content'][:800]

        print("AI:", reply)

        asyncio.run(speak(reply))

    except Exception as e:

        print(e)

