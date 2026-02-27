#include <Ps3Controller.h>

int player = 0;
int battery = 0;

void notify()
{
    //--- Digital cross/square/triangle/circle button events ---
    if( Ps3.event.button_down.cross ){
        Serial.println("Started pressing the cross button");
        
    }
    if( Ps3.event.button_up.cross )
        Serial.println("Released the cross button");

    if( Ps3.event.button_down.square )
        Serial.println("Started pressing the square button");
    if( Ps3.event.button_up.square )
        Serial.println("Released the square button");

    if( Ps3.event.button_down.triangle )
        Serial.println("Started pressing the triangle button");
    if( Ps3.event.button_up.triangle )
        Serial.println("Released the triangle button");

    if( Ps3.event.button_down.circle )
        Serial.println("Started pressing the circle button");
    if( Ps3.event.button_up.circle )
        Serial.println("Released the circle button");

    //--------------- Digital D-pad button events --------------
    //    if( Ps3.event.button_down.up )
    //        Serial.println("Started pressing the up button");
    //    if( Ps3.event.button_up.up )
    //        Serial.println("Released the up button");

    if( Ps3.event.button_down.right )
        Serial.println("Started pressing the right button");
    if( Ps3.event.button_up.right )
        Serial.println("Released the right button");

    //    if( Ps3.event.button_down.down )
    //        Serial.println("Started pressing the down button");
    //    if( Ps3.event.button_up.down )
    //        Serial.println("Released the down button");

    if( Ps3.event.button_down.left )
        Serial.println("Started pressing the left button");
    if( Ps3.event.button_up.left )
        Serial.println("Released the left button");

    //------------- Digital shoulder button events -------------
    if( Ps3.event.button_down.l1 )
        Serial.println("Started pressing the left shoulder button");
    if( Ps3.event.button_up.l1 )
        Serial.println("Released the left shoulder button");

    if( Ps3.event.button_down.r1 )
        Serial.println("Started pressing the right shoulder button");
    if( Ps3.event.button_up.r1 )
        Serial.println("Released the right shoulder button");

    //-------------- Digital trigger button events -------------
    if( Ps3.event.button_down.l2 )
        Serial.println("Started pressing the left trigger button");
    if( Ps3.event.button_up.l2 )
        Serial.println("Released the left trigger button");

    if( Ps3.event.button_down.r2 )
        Serial.println("Started pressing the right trigger button");
    if( Ps3.event.button_up.r2 )
        Serial.println("Released the right trigger button");

    //--------------- Digital stick button events --------------
    if( Ps3.event.button_down.l3 )
        Serial.println("Started pressing the left stick button");
    if( Ps3.event.button_up.l3 )
        Serial.println("Released the left stick button");

    if( Ps3.event.button_down.r3 )
        Serial.println("Started pressing the right stick button");
    if( Ps3.event.button_up.r3 )
        Serial.println("Released the right stick button");

    //---------- Digital select/start/ps button events ---------
    if( Ps3.event.button_down.select )
        Serial.println("Started pressing the select button");
    if( Ps3.event.button_up.select )
        Serial.println("Released the select button");

    if( Ps3.event.button_down.start )
        Serial.println("Started pressing the start button");
    if( Ps3.event.button_up.start )
        Serial.println("Released the start button");

    if( Ps3.event.button_down.ps )
        Serial.println("Started pressing the Playstation button");
    if( Ps3.event.button_up.ps )
        Serial.println("Released the Playstation button");


    //---------------- Analog stick value events ---------------
  if( abs(Ps3.event.analog_changed.stick.lx) + abs(Ps3.event.analog_changed.stick.ly) > 2 ){
      Serial.print("Moved the left stick:");
      Serial.print(" x="); Serial.print(Ps3.data.analog.stick.lx, DEC);
      Serial.print(" y="); Serial.print(Ps3.data.analog.stick.ly, DEC);
      Serial.println();    
   }

    // analog kanan
      if(Ps3.data.analog.stick.ry < -100 &&( Ps3.data.analog.stick.rx > -50 && Ps3.data.analog.stick.rx < 50)){
         Serial.println("maju");
         Serial2.write(24);
      }

      if(Ps3.data.analog.stick.ry > 100 &&( Ps3.data.analog.stick.rx > -50 && Ps3.data.analog.stick.rx < 50)){
         Serial.println("mundur");
         Serial2.write(23);
      }

      if(Ps3.data.analog.stick.rx < -100 &&( Ps3.data.analog.stick.ry > -50 && Ps3.data.analog.stick.ry < 50)){
         Serial.println("kiri");
          Serial2.write(22);
      }

        if(Ps3.data.analog.stick.rx > 100 &&( Ps3.data.analog.stick.ry > -50 && Ps3.data.analog.stick.ry < 50)){
         Serial.println("kanan");
         Serial2.write(21);
      }

       if (Ps3.data.analog.stick.ry < -100 && Ps3.data.analog.stick.rx < -100){
        Serial.println("serong kiri atas");
        Serial2.write(20);
        }

       if (Ps3.data.analog.stick.ry < -100 && Ps3.data.analog.stick.rx > 100){
        Serial.println("serong kanan atas");
         Serial2.write(19);
        }
       if (Ps3.data.analog.stick.ry > 100 && Ps3.data.analog.stick.rx > 100){
        Serial.println("serong kanan bawah");
         Serial2.write(18);
        }

       if (Ps3.data.analog.stick.ry > 100 && Ps3.data.analog.stick.rx < -100){
        Serial.println("serong kiri bawah");
        Serial2.write(17);
        }
        
   // analog kanan

    if(Ps3.data.analog.stick.ly < -100){
         Serial.println("maju");
         Serial2.write(16);
      }

        if(Ps3.data.analog.stick.ly > 100){
         Serial.println("mundur");
         Serial2.write(15);
      }

      if(Ps3.data.analog.stick.lx < -100){
         Serial.println("kiri");
         Serial2.write(14);
      }

        if(Ps3.data.analog.stick.lx > 100){
         Serial.println("kanan");
         Serial2.write(13);
      }


      ///######### test test dua mode

          if((Ps3.data.analog.stick.ly < -50) && (Ps3.data.analog.stick.ly > -99)){
         Serial.println("maju pelannnnnn");
         Serial2.write(1116);
      }

        if((Ps3.data.analog.stick.ly > 50) && (Ps3.data.analog.stick.ly < 99)){
         Serial.println("mundur pelannnnnn");
         Serial2.write(1115);
      }

      if((Ps3.data.analog.stick.lx < -50) && (Ps3.data.analog.stick.lx > -99)){
         Serial.println("kiri pelannnnnn");
         Serial2.write(1114);
      }

        if((Ps3.data.analog.stick.lx > 50) && (Ps3.data.analog.stick.lx < 99)){
         Serial.println("kanan pelannnnnn");
         Serial2.write(1113);
      }
      if((Ps3.data.analog.stick.lx > -90) && (Ps3.data.analog.stick.lx < 90) && (Ps3.data.analog.stick.rx > -90) && (Ps3.data.analog.stick.rx < 90) && (Ps3.data.analog.stick.ly > -90) && (Ps3.data.analog.stick.ly < 90) && (Ps3.data.analog.stick.ry > -90) && (Ps3.data.analog.stick.ry < 90)) {
         //Serial.println("berhenti jooo");
         Serial2.write(27);
         Serial.println("1212");
       }

      
   //--------------- Analog D-pad button events ----------------
  if( abs(Ps3.event.analog_changed.stick.lx) > 130){
     Serial.print("analog:");
  }
      
   
    //   if( abs(Ps3.event.analog_changed.button.up) ){
    //       Serial.print("Pressing the up button: ");
    //       Serial.println(Ps3.data.analog.button.up, DEC);
    //        Serial2.write(12);
    //   }

 if( abs(Ps3.event.button_down.up) ){
       Serial.print("Pressing the atas button: ");
       Serial.println(Ps3.data.analog.button.up, DEC);
        Serial2.write(12);
   }

 if( abs(Ps3.event.button_up.up) ){
       Serial.print("lepas up ");
       Serial.println(Ps3.data.analog.button.up, DEC);
        Serial2.write(112);
   }


   if( abs(Ps3.event.analog_changed.button.right) ){
       Serial.print("Pressing the right button: ");
       Serial.println(Ps3.data.analog.button.right, DEC);
        Serial2.write(11);
   }

   if( abs(Ps3.event.button_up.right) ){
       Serial.print("kann up");
       Serial.println(Ps3.data.analog.button.right, DEC);
        Serial2.write(113);
   }

   if( abs(Ps3.event.button_down.down) ){
       Serial.print("Pressing the down button: ");
       Serial.println(Ps3.data.analog.button.down, DEC);
        Serial2.write(10);
   }

    if( abs(Ps3.event.button_up.down) ){
       Serial.print("lepas up ");
       Serial.println(Ps3.data.analog.button.up, DEC);
        Serial2.write(110);
   }

   if( abs(Ps3.event.analog_changed.button.left) ){
       Serial.print("Pressing the left button: ");
       Serial.println(Ps3.data.analog.button.left, DEC);
        Serial2.write(9);
   }

   if( abs(Ps3.event.button_up.left) ){
       Serial.print("kiri up");
       Serial.println(Ps3.data.analog.button.left, DEC);
        Serial2.write(90);
   }

   //---------- Analog shoulder/trigger button events ----------
   if( abs(Ps3.event.button_down.l1)){
       Serial.print("Pressing the left shoulder button: ");
       Serial.println(Ps3.data.analog.button.l1, DEC);
       Serial2.write(8);
   }

   if( abs(Ps3.event.button_down.r1) ){
       Serial.print("Pressing the right shoulder button: ");
       Serial.println(Ps3.data.analog.button.r1, DEC);
       Serial2.write(7);
   }

   if( abs(Ps3.event.button_down.l2) ){
       Serial.print("Pressing the left trigger button: ");
       Serial.println(Ps3.data.analog.button.l2, DEC);
       Serial2.write(6);
   }

   if( abs(Ps3.event.button_down.r2) ){
       Serial.print("Pressing the right trigger button: ");
       Serial.println(Ps3.data.analog.button.r2, DEC);
       Serial2.write(5);
   }                                                                                                                                                                                                                                                                                                                                             

   //---- Analog cross/square/triangle/circle button events ----
   if( abs(Ps3.event.button_down.triangle)){
       Serial.print("Pressing the triangle button: ");
       Serial.println(Ps3.data.analog.button.triangle, DEC);
       Serial2.write(4);
   }

   if( abs(Ps3.event.button_up.triangle)){
       Serial.print("lepas triangles: ");
       Serial.println(Ps3.data.analog.button.triangle, DEC);
       Serial2.write(44);
   }

   if( abs(Ps3.event.button_down.circle) ){
       Serial.print("Pressing the circle button: ");
       Serial.println(Ps3.data.analog.button.circle, DEC);
       Serial2.write(3);
   }

   if( abs(Ps3.event.button_down.cross) ){
       Serial.print("Pressing the cross button: ");
       Serial.println(Ps3.data.analog.button.cross, DEC);
       Serial2.write(1);
       
   }

   if( abs(Ps3.event.button_down.square) ){
       Serial.print("Pressing the square button: ");
       Serial.println(Ps3.data.analog.button.square, DEC);
       Serial2.write(2);
   }

   if( abs(Ps3.event.button_up.square) ){
       Serial.print("Pressing the square button: ");
       Serial.println(Ps3.data.analog.button.square, DEC);
       Serial2.write(222);
   }
   //---------------------- Battery events ---------------------
    if( battery != Ps3.data.status.battery ){
        battery = Ps3.data.status.battery;
        Serial.print("The controller battery is ");
        if( battery == ps3_status_battery_charging )      Serial.println("charging");
        else if( battery == ps3_status_battery_full )     Serial.println("FULL");
        else if( battery == ps3_status_battery_high )     Serial.println("HIGH");
        else if( battery == ps3_status_battery_low)       Serial.println("LOW");
        else if( battery == ps3_status_battery_dying )    Serial.println("DYING");
        else if( battery == ps3_status_battery_shutdown ) Serial.println("SHUTDOWN");
        else Serial.println("UNDEFINED");
    }

}

void onConnect(){
    Serial.println("Connected.");
}

void onDisconnect() {
  Serial.println("PS3 disconnected");
  // Kirim sinyal ke Mega agar motor mati
  Serial2.write(104); // contoh kode "matikan motor"
}

void setup()
{
    Serial.begin(115200);
    Serial2.begin(115200, SERIAL_8N1, 16,17); 

    Ps3.attach(notify);
    Ps3.attachOnConnect(onConnect);
    Ps3.attachOnDisconnect(onDisconnect);
    Ps3.begin("00:19:1d:00:00:01");//stiknya feri
    //    

    Serial.println("Bismilla Nanopa juara");
}

void loop()
{
    if(!Ps3.isConnected())
        return;

    //-------------------- Player LEDs -------------------
    Serial.print("Bismilla Nanopa 02 juara"); Serial.println(player, DEC);
    Ps3.setPlayer(player);

    player = 1;
    if(player > 10) player = 0;


    //------ Digital cross/square/triangle/circle buttons ------
    if( Ps3.data.button.cross && Ps3.data.button.down )
        Serial.println("Pressing both the down and cross buttons");
    if( Ps3.data.button.square && Ps3.data.button.left )
        Serial.println("Pressing both the square and left buttons");
    if( Ps3.data.button.triangle && Ps3.data.button.up )
        Serial.println("Pressing both the triangle and up buttons");
    if( Ps3.data.button.circle && Ps3.data.button.right )
        Serial.println("Pressing both the circle and right buttons");

    if( Ps3.data.button.l1 && Ps3.data.button.r1 )
        Serial.println("Pressing both the left and right bumper buttons");
    if( Ps3.data.button.l2 && Ps3.data.button.r2 )
        Serial.println("Pressing both the left and right trigger buttons");
    if( Ps3.data.button.l3 && Ps3.data.button.r3 )
        Serial.println("Pressing both the left and right stick buttons");
    if( Ps3.data.button.select && Ps3.data.button.start )
        Serial.println("Pressing both the select and start buttons");

    delay(2000);
}
