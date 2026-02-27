bool autoMode = false;
unsigned long autoPreviousMillis = 0;
int autoState = 0;
const unsigned long stepDelay1 = 1000;
const unsigned long stepDelay2 = 500;
const unsigned long stepDelay3 = 1000;

int value = 0;
int countr7 = 0;
int countr5 = 0;
int countr8 = 0;
int countr9 = 0;
int countr10 = 0;
int countr6 = 0;
int countr4 = 0;

int a = 0;

//Driver motor1
int dm1rpwm = 13;
int dm1lpwm = 12;
int dm1r_en = 26;
int dm1l_en = 24;

//Driver motor2
int dm2rpwm = 11;
int dm2lpwm = 10;
int dm2r_en = 30;
int dm2l_en = 28;

//Driver motor3
int dm3rpwm = 9;
int dm3lpwm = 8;
int dm3r_en = 34;
int dm3l_en = 32;

//Driver motor4
int dm4rpwm = 7;
int dm4lpwm = 6;
int dm4r_en = 38;
int dm4l_en = 36;

//Driver motor5
int dm5rpwm = 3;
int dm5lpwm = 2;
int dm5r_en = 25;
int dm5l_en = 23;

//Driver motor6
int dm6rpwm = 5;
int dm6lpwm = 4;
int dm6r_en = 29;
int dm6l_en = 27;

// driver power w
int dm7rpwm = 44;
int dm7lpwm = 46;
int dm7r_en = 50;
int dm7l_en = 52;

//limi switcit
int button1 = 45;
int button2 = 41;

// Relay Pneumatic gripper
int relay1 = 53;
int relay2 = 51;
int relay3 = 49;
int relay4 = 47;

int error = 0;
byte type = 0;
byte vibrate = 0;
// Variabel untuk menyimpan data yang sudah dipisah
int nilai2 = 0;

// Variabel untuk menampung data string yang masuk
String dataMasuk = "";

// Status untuk menandakan jika ada data baru yang lengkap
boolean dataBaru = false;

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200);

  pinMode1();
}
//PROGRAM ANALOG
void loop() {
  bacaSerial();

  if (dataBaru) {
    // Hapus spasi atau karakter tidak terlihat di awal/akhir
    dataMasuk.trim();
    // motorHigh();
    
    // Cari posisi karakter koma (',')
    int posKoma = dataMasuk.indexOf(',');

    // Ambil string sebelum koma
    String strNilai1 = dataMasuk.substring(0, posKoma);

    // Ambil string setelah koma
    String strNilai2 = dataMasuk.substring(posKoma + 1);

    // Ubah string menjadi integer
    value = strNilai1.toInt();
    nilai2 = strNilai2.toInt();

    // Reset variabel untuk penerimaan data selanjutnya
    dataMasuk = "";
    dataBaru = false;
  }
  // if (Serial2.available()) {
  //   value = Serial2.read();
  // }
  // Serial2.println(value);
  //Analog kiri (kanan,kiri,mundur,maju)
  if (value == 13) {
    Serial.println("kanan");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 200);
    analogWrite(dm2rpwm, 200);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 200);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 200);
    value = 0;
  }
  if (value == 14) {
    Serial.println("kiri");
    analogWrite(dm1rpwm, 200);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 200);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 200);
    analogWrite(dm4rpwm, 200);
    analogWrite(dm4lpwm, 0);
    value = 0;
  }
  if (value == 15) {
    Serial.println("mundur");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 190);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 175);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 180);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 200);
    value = 0;
  }
  if (value == 16) {
    int temp = nilai2 * -1;
    Serial.print("Nilai temp: ");
    Serial.print(temp);

    // 💡 Memetakan nilai temp (1-28) ke rentang PWM (20-255)
    int pwmValue = map(temp, 60, 128, 70, 200);

    // Menampilkan nilai PWM hasil pemetaan untuk debugging
    Serial.print(" | Maju | Nilai PWM: ");
    Serial.println(pwmValue);

    // Gunakan nilai pwmValue untuk mengontrol kecepatan motor
    analogWrite(dm1rpwm, pwmValue);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, pwmValue - 25);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, pwmValue);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, pwmValue - 25);
    analogWrite(dm4lpwm, 0);

    value = 0;
  }
                           
  //belum di tahu
  if (value == 17) {
    Serial.println("R serong kiri bawah");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 0);
    value = 0;
  }
  if (value == 18) {
    Serial.println("R kanan bawah");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 0);
    value = 0;
  }
  if (value == 19) {  //analog R kanan bawah
    Serial.println("R kanan atas");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 0);
    value = 0;
  }
  //analog kanan
  if (value == 20) {  //analog R kanan bawah
    Serial.println("R kiri atas");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 0);
    value = 0;
  }
  //analog kanan
  if (value == 21) {
    Serial.println("R kanan ");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 150);
    analogWrite(dm2rpwm, 150);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 150);
    analogWrite(dm4rpwm, 150);
    analogWrite(dm4lpwm, 0);
    value = 0;
  }
  if (value == 22) {  //analog R
    Serial.println("R kiri");
    analogWrite(dm1rpwm, 150);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 150);
    analogWrite(dm3rpwm, 150);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 150);
    value = 0;
  }
  if (value == 23) {  //analog R
    Serial.println("R bawah");
    analogWrite(dm1rpwm, 30);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 30);
    analogWrite(dm3rpwm, 30);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 30);
    value = 0;
  }
  if (value == 24) {  //analog R kanan bawah
    Serial.println("R atas");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 30);
    analogWrite(dm2rpwm, 30);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 30);
    analogWrite(dm4rpwm, 30);
    analogWrite(dm4lpwm, 0);
    value = 0;
  }

  if (value == 27) {  //analog berhenti
    //Serial.println("motor berhenti");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 0);
    // digitalWrite(dm1r_en, LOW);
    // digitalWrite(dm1l_en, LOW);
    // digitalWrite(dm2r_en, LOW);
    // digitalWrite(dm2l_en, LOW);
    // digitalWrite(dm3r_en, LOW);
    // digitalWrite(dm3l_en, LOW);
    // digitalWrite(dm4r_en, LOW);
    // digitalWrite(dm4l_en, LOW);
    // digitalWrite(dm5r_en, LOW);
    // digitalWrite(dm5l_en, LOW);
    // digitalWrite(dm6r_en, LOW);
    // digitalWrite(dm6l_en, LOW);
    // digitalWrite(dm7r_en, LOW);
    // digitalWrite(dm7l_en, LOW);
    value = 0;
  }
  //PROGRAM TOMBOL//
  
  //untuk memutar motor di pelontar
  //3 point 1
  if (value == 1) {
    Serial.println("x");
    countr5++;
    Serial.println("asas");
    if (countr5 == 1) {
      analogWrite(dm5rpwm, 0);
      analogWrite(dm5lpwm, 250);
      analogWrite(dm6rpwm, 0);
      analogWrite(dm6lpwm, 200);
    }
    if (countr5 == 2) {
      analogWrite(dm5rpwm, 0);
      analogWrite(dm5lpwm, 0);
      analogWrite(dm6rpwm, 0);
      analogWrite(dm6lpwm, 0);
      countr5 = 0;
    }
    value = 0;
  }
  //3 point 2
   if (value == 4) {
    Serial.println("segitiga");
    countr4++;
    Serial.println("segitiga");
    if (countr4 == 1) {
      analogWrite(dm5rpwm, 0);
      analogWrite(dm5lpwm, 250);
      analogWrite(dm6rpwm, 0);
      analogWrite(dm6lpwm, 180);
    }
    if (countr4 == 2) {
      analogWrite(dm5rpwm, 0);
      analogWrite(dm5lpwm, 0);
      analogWrite(dm6rpwm, 0);
      analogWrite(dm6lpwm, 0);
      countr4 = 0;
    }
    value = 0;
  }
  if (value == 3) {
    Serial.println("bulat");
    countr6++;
    Serial.println("bulat");
    if (countr6 == 1) {
      analogWrite(dm5rpwm, 0);
      analogWrite(dm5lpwm, 200);
      analogWrite(dm6rpwm, 0);
      analogWrite(dm6lpwm, 200);
    }
    if (countr6 == 2) {
      analogWrite(dm5rpwm, 0);
      analogWrite(dm5lpwm, 0);
      analogWrite(dm6rpwm, 0);
      analogWrite(dm6lpwm, 0);
      countr6 = 0;
    }
    value = 0;
  }
 
  
  //R1 tembak pelontar
  if (value == 7) {
    Serial.println("R1");
      digitalWrite(relay2, HIGH);
      delay(1000);
      digitalWrite(relay2, LOW);
      delay(500);
      analogWrite(dm5rpwm, 0);
      analogWrite(dm5lpwm, 0);
      analogWrite(dm6rpwm, 0);
      analogWrite(dm6lpwm, 0);
    value = 0;
  }
  // GERAKAN POWER WINDOWN
  //Button 1 dan 2
  int button11 = digitalRead(button1);
  int button22 = digitalRead(button2);
  // Serial.println(button11);
  // Serial.println(button22);

  if (button11 == LOW) {
    // Serial.println("lmitttt1");
    analogWrite(dm7rpwm, 0);
  }
  if (button22 == LOW) {
    // Serial.println("lmitttt22222222");
    analogWrite(dm7lpwm, 0);
  }
  if (value == 2) {
    Serial.println("kotak");
    countr5++;
    Serial.println("asas");
    if (countr5 == 1) {
      Serial.println("kotak");
      analogWrite(dm7rpwm, 0);
      analogWrite(dm7lpwm, 50);
    }

    if (countr5 == 2) {
      analogWrite(dm7rpwm, 50);
      analogWrite(dm7lpwm, 0);

      countr5 = 0;
    }
    value = 0;
  }

  //Drible bola
  if (value == 8) {

    Serial.println("L1");
      digitalWrite(relay3, LOW);
      digitalWrite(relay4, LOW);
      delay(100);
      digitalWrite(relay1, HIGH);
      // delay(50);
      
      delay(100);
      digitalWrite(relay1, LOW);
      delay(200);
      digitalWrite(relay3, HIGH);
      digitalWrite(relay4, HIGH);
      value = 0;
    }

  if (value == 6) {

    Serial.println("L2");
    countr9++;

    if (countr9 == 1) {

      digitalWrite(relay3, LOW);
      digitalWrite(relay4, LOW);

      value = 0;
    }
    if (countr9 == 2) {  // hidup

      
      digitalWrite(relay3, HIGH);
      digitalWrite(relay4, HIGH);
   
      countr9 = 0;
      value = 0;
    }
  }



  //############### MODE OTOMATIS ##############
  if (value == 5) {
    autoMode = true;
    autoState = 0;
    autoPreviousMillis = millis();
    value = 0;
  }

  if (autoMode) {
    unsigned long currentMillis = millis();

    if (autoState == 0) {
      analogWrite(dm7rpwm, 0);  // gripper keluar
      analogWrite(dm7lpwm, 50);
      Serial.println("gripper keluar");
      if (digitalRead(button2) == LOW) {
        analogWrite(dm7lpwm, 0);
        autoPreviousMillis = currentMillis;
        autoState = 1;
      }
    }

  //################ dribling otomatis #############

    else if (autoState == 1 && currentMillis - autoPreviousMillis >= stepDelay1) {
      Serial.println("gripper membuka");
      digitalWrite(relay1, HIGH); digitalWrite(relay3, HIGH); digitalWrite(relay4, HIGH);
      autoPreviousMillis = currentMillis;
      autoState = 2;
    }

    else if (autoState == 2 && currentMillis - autoPreviousMillis >= stepDelay2) {
      Serial.println("gripper menutup");
      digitalWrite(relay1, LOW); digitalWrite(relay3, LOW); digitalWrite(relay4, LOW);
      // analogWrite(dm7rpwm, 0);  // gripper masuk
      // analogWrite(dm7lpwm, 50);
      autoPreviousMillis = currentMillis;
      autoState = 3;
    }

  // ############# Ready to shoot ##############
    else if (autoState == 3 && currentMillis - autoPreviousMillis >= stepDelay3) {
      Serial.println("gripper masuk");
      analogWrite(dm7rpwm, 50);  // gripper masuk
      analogWrite(dm7lpwm, 0);
      if (digitalRead(button1) == LOW) {
        analogWrite(dm7rpwm, 0);
        autoPreviousMillis = currentMillis;
        autoState = 4;
      }
    }

    else if (autoState == 4 && currentMillis - autoPreviousMillis >= 1500) {
      Serial.println("gripper membuka");
      digitalWrite(relay1, LOW); digitalWrite(relay3, HIGH); digitalWrite(relay4, HIGH);
      autoPreviousMillis = currentMillis;
      autoState = 5;
    }

    else if (autoState == 5 && currentMillis - autoPreviousMillis >= 1000) {
      Serial.println("Gripper mnenutup");
      digitalWrite(relay1, LOW); digitalWrite(relay3, LOW); digitalWrite(relay4, LOW);
      // analogWrite(dm7rpwm, 50);
      // analogWrite(dm7lpwm, 0);
      autoPreviousMillis = currentMillis;
      autoState = 6;
    }

    else if (autoState == 6 && currentMillis - autoPreviousMillis >= stepDelay3) {
      Serial.println("gripper keluar untuk menembak");
      analogWrite(dm7rpwm, 0);  // gripper keluar
      analogWrite(dm7lpwm, 50);
      if (digitalRead(button2) == LOW) {
        analogWrite(dm7lpwm, 0);
        autoPreviousMillis = currentMillis;
        autoMode = false;
        autoState = 0;
      }
    }
  }
  // Serial.println("tes");

}

void bacaSerial() {
  if (Serial2.available()) {
    // Baca karakter yang masuk
    char c = Serial2.read();

    // Jika karakter bukan penanda baris baru, tambahkan ke string
    if (c != '\n') {
      dataMasuk += c;
    } 
    // Jika karakter adalah baris baru, berarti data sudah lengkap
    else {
      dataBaru = true;
    }
  }
}


