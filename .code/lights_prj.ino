#include <esp_sleep.h>
#include "driver/gpio.h"
#include <Arduino.h>

#include <WiFi.h>
#include <esp_now.h>

//ble here is


//wifi
const char alphabet[] = "0123456789ABCDEFGHIGKLMNOPQRSTUVWXYZ.";

bool enabled_wifi = 1;

volatile bool resend = 0;
volatile bool valid = 0;
bool r_av = 1;
volatile int cmd = 0;
int l_iter = 0;

String cmd_1 = "";
String cmd_2 = "";

int cmd1_l = 0;
int cmd2_l = 0;

int spec_s = 0;

bool f_sh = 0;
int sh_cmd1 = 0;
int sh_cmd2 = 0;

bool pkt_mode = 0;
bool pkt_st = 0;

String cb = "";
int cb_iter = 0;
int cb_iter1 = 0;
uint8_t cb_len = 0;

bool wifi_is_sleeping = 0;

uint8_t getway_mac_beta[] = {0x1C, 0xDB, 0xD4, 0x34, 0xAB, 0x18};

void Data_recv(const esp_now_recv_info *info, const uint8_t *data, int len){
  uint8_t value;
  memcpy(&value, data, 1);
  //Serial.print("data recv ");
  
  //Serial.println(value);
  if (value == 0){
    valid = 0;
    //Serial.println("Fail");
  }else if(value == 1){
    valid = 1;
  }else if(value == 90 || value == 91){
    cmd = value;
  }else{
    cmd = value;
    resend = 1;
  }
  //Serial.print("resend ");
  //Serial.println(resend);
}

void OnDataSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
  r_av = 1;
  //Serial.print("Send Status: ");
  //Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}


//led values
double v1 = 0.2;
double v2 = 255;

double v3 = 1;

double v3a = 0;
double v3b = 0;

int ref = 0;

int mode = 0;

bool mix = 1;

int ch_in_s = 60;

unsigned long l_time = 0;

int current_time_setting = 0;

bool debug = 0;

bool buttery_is_dying_soon = 0;

uint8_t idx = 0;

bool on_boot_p = 0;


RTC_DATA_ATTR int from_to_arr[6] = {3, 4, 5, 1, 0, 0};

RTC_DATA_ATTR int time_to_s = 11;
RTC_DATA_ATTR int time_to_w = 13;

String logs = "";



RTC_DATA_ATTR char logBuffer[2048];  // максимум 256 символов
RTC_DATA_ATTR int logLen = 0;       // сколько реально занято





//save these guys jou
RTC_DATA_ATTR double v1_s; 
RTC_DATA_ATTR double v2_s;  

RTC_DATA_ATTR double mix_s;

RTC_DATA_ATTR int ch_in_s_s = 15;

RTC_DATA_ATTR int mode_s;

RTC_DATA_ATTR bool first_boot = 1;

RTC_DATA_ATTR int battr_sens = 2.5;

RTC_DATA_ATTR int speed_s;

int speed = 0.006;

void setup() {
  //Serial.begin(115200);

    //Wifi
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    //Serial.println("ESP-NOW init failed");
    return;
  }else{
    //Serial.println("Esp Now preapaired!");
  }

  
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, getway_mac_beta, 6);
  peerInfo.channel = 0;       // 0 = current WiFi channel
  peerInfo.encrypt = false;   // no ESP-NOW encryption

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    //Serial.println("Failed to add peer");
    return;
  }

  esp_now_register_recv_cb(Data_recv);
  esp_now_register_send_cb(OnDataSent);

  WiFi.setSleep(true);

  //Wifi ends

  unsigned long start_time = millis();

  int m = messure();
  logs += "messures battery on boot "+String(m)+"%\n";

  if(m <= 50){
    enabled_wifi = 0;
  }

  if (logLen != 0){
    logBuffer[logLen] = '\0';
    logs = String(logBuffer);
  }

  // now load them
  if(first_boot == 0){
    v1 = v1_s; 
    v2 = v2_s;

    mix = mix_s;

    ch_in_s = ch_in_s_s ;

    mode = mode_s;

    speed = speed_s;

  }


  //wifi
  //lighting diode setup
  ledcAttach(2, 5000, 8);
  ledcAttach(1, 5000, 8);
  ledcAttach(0, 5000, 8);

  pinMode(20, OUTPUT);
  pinMode(3, INPUT);

  

}



void loop() {
  //if(millis() % 1000 * 60 * 60 == 0){
  //  mode = 7;
  //  v3 = v2;
  //}

  if(millis() >= 1000 * 60 * 60 * 2.5){
    enabled_wifi = 0;
  }

  if(enabled_wifi){
    if(valid){
      if(!pkt_mode){
        switch (cmd) {
          case 2:
            cb = String(messure());
            break;
          case 3:
            mode = 6;
            break;
          case 4:
            mode = 0;
            //Serial.println("ch");
            break;
          case 5:
            if(mix == 1){
              mix = 0;
              cb = "OFF";
            }else if(mix == 0){
              mix = 1;
              cb = "ON";
            }
            break;
          case 6:{
            pkt_mode = 1;
            pkt_st = 1;
            cmd_1 = "";
            cmd_2 = "";
            break;
          }
          case 8:{
            cb = logs;
            break;
          }
        }
      }
    if(pkt_mode){
      if (!pkt_st){
        cmd -= 4;
      switch (l_iter) {
        case(0):{
          cmd1_l = cmd;
          //Serial.println("cmd1_l");
          //Serial.println(cmd1_l);
          
          l_iter++;
          break;
        }
        case(1):{
          cmd2_l = cmd;
          //Serial.println("cmd2_l");
          //Serial.println(cmd2_l);
          
          l_iter++;
          break;
        }
        case(2):{
          cmd_1 += alphabet[cmd];
          //Serial.print("letter ");
          //Serial.println(alphabet[cmd]);
          
          cmd1_l--;
          if(cmd1_l <= 0){
            l_iter++;
          }
          //Serial.println(cmd_1);
          
          break;
        }
        case(3):{
          
          cmd_2 += alphabet[cmd];

          cmd2_l--;
          if(cmd2_l <= 0){
            l_iter++;
          }
          //Serial.println("cmd2");
          //Serial.println(cmd_2);
        }
        case(4):{
          //Serial.println("out");
          //Serial.println(cmd_2);
          //Serial.println(cmd_1);
          
          if(cmd_1 == "V1"){
              v1 = cmd_2.toFloat();
              logs += "changed v1 to"+cmd_2+"\n";
          }else if(cmd_1 == "MODE"){
              mode = cmd_2.toInt();
              logs += "changed mode to"+cmd_2+"\n";
              
          }else if(cmd_1 == "CHANGE"){
              ch_in_s = cmd_2.toInt();
              logs += "changed mix time to change to"+cmd_2+"\n";
          }else if(cmd_1 == "CURRTM"){
              current_time_setting = cmd_2.toInt() * 1000 * 60;
              logs += "changed current time to"+cmd_2+"\n";
          }else if(cmd_1 == "V2"){
              v2 = cmd_2.toInt();
              logs += "changed v2"+cmd_2+"\n";
          }else if(cmd_1 == "DEBUG"){
              debug = cmd_2 == "1";
              logs += "changed debug to "+cmd_2+"\n";
          }else if(cmd_1 == "FIRSTBOOT"){
              first_boot = cmd_2 == "1";
              logs += "changed first boot to "+cmd_2+"\n";
          }else if(cmd_1 == "SLEEPTIME"){
              time_to_s = cmd_2.toInt();
              logs += "changed sleep time to "+cmd_2+"\n";
          }else if(cmd_1 == "WORKTIME"){
              time_to_w = cmd_2.toInt();
              logs += "changed work time to"+cmd_2+"\n";
          }else if(cmd_1 == "CHSH"){
              if(f_sh){
                sh_cmd1 = cmd_2.toInt();
              }else{
                
                from_to_arr[sh_cmd1] = cmd_2.toInt();
                
                logs += "changed shedule "+String(sh_cmd1)+" "+cmd_2+"\n";
              }
          }else if(cmd_1 == "CLSLOG"){

              logs = "logs cleared\n";
          }else if(cmd_1 == "BATTSENS"){
              battr_sens = cmd_2.toInt();
              logs += "changed bat. sens."+cmd_2+"\n";
          }else if(cmd_1 == "SPEED"){
              speed = cmd_2.toFloat();
              logs += "changed speed to "+cmd_2+"\n";
          }
          pkt_mode = 0;
          l_iter = 0;

          break;
        }
      }
    }
    pkt_st = 0;
    }
    //Serial.println(pkt_mode);
    //Serial.print("cmd ");
    //Serial.println(cmd);
    //Serial.print("iter ");
    //Serial.println(l_iter);
    //Serial.print("iter ");
    //Serial.println(l_iter);
    valid = 0;
    


    }
    
    if(resend == 1){

      esp_now_send(getway_mac_beta, (uint8_t*)&cmd, sizeof(cmd));
      //Serial.println("sending back");
      resend = 0;
    }

    if(cb != "" && cmd == 90 && !resend && true == false){
      delay(100);
      switch (cb_iter) {
      case(0):{
        
        uint8_t idx1 = cb.length() + 4;
        esp_now_send(getway_mac_beta, &idx1, sizeof(idx1)); // ✅ 1 byte
        //Serial.print("cb_len ");
        //Serial.println(cb_len);

        cb_iter++;
        cmd = 91;
        break;
      }
      case(1):{
        
        //Serial.println(cb);
        for(int i = 0; i <= 37; i++){
          if(cb[cb_iter1] == alphabet[i]){
            idx = i+4;
            esp_now_send(getway_mac_beta, &idx, sizeof(idx)); // 1 byte

            //Serial.print("cb_letter ");
            //Serial.print(cb[idx]);
            //Serial.println(alphabet[i]);
          }
        }
        
        cb_iter1++;
        if(cb_iter1 >= cb_len){
          cb = "";
          cb_iter = 0;
          cb_len = 0;
          cb_iter1 = 0;

          //Serial.println("end");
        }
        cmd = 91;
        break;
      }
      }

      
    }
  }else{
    if(!wifi_is_sleeping){
      WiFi.mode(WIFI_OFF);
      wifi_is_sleeping = 1;
    }
  }
 

  //light diode////////////////////////////////////////////////////////////////////////////////
  if(millis()%10 == 0 && mode <= 2){
    v3 += 0.006;
    
  }
  if(v3 >= 180){
    v3 = 0;
  }

  if (mix){
    if(millis() % (ch_in_s*1000) == 0 && l_time != millis() && mode < 3){
      mode += 1;
      if (mode >= 3){
        mode = 0;
      }
      if(mode == 1){
        v3a = 0;
        v3b = 0;
      }

      if(mode == 0){
        v3a = 0;
        v3b = 0;
        v3 = 0;
      }
      ref = 0;

      l_time = millis();

      mode = from_to_arr[mode-1];
      //Serial.println(mode);
    }
  }

  switch (mode) {
    case 0:
      {
        //Serial.println(v3);
        ledcWrite(2,(((cos(v3)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) );
        ledcWrite(1,(((cos(v3+60)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) );
        ledcWrite(0,(((cos(v3+120)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) );
        break;
      }
    case 1:
      {
        //Serial.println(v3);
        ledcWrite(2,(((cos(v3)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) );
        ledcWrite(1,(((cos(v3)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) );
        ledcWrite(0,(((cos(v3)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) );
        break;
      }
    case 2:
      {
      
        ledcWrite(2,v2 );
        ledcWrite(1,v2 );
        ledcWrite(0,v2 );
        break;
      }
    // if we are changing
    case 3: // from 0 to 1
      {
        if(millis()%10 == 0){
          v3a += 0.06;
          if(v3a >= 1){
            mode = from_to_arr[3];
            v3a = 1;
            
          }
        }
        //mode = from_to_arr[3];
        ref = ((cos(v3)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2;

        ledcWrite(1,std::lerp((((cos(v3)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2), (((cos(v3+60)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2), v3a));
        ledcWrite(0,std::lerp((((cos(v3)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2), (((cos(v3+120)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2), v3a));

        
        
        break;
      }
    case 4: // from 1 to 2
      {
        if(millis()%10 == 0){
          v3a += 0.06;
          if(v3a >= 1){
            mode = from_to_arr[4];
            v3a = 1;
            
          }
        }
        //mode = from_to_arr[3];
        ref = ((cos(v3)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2;

        ledcWrite(1,std::lerp((((cos(v3+60)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2), (((cos(v3)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2), v3a));
        ledcWrite(0,std::lerp((((cos(v3+120)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2), (((cos(v3)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2), v3a));

        
        
        break;
      }
    case 5: // from 2 to 0
      {
        //Serial.println(floor(((sin(v3a)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2));
        //Serial.print("   ");
        //Serial.print(floor(((sin(v3+60)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2));
        
        ledcWrite(1,(((sin(v3a)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) );
        ledcWrite(0,(((sin(v3b)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) );

        if (floor(((sin(v3a)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) == floor(((sin(v3+60)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) && floor(((sin(v3b)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) == floor(((sin(v3+120)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2)){
          
          mode = from_to_arr[5];
        }
        if(floor(((sin(v3a)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) != floor(((sin(v3+60)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2)){
          if(millis()%10 == 0){
            v3a += 0.006;
        
        }
        }
        if(floor(((sin(v3b)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2) != floor(((sin(v3+120)) *(v1 * (v2/2) ))-(v1 * (v2/2) )+v2)){
          if(millis()%10 == 0){
            v3b += 0.006;
        
        }
        }
        break;
      }
    case 6:
      {
        ledcWrite(2,0 );
        ledcWrite(1,0 );
        ledcWrite(0,0 );
        break;
    }
    case 7:
      {
        if(millis()%10 == 0){
          v3 += speed;
        
        }
        

        ledcWrite(2,v3 );
        ledcWrite(1,v3 );
        ledcWrite(0,v3 );
        break;

        if(v3 == 0){
          mode = 0;
        }
    }
  }

  if(debug){
    if(millis() >= time_to_w * 1000){go_asleep();}
  }else{
    if (first_boot == 1){
      if(millis()+(current_time_setting * 1000 * 60) >= (time_to_w * 1000ULL * 60ULL * 60ULL)-2000ULL){go_asleep();} // that means if time to work will be 12 we will sleep 12hours and on first boot we will start from time that I setup be hands in minutes right??
    }else{
      if(millis() >= time_to_w * 1000ULL * 60ULL * 60ULL){go_asleep();} //working time
    }
  }

  //if (millis() >= 10 * 1000){
  //  go_asleep();
  //}
}

int messure(){ // u mena tri batariki podrubleni k deliteli paralelno vse batareiki po 5v
  const int samples = 50;
  float adc = 0;

  digitalWrite(20,  1); // transistor 
  for (int i = 0; i < samples; i++) {
    adc += analogRead(3);
  }
  digitalWrite(20,  0);

  adc /= samples;

  float voltage = adc * 3.3 / 4095.0;
  voltage *= 2.0;  // делитель 47k/47k

  const float BAT_EMPTY = battr_sens;
  const float BAT_FULL  = 4.15;

  float percent = (voltage - BAT_EMPTY) / (BAT_FULL - BAT_EMPTY) * 100.0;

  if (percent < 0) percent = 0;

  return (int)percent;
}

void addLog(const char* msg) {
    int msgLen = strlen(msg);
    if (logLen + msgLen + 1 >= 2048) {
        // если переполнение, можно сдвинуть буфер или просто обрезать старые
        logLen = 0; // самый простой вариант: сброс
    }
    strcpy(&logBuffer[logLen], msg);
    logLen += msgLen;
    logBuffer[logLen++] = '\n';
    logBuffer[logLen] = '\0';
}

void save_nessessary_items(){
    v1_s = v1; 
    v2_s = v2; 

    ch_in_s_s = ch_in_s;

    mix_s = mix;

    mode_s = mode;

    speed_s = speed;
}

void go_asleep(){


  save_nessessary_items();

  logs += "saving nessasery data" + String(mode) +" "+ String(v1) +" "+ String(mix) + "\n";
  
  //while(v3-0.09 >= 0){
  //  if(millis()%10 == 0){
  //    v3 -= 0.09;
  //  }
  //  ledcWrite(2, v3);
  //  ledcWrite(1, v3);
  //  ledcWrite(0, v3);
  //}
  
  ledcWrite(2, 0);
  ledcWrite(1, 0);
  ledcWrite(0, 0);
  digitalWrite(2, 0);
  delay(2000);

  first_boot = 0;

  int m = messure();
  logs += "messures battery on reboot "+String(m)+"% \n";

  addLog(logs.c_str());

  digitalWrite(2, 0);
  gpio_hold_en(GPIO_NUM_2);
  if(debug == false){
    esp_sleep_enable_timer_wakeup((time_to_s) * 60 * 60 * 1000000ULL); // in real hours time to sleep is set to 12 we 
  }
  if(debug == true){
    esp_sleep_enable_timer_wakeup(time_to_s * 1000000ULL); // in sek in test
  }
  esp_deep_sleep_start(); // C3: deep sleep == hibernation если отключить RAM
  
}
