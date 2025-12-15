const int SPEAKER_PIN = 12;
const int TONE_FREQ = 600;
const int DOT_LENGTH = 200;
const int DASH_LENGTH = 600;
const int SYMBOL_GAP = DOT_LENGTH;
const int LETTER_GAP = 3 * SYMBOL_GAP;
const int WORD_GAP = 7 * SYMBOL_GAP;
void setup() {
  // put your setup code here, to run once:
  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);
  Serial.begin(9600);
}

const char* MORSE_CODE[] = {
  // Letters A-Z
  "13",   // A
  "3111", // B
  "3131", // C
  "311",  // D
  "1",    // E
  "1131", // F
  "331",  // G
  "1111", // H
  "11",   // I
  "1333", // J
  "313",  // K
  "1311", // L
  "33",   // M
  "31",   // N
  "333",  // O
  "1331", // P
  "3313", // Q
  "131",  // R
  "111",  // S
  "3",    // T
  "113",  // U
  "1113", // V
  "133",  // W
  "3113", // X
  "3133", // Y
  "3311", // Z
  // Numbers 0-9
  "33333", // 0
  "13333", // 1
  "11333", // 2
  "11133", // 3
  "11113", // 4
  "11111", // 5
  "31111", // 6
  "33111", // 7
  "33311", // 8
  "33331"  // 9
};

void playDot() {
  tone(SPEAKER_PIN, TONE_FREQ, DOT_LENGTH);
  delay(DOT_LENGTH); // Wait for the tone to finish
}

void playDash() {
  tone(SPEAKER_PIN, TONE_FREQ, DASH_LENGTH);
  delay(DASH_LENGTH); // Wait for the tone to finish
}

void playChar(char c) {
  // Convert to upper case
  c = toupper(c);

  const char* morseStr = NULL;

  if (c >= 'A' && c <= 'Z') {
    morseStr = MORSE_CODE[c - 'A'];
  } else if (c >= '0' && c <= '9') {
    morseStr = MORSE_CODE[c - '0' + 26]; // 26 letters before numbers
  } else if (c == ' ') {
    // If it's a space, just delay for the word gap
    // (minus the letter gap that will be added)
    delay(WORD_GAP - LETTER_GAP); 
    return;
  } else {
    // Unknown character, do nothing
    return;
  }

  // Play the dots and dashes for this character
  for (int i = 0; morseStr[i] != '\0'; i++) {
    if (morseStr[i] == '1') {
      playDot();
    } else if (morseStr[i] == '3') {
      playDash();
    }
    
    // Add gap between symbols (dots/dashes)
    delay(SYMBOL_GAP);
  }
}

void playMessage(const char* str) {
  for (int i = 0; str[i] != '\0'; i++) {
    playChar(str[i]);
    
    // Add gap between letters
    delay(LETTER_GAP - SYMBOL_GAP); // Already waited 1x SYMBOL_GAP
  }
}


void loop() {
  // put your main code here, to run repeatedly:
//  digitalWrite(12, LOW);
//  digitalWrite(13, HIGH);
//  delay(500);
//  digitalWrite(12, HIGH);
//  digitalWrite(13, LOW);
//  delay(500);
  if(Serial.available() > 0){
    String Message = Serial.readString();
    char* Messageptr = &Message[0];
    playMessage(Messageptr);
  }
}
