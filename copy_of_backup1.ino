#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(32, 16, 2);  

char Alphabet[32] = {'A','B','C','D','E','F','G','H','I','J',
  'K','L','M','N','O','P','Q','R','S','T',
  'U','V','W','X','Y','Z', '-', '\'', '.', '/', '(', ')'
};

int olo = 0;
char data[5];
int placeholder = 0;
char bit;

void setup() {
  lcd.init();                      
  lcd.backlight();
  pinMode(13, INPUT);
}

void loop() {
  lcd.clear();
  lcd.setCursor(0, 0);
  olo = 0;
  while (true) {
    receive5bit();
    printer(String(data));
  }
}

void printer(String bin){
  int dec = 0;
  for (int i = 0; i < 5; i++) {
    if (bin[i] == '1') {
      dec |= (1 << (4 - i)); 
    }
  }


  
  lcd.setCursor(olo, 0);
  lcd.print(Alphabet[dec]);
  olo += 1;
  if (Alphabet[dec] == '.'){
    olo = 0;
    lcd.clear();
  }
  
  lcd.setCursor(0, 1);
  lcd.print(bin);
}

void receive5bit(){
   while (digitalRead(13) == LOW){
     placeholder = 0;
   }
   delay(150);
   for (int i = 0; i < 5; i++){
     if (digitalRead(13) == HIGH){
       data[i] = '1';
     }
     if (digitalRead(13) == LOW){
       data[i] = '0';
     }
     delay(100);
   }
}