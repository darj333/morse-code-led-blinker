#define LED_PIN 14

// Morse code timing 
const int DOT = 200;        // Length of a dot
const int DASH = 600;       // Length of a dash (3x dot)
const int SYMBOL_GAP = 200; // Gap between dots/dashes (1x dot)
const int LETTER_GAP = 600; // Gap between letters (3x dot)
const int WORD_GAP = 1400;  // Gap between words (7x dot)

String inputMessage = "";

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  
  Serial.println("=================================");
  Serial.println("MORSE CODE LED BLINKER");
  Serial.println("=================================");
  Serial.println("Enter any message and press Enter");
  Serial.println("The LED will blink it in Morse code!");
  Serial.println("Supports: A-Z, 0-9, and spaces");
  Serial.println("=================================");
  Serial.println();
  Serial.print("Ready! Type your message: ");
}

void loop() {
  // Check if data is available from Serial Monitor
  while (Serial.available() > 0) {
    char c = Serial.read();
    
    if (c == '\n' || c == '\r') {  // Enter key pressed
      if (inputMessage.length() > 0) {
        Serial.println();  // New line after input
        Serial.print("Sending: \"");
        Serial.print(inputMessage);
        Serial.println("\" in Morse code...");
        
        // Blink the message
        sendMorseMessage(inputMessage);
        
        Serial.println("Message complete!");
        Serial.println();
        Serial.print("Ready for next message: ");
        inputMessage = "";  // Clear for next message
      }
    } else {
      inputMessage += c;  // Add character to message
      Serial.print(c);    // Echo character
    }
  }
}

// Send entire message in Morse code
void sendMorseMessage(String message) {
  message.toUpperCase();  // Convert to uppercase for Morse code
  
  for (int i = 0; i < message.length(); i++) {
    char c = message[i];
    
    if (c == ' ') {
      // Word gap
      delay(WORD_GAP);
      Serial.print("  ");  // Show space in serial monitor
    } else {
      // Send the character
      sendCharacter(c);
      
      // Letter gap (except after last character)
      if (i < message.length() - 1 && message[i + 1] != ' ') {
        delay(LETTER_GAP);
      }
    }
  }
  Serial.println();  // New line after message
}

// Send a single character in Morse code
void sendCharacter(char c) {
  switch(c) {
    case 'A': sendPattern(".-"); Serial.print("A"); break;
    case 'B': sendPattern("-..."); Serial.print("B"); break;
    case 'C': sendPattern("-.-."); Serial.print("C"); break;
    case 'D': sendPattern("-.."); Serial.print("D"); break;
    case 'E': sendPattern("."); Serial.print("E"); break;
    case 'F': sendPattern("..-."); Serial.print("F"); break;
    case 'G': sendPattern("--."); Serial.print("G"); break;
    case 'H': sendPattern("...."); Serial.print("H"); break;
    case 'I': sendPattern(".."); Serial.print("I"); break;
    case 'J': sendPattern(".---"); Serial.print("J"); break;
    case 'K': sendPattern("-.-"); Serial.print("K"); break;
    case 'L': sendPattern(".-.."); Serial.print("L"); break;
    case 'M': sendPattern("--"); Serial.print("M"); break;
    case 'N': sendPattern("-."); Serial.print("N"); break;
    case 'O': sendPattern("---"); Serial.print("O"); break;
    case 'P': sendPattern(".--."); Serial.print("P"); break;
    case 'Q': sendPattern("--.-"); Serial.print("Q"); break;
    case 'R': sendPattern(".-."); Serial.print("R"); break;
    case 'S': sendPattern("..."); Serial.print("S"); break;
    case 'T': sendPattern("-"); Serial.print("T"); break;
    case 'U': sendPattern("..-"); Serial.print("U"); break;
    case 'V': sendPattern("...-"); Serial.print("V"); break;
    case 'W': sendPattern(".--"); Serial.print("W"); break;
    case 'X': sendPattern("-..-"); Serial.print("X"); break;
    case 'Y': sendPattern("-.--"); Serial.print("Y"); break;
    case 'Z': sendPattern("--.."); Serial.print("Z"); break;
    case '0': sendPattern("-----"); Serial.print("0"); break;
    case '1': sendPattern(".----"); Serial.print("1"); break;
    case '2': sendPattern("..---"); Serial.print("2"); break;
    case '3': sendPattern("...--"); Serial.print("3"); break;
    case '4': sendPattern("....-"); Serial.print("4"); break;
    case '5': sendPattern("....."); Serial.print("5"); break;
    case '6': sendPattern("-...."); Serial.print("6"); break;
    case '7': sendPattern("--..."); Serial.print("7"); break;
    case '8': sendPattern("---.."); Serial.print("8"); break;
    case '9': sendPattern("----."); Serial.print("9"); break;
    default: 
      Serial.print("?"); 
      break;
  }
}

// Send a pattern of dots and dashes
void sendPattern(const char* pattern) {
  for (int i = 0; i < strlen(pattern); i++) {
    if (pattern[i] == '.') {
      // Dot: short blink
      digitalWrite(LED_PIN, HIGH);
      delay(DOT);
      digitalWrite(LED_PIN, LOW);
      delay(SYMBOL_GAP);
    } else if (pattern[i] == '-') {
      // Dash: long blink
      digitalWrite(LED_PIN, HIGH);
      delay(DASH);
      digitalWrite(LED_PIN, LOW);
      delay(SYMBOL_GAP);
    }
  }
}