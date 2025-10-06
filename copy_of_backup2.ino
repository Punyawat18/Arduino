#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(32, 16, 2);
String IDK = "Trailblaze.";

char Alphabet[32] = {'A','B','C','D','E','F','G','H','I','J',
  'K','L','M','N','O','P','Q','R','S','T',
  'U','V','W','X','Y','Z', '-', '\'', '.', '/', '(', ')'
};


void setup() {
  lcd.init();
  lcd.backlight();
  pinMode(13, OUTPUT);
  digitalWrite(13, LOW);
}

void loop() {
  lcd.clear();
  my_word(IDK);
  my_bin(IDK);
}
  
void my_word(String word) {
  lcd.setCursor(0, 0);
  lcd.print(word);
  
}


void send(String data) {
  digitalWrite(13, HIGH); //start
  delay(100);
  for (int i = 0; i < 5; i++) {
    if (data[i] == '0'){
      digitalWrite(13, LOW);
    }
    if (data[i] == '1'){
      digitalWrite(13, HIGH);
    }
    delay(100);
  }
  digitalWrite(13, LOW); //end
  delay(100);
}

void my_bin(String word) {
  for (int i = 0; i < word.length(); i++) {
  	word[i] = toupper(word[i]);
  }
  int text[100];
  for (int m = 0; m < word.length(); m++) {
    for (int n = 0; n < 32; n++) {
      if (Alphabet[n] == word[m]) {
        text[m] = n;
      }
    }
  }
  for (int p = 0; p < word.length(); p++) {
    String temp = decToBin(text[p]);
    lcd.setCursor(0, 1);
    lcd.print(temp);
    send(temp);
  }
}

String decToBin(int num) {
  String result = "";
  for (int i = 4; i >= 0; i--) {   // exactly 5 bits
    result += char('0' + ((num >> i) & 1));
  }
  return result;
}
