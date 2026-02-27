int value = 0;
int countr7 = 0;
int countr5 = 0;
int countr8 = 0;
int countr9 = 0;
int countr6 = 0;
int countr4 = 0;

unsigned long lastSerialTime = 0;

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
int dm6rpwm = 4;
int dm6lpwm = 5;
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


void setup() {
  Serial.begin(115200);
  Serial2.begin(115200);

  pinMode1();
}
//PROGRAM ANALOG
void loop() {
  if (Serial2.available()) {
    value = Serial2.read();
  }
  lastSerialTime = millis();

  if (millis() - lastSerialTime > 1000) {
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 0);
  }
  // Serial2.flush();
  Serial2.println(value);
  //Analog kiri (kanan,kiri,mundur,maju)
  if (value == 13) {
    Serial.println("kanan");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 175);
    analogWrite(dm2rpwm, 180);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 215);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 220);
    analogWrite(dm4lpwm, 0);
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
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 200);
    value = 0;
  }
  if (value == 15) {
    Serial.println("mundur");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 225);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 215);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 175);
    analogWrite(dm4rpwm, 170);
    analogWrite(dm4lpwm, 0);
    value = 0;
  }
  if (value == 16) {
    Serial.println("maju");
    analogWrite(dm1rpwm, 165);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 170);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 170);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 225);
    value = 0;
  }

//########## mode pelan
if (value == 1113) {
    Serial.println("kanan pelan");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 115);
    analogWrite(dm2rpwm, 120);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 155);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 160);
    analogWrite(dm4lpwm, 0);
    value = 0;
  }
  if (value == 1114) {
    Serial.println("kiri pelan");
    analogWrite(dm1rpwm, 140);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 140);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 140);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 140);
    value = 0;
  }
  if (value == 1115) {
    Serial.println("mundur pelan");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 165);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 155);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 115);
    analogWrite(dm4rpwm, 110);
    analogWrite(dm4lpwm, 0);
    value = 0;
  }
  if (value == 1116) {
    Serial.println("maju pelan");
    analogWrite(dm1rpwm, 105);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 110);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 110);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 165);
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
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 150);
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
    analogWrite(dm4rpwm, 150);
    analogWrite(dm4lpwm, 0);
    value = 0;
  }

  if (value == 23) {  //analog R
    Serial.println("R bawah");
    analogWrite(dm1rpwm, 0);
    analogWrite(dm1lpwm, 50);
    analogWrite(dm2rpwm, 50);
    analogWrite(dm2lpwm, 0);
    analogWrite(dm3rpwm, 0);
    analogWrite(dm3lpwm, 50);
    analogWrite(dm4rpwm, 0);
    analogWrite(dm4lpwm, 50);
    value = 0;
  }

  if (value == 24) {  //analog R kanan bawah
    Serial.println("R atas");
    analogWrite(dm1rpwm, 50);
    analogWrite(dm1lpwm, 0);
    analogWrite(dm2rpwm, 0);
    analogWrite(dm2lpwm, 50);
    analogWrite(dm3rpwm, 50);
    analogWrite(dm3lpwm, 0);
    analogWrite(dm4rpwm, 50);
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
    value = 0;
  }

  if (value == 104) {  // stik terputus
    //Serial.println("motor berhenti");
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
  //PROGRAM TOMBOL//

  //untuk memutar motor di pelontar
  //3 point 1
  if (value == 1) {
    Serial.println("x");
    countr5++;
    Serial.println("asas");
    if (countr5 == 1) {
      analogWrite(dm5rpwm, 0);
      analogWrite(dm5lpwm, 255);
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
      analogWrite(dm5lpwm, 160);
      analogWrite(dm6rpwm, 0);
      analogWrite(dm6lpwm, 75);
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
      analogWrite(dm5lpwm, 100);
      analogWrite(dm6rpwm, 0);
      analogWrite(dm6lpwm, 60);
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
  //1 point



  //R1 tembak pelontar
  if (value == 7) {
    Serial.println("R1");
    countr7++;
    Serial.println("R1");
    if (countr7 == 1) {
      digitalWrite(relay3, HIGH);
      delay(1000);
      digitalWrite(relay3, LOW);
    }

    if (countr7 == 2) {
      digitalWrite(relay3, HIGH);
      delay(1000);
      digitalWrite(relay3, LOW);

      countr7 = 0;
    }
    value = 0;
  }
  // GERAKAN POWER WINDOWN
  //Button 1 dan 2
  int button11 = digitalRead(button1);
  int button22 = digitalRead(button2);

  //   Serial.print("11111111    :");
  // Serial.println(button11);
  //     Serial.print("22222     :");
  // Serial.println(button22);

  // delay(1000);


  if (button11 == LOW) {
    // Serial.println("lmitttt1");
    analogWrite(dm7rpwm, 0);
  }
  if (button22 == LOW) {

    analogWrite(dm7lpwm, 0);
  }
  if (value == 2) {
    Serial.println("kotak");
    countr5++;
    Serial.println("asas");
    if (countr5 == 1) {
      Serial.println("kotak");
      analogWrite(dm7rpwm, 0);
      analogWrite(dm7lpwm, 200);
    }

    if (countr5 == 2) {
      analogWrite(dm7rpwm, 255);
      analogWrite(dm7lpwm, 0);

      countr5 = 0;
    }
    value = 0;
  }
}