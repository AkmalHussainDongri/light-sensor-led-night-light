/*
 * Level 1 - Light-activated night light
 * Board : Arduino Uno (works in the Wokwi simulator or on real hardware)
 * Input : LDR (photoresistor) module, analog output -> A0
 * Output: LED on D9 through a 220 ohm resistor
 *
 * Behaviour: read the light level every 500 ms.
 * When it gets dark the LED turns ON; when it gets bright the LED turns OFF.
 * Two thresholds (hysteresis) stop the LED flickering near the switch point.
 *
 * Written in plain C style (no classes) using the Arduino core functions.
 */

#define LDR_PIN             A0
#define LED_PIN             9

#define SAMPLE_INTERVAL_MS  500   /* how often the sensor is read        */
#define DARK_ON_THRESHOLD   600   /* reading above this  -> LED ON       */
#define DARK_OFF_THRESHOLD  500   /* reading below this  -> LED OFF      */

/* NOTE: with this LDR module a HIGHER reading means DARKER.
 * If your module behaves the opposite way, flip the two comparisons below. */

static int           led_state   = 0;  /* 0 = off, 1 = on               */
static unsigned long last_sample = 0;  /* time of the last sensor read  */

void setup(void)
{
    pinMode(LED_PIN, OUTPUT);
    Serial.begin(9600);
    Serial.println("Night light started");
}

void loop(void)
{
    unsigned long now = millis();

    /* Non-blocking timing: no delay(), so the loop stays responsive */
    if (now - last_sample >= SAMPLE_INTERVAL_MS) {
        last_sample = now;

        int reading = analogRead(LDR_PIN);   /* 0..1023 */

        /* Hysteresis: different thresholds for turning on and off */
        if (!led_state && reading > DARK_ON_THRESHOLD) {
            led_state = 1;
        } else if (led_state && reading < DARK_OFF_THRESHOLD) {
            led_state = 0;
        }

        digitalWrite(LED_PIN, led_state ? HIGH : LOW);

        Serial.print("light reading: ");
        Serial.print(reading);
        Serial.print("  LED: ");
        Serial.println(led_state ? "ON" : "OFF");
    }
}