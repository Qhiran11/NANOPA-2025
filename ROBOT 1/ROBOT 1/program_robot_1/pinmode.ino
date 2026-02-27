void pinMode1(){

   //driver motor1
  pinMode(dm1rpwm, OUTPUT);
  pinMode(dm1lpwm, OUTPUT);
  pinMode(dm1r_en, OUTPUT);
  pinMode(dm1l_en, OUTPUT);

  //driver motor2

  pinMode(dm2rpwm, OUTPUT);
  pinMode(dm2lpwm, OUTPUT);
  pinMode(dm2r_en, OUTPUT);
  pinMode(dm2l_en, OUTPUT);

  //driver motor3
  pinMode(dm3rpwm, OUTPUT);
  pinMode(dm3lpwm, OUTPUT);
  pinMode(dm3r_en, OUTPUT);
  pinMode(dm3l_en, OUTPUT);

  //driver motor4
  pinMode(dm4rpwm, OUTPUT);
  pinMode(dm4lpwm, OUTPUT);
  pinMode(dm4r_en, OUTPUT);
  pinMode(dm4l_en, OUTPUT);

  //driver motor 5
  pinMode(dm5rpwm, OUTPUT);
  pinMode(dm5lpwm, OUTPUT);
  pinMode(dm5r_en, OUTPUT);
  pinMode(dm5l_en, OUTPUT);

  //driver motor 6
  pinMode(dm6rpwm, OUTPUT);
  pinMode(dm6lpwm, OUTPUT);
  pinMode(dm6r_en, OUTPUT);
  pinMode(dm6l_en, OUTPUT);
  
  //driver motor 7
  pinMode(dm7rpwm, OUTPUT);
  pinMode(dm7lpwm, OUTPUT);
  pinMode(dm7r_en, OUTPUT);
  pinMode(dm7l_en, OUTPUT);

  //pin button
  pinMode (button1,  INPUT_PULLUP);
  pinMode (button2,  INPUT_PULLUP);
 
//rELAY PIN
  pinMode(relay1, OUTPUT);
  pinMode(relay2, OUTPUT);
  pinMode(relay3, OUTPUT);
  pinMode(relay4, OUTPUT);

  digitalWrite(dm1r_en, HIGH);
  digitalWrite(dm1l_en, HIGH);
  digitalWrite(dm2r_en, HIGH);
  digitalWrite(dm2l_en, HIGH);
  digitalWrite(dm3r_en, HIGH);
  digitalWrite(dm3l_en, HIGH);
  digitalWrite(dm4r_en, HIGH);
  digitalWrite(dm4l_en, HIGH);
  digitalWrite(dm5r_en, HIGH);
  digitalWrite(dm5l_en, HIGH);
  digitalWrite(dm6r_en, HIGH);
  digitalWrite(dm6l_en, HIGH);
  digitalWrite(dm7r_en, HIGH);
  digitalWrite(dm7l_en, HIGH);
  
}

void motorHigh(){
  digitalWrite(dm1r_en, HIGH);
  digitalWrite(dm1l_en, HIGH);
  digitalWrite(dm2r_en, HIGH);
  digitalWrite(dm2l_en, HIGH);
  digitalWrite(dm3r_en, HIGH);
  digitalWrite(dm3l_en, HIGH);
  digitalWrite(dm4r_en, HIGH);
  digitalWrite(dm4l_en, HIGH);
  digitalWrite(dm5r_en, HIGH);
  digitalWrite(dm5l_en, HIGH);
  digitalWrite(dm6r_en, HIGH);
  digitalWrite(dm6l_en, HIGH);
  digitalWrite(dm7r_en, HIGH);
  digitalWrite(dm7l_en, HIGH);
}