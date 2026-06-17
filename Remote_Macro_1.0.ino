#include <BleKeyboard.h>
#include <IRrecv.h>
#include <IRremoteESP8266.h>
#include <IRutils.h>

const int RECV_PIN = 15;
IRrecv irrecv(RECV_PIN);
decode_results results;

BleKeyboard bleKeyboard("Multimedia Macro");


unsigned long lastCommand = 0;
String mode = "volume";

void setup() {
  Serial.begin(115200);
  irrecv.enableIRIn();
  bleKeyboard.setBatteryLevel(100);
  delay(500);
  bleKeyboard.begin();
  Serial.println("Ready to receive IR commands");
}

void loop() {
  if (!bleKeyboard.isConnected()) {
    Serial.println("Waiting for BLE connection...");
    delay(1000);
    return;
  }
  if (irrecv.decode(&results)) {
    unsigned long command = results.value;
    if (command == 0xFFFFFFFF) {
      command = lastCommand;
    } else {
      lastCommand = command;
    }
    Serial.print("Received IR: 0x");
    Serial.println(command, HEX);
    if (command == 0x1A421DE) {
      bleKeyboard.press(KEY_LEFT_GUI);
      bleKeyboard.press('x');
      delay(200);
      bleKeyboard.releaseAll();
      delay(200);
      bleKeyboard.write('u');
      delay(200);
      bleKeyboard.write('s');
      Serial.println("Sent Win+X, U, H");
    } else if (command == 0x1A431CE) {
        bleKeyboard.write(KEY_MEDIA_MUTE);
        Serial.println("Muted");
    } else if (command == 0x1A419E6) {
        if (mode == "volume"){
          bleKeyboard.write(KEY_MEDIA_NEXT_TRACK);
          Serial.println("Next Track");
        } else if (mode == "navigation"){
          bleKeyboard.write(KEY_RIGHT_ARROW);
          Serial.println("Right Arrow pressed");
        } else if (mode == "cursor"){
          bleKeyboard.press(KEY_LEFT_CTRL);  
          bleKeyboard.write('9');   
          delay(100);
          bleKeyboard.releaseAll();      
          Serial.println("Ctrl+L pressed");
        }
    } else if (command == 0x1A49966) {
        if (mode == "volume"){
          bleKeyboard.write(KEY_MEDIA_PREVIOUS_TRACK);
          Serial.println("Previous Track");
        } else if (mode == "navigation"){
          bleKeyboard.write(KEY_LEFT_ARROW); 
          Serial.println("Left Arrow pressed");
        } else if (mode == "cursor"){
          bleKeyboard.press(KEY_LEFT_CTRL);  
          bleKeyboard.write('7');              
          delay(100);
          bleKeyboard.releaseAll();          
          Serial.println("Ctrl+J pressed");
        }
    } else if (command == 0x1A401FE) {
        if (mode == "volume"){
          bleKeyboard.write(KEY_MEDIA_VOLUME_UP);
          Serial.println("Volume Up");
        } else if (mode == "navigation"){
          bleKeyboard.write(KEY_UP_ARROW); 
          Serial.println("Up Arrow pressed");
        } else if (mode == "cursor"){
          bleKeyboard.press(KEY_LEFT_CTRL);  
          bleKeyboard.write('8');        
          delay(100);
          bleKeyboard.releaseAll();        
          Serial.println("Ctrl+I pressed");
        }
    } else if (command == 0x1A4817E) {
        if (mode == "volume"){
          bleKeyboard.write(KEY_MEDIA_VOLUME_DOWN);
          Serial.println("Volume Down");  
        } else if (mode == "navigation"){
          bleKeyboard.write(KEY_DOWN_ARROW);
          Serial.println("Down Arrow pressed");
        } else if (mode == "cursor"){
          bleKeyboard.press(KEY_LEFT_CTRL);  
          bleKeyboard.write('0');          
          delay(100);
          bleKeyboard.releaseAll();        
          Serial.println("Ctrl+K pressed");
        }
    } else if (command == 0x1A450AF) {
        if (mode == "volume"){
          bleKeyboard.write(KEY_MEDIA_PLAY_PAUSE);
          Serial.println("Play/Pause");
        } else if (mode == "navigation"){
          bleKeyboard.write(KEY_RETURN);
          Serial.println("Enter pressed");
        } else if (mode == "cursor"){
          bleKeyboard.press(KEY_LEFT_GUI);
          bleKeyboard.write('o');             
          delay(100);
          bleKeyboard.releaseAll();          
          Serial.println("Ctrl+O pressed");
        }
    } else if (command == 0x1A451AE) {
        bleKeyboard.press(KEY_LEFT_ALT);
        bleKeyboard.press(KEY_TAB);
        delay(100);                
        bleKeyboard.releaseAll(); 
        Serial.println("Alt+Tab pressed");
    } else if (command == 0x1A4D02F) {
        if (mode == "volume") mode = "navigation";
        else if (mode == "navigation") mode = "cursor";
        else if (mode == "cursor") mode = "volume";
        Serial.println("Changed mode to: " + String(mode));
    } else if (command == 0x1A4D12E) {
        Serial.println("AS");
    } else if (command == 0x1A400FF) {
        bleKeyboard.press(KEY_LEFT_CTRL);  
        bleKeyboard.write('1');             
        delay(100);
        bleKeyboard.releaseAll();           
        Serial.println("Ctrl + 1 pressed");
    } else if (command == 0x1A4807F) {
        bleKeyboard.press(KEY_LEFT_CTRL);  
        bleKeyboard.write('2');             
        delay(100);
        bleKeyboard.releaseAll();           
        Serial.println("Ctrl + 2 pressed");
    } else if (command == 0x1A440BF) {
        bleKeyboard.press(KEY_LEFT_CTRL);  
        bleKeyboard.write('3');             
        delay(100);
        bleKeyboard.releaseAll();           
        Serial.println("Ctrl + 3 pressed");
    } else if (command == 0x1A4C03F) {
        bleKeyboard.press(KEY_LEFT_CTRL);  
        bleKeyboard.write('4');             
        delay(100);
        bleKeyboard.releaseAll();           
        Serial.println("Ctrl + 4 pressed");
    } else if (command == 0x1A420DF) {
        bleKeyboard.press(KEY_LEFT_CTRL);  
        bleKeyboard.write('5');             
        delay(100);
        bleKeyboard.releaseAll();           
        Serial.println("Ctrl + 5 pressed");
    } else if (command == 0x1A4A05F) {
        bleKeyboard.press(KEY_LEFT_CTRL);  
        bleKeyboard.write('6');             
        delay(100);
        bleKeyboard.releaseAll();           
        Serial.println("Ctrl + 6 pressed");
    } else {
      Serial.println("Unknown command");
    }
    delay(200);
    irrecv.resume(); 
    }
}
