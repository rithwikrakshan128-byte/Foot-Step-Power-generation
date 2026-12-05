#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Required variables
int prev = 0;
int stepCount = 0;

unsigned long previousMillis = 0;
const long interval = 1000;
unsigned long currentMillis;

float v, vout, vin;

// Initialize the LCD (I2C address 0x27, 16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup()
{
    // Initialize serial communication
    Serial.begin(9600);

    pinMode(8, OUTPUT);   // LED indication

    // Initialize LCD
    lcd.init();
    lcd.backlight();

    // Welcome message
    lcd.print("FOOT STEP POWER");
    lcd.setCursor(0, 1);
    lcd.print(" GENERATOR");

    delay(2000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("STEP COUNT:");
    lcd.setCursor(0, 1);
    lcd.print("VOLTAGE:");
}

void loop()
{
    v = analogRead(A0);

    currentMillis = millis();

    if (v != 0 && (prev == 0))
    {
        stepCount += 1;

        digitalWrite(8, HIGH);

        lcd.setCursor(12, 0);
        lcd.print(stepCount);
    }
    else
    {
        if (currentMillis - previousMillis >= 100)
        {
            previousMillis = currentMillis;

            digitalWrite(8, LOW);
        }
    }

    prev = v;

    lcd.setCursor(9, 1);

    // Voltage calculation
    vout = (v * 5.00) / 1024.00;
    vin = (vout / 0.040909) * 100;

    lcd.print(vin);
    lcd.print("mV ");

    delay(200);
}