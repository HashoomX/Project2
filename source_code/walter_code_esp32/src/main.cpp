#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <Adafruit_MLX90614.h>
#include <MFRC522.h>
#include <HCSR04.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET     -1
#define SCREEN_ADDRESS 0x3C
#define NUMFLAKES     10 
#define LOGO_HEIGHT   16
#define LOGO_WIDTH    16
#define RST_PIN       22          
#define SS_PIN        21 

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET); 
Adafruit_MLX90614 mlx = Adafruit_MLX90614();

MFRC522 mfrc522(SS_PIN, RST_PIN);
const byte UID_check[4] = {67,90,67,4};

static const unsigned char PROGMEM logo_bmp[] =
{ 0b00000000, 0b11000000,
  0b00000001, 0b11000000,
  0b00000001, 0b11000000,
  0b00000011, 0b11100000,
  0b11110011, 0b11100000,
  0b11111110, 0b11111000,
  0b01111110, 0b11111111,
  0b00110011, 0b10011111,
  0b00011111, 0b11111100,
  0b00001101, 0b01110000,
  0b00011011, 0b10100000,
  0b00111111, 0b11100000,
  0b00111111, 0b11110000,
  0b01111100, 0b11110000,
  0b01110000, 0b01110000,
  0b00000000, 0b00110000 };

void testanimate(const uint8_t *bitmap, uint8_t w, uint8_t h);

bool matchUID() 
{
  for (byte i = 0; i < mfrc522.uid.size; i++) 
	{
		Serial.print(mfrc522.uid.uidByte[i]);
		if(mfrc522.uid.uidByte[i] != UID_check[i]) 
    {
      return false;
			// delay(1000);
    } else 
    {
			// Serial.println(" Not Same!");
      return true;
			// delay(1000);
		}
	}
  return false;
}

void setup() 
{
  Serial.begin(9600);
  Serial1.begin(9600);
  mlx.begin();
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) 
  {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); 
  }
  // display.display();
  delay(2000); 
  display.clearDisplay();
  Serial.println("Adafruit MLX90614 test"); 

  SPI.begin();
  mfrc522.PCD_Init();
  delay(4);
  mfrc522.PCD_DumpVersionToSerial();
}

void loop() 
{
  while(true)
  {
    display.clearDisplay();
    // Serial.print("*C\tObject = "); Serial.print(mlx.readObjectTempC()); Serial.println("*C");
    display.setTextSize(1); 
    display.setTextColor(SSD1306_WHITE); 
    display.setCursor(5, 0);    
    display.printf("Object = ");
    display.println(mlx.readAmbientTempC());
    display.display();

    //RFID
    if ( ! mfrc522.PICC_IsNewCardPresent()) 
    {
      continue;
    }
    if ( ! mfrc522.PICC_ReadCardSerial()) 
    {
      continue;
    }
      if (matchUID())
    {
      Serial.println("same");
    }
    else
    {
      Serial.println("not same");
    }
    //MLX90614
    // display.display();
    }

  
}

