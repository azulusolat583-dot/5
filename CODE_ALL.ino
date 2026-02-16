const int pwmPin = 9;
const int tachPin = 2;
const int ledOkPin = 6;
const int ledWarnPin = 7;
const int ledErrPin = 8;

volatile unsigned long pulseCount = 0;

const float pulsesPerRevolution = 2.0;
const unsigned long measureInterval = 1000;

unsigned long lastMeasureTime = 0;
float rpm = 0.0;
int pwmValue = 180;

const float rpmTarget = 4000.0;
const float rpmMin = 2000.0;
const float rpmMax = 5500.0;
const float rpmWarnLow = 3000.0;
const float rpmWarnHigh = 5000.0;

void countPulse() {
    pulseCount++;
}

void setLeds(bool okState, bool warnState, bool errState) {
    digitalWrite(ledOkPin, okState ? HIGH : LOW);
    digitalWrite(ledWarnPin, warnState ? HIGH : LOW);
    digitalWrite(ledErrPin, errState ? HIGH : LOW);
}

void setup() {
    pinMode(pwmPin, OUTPUT);
    pinMode(tachPin, INPUT_PULLUP);
    pinMode(ledOkPin, OUTPUT);
    pinMode(ledWarnPin, OUTPUT);
    pinMode(ledErrPin, OUTPUT);

    analogWrite(pwmPin, pwmValue);

    attachInterrupt(digitalPinToInterrupt(tachPin), countPulse, RISING);

    Serial.begin(9600);
    lastMeasureTime = millis();
}

void loop() {
    unsigned long now = millis();

    if (now - lastMeasureTime >= measureInterval) {
        noInterrupts();
        unsigned long currentPulseCount = pulseCount;
        pulseCount = 0;
        interrupts();

        unsigned long dt = now - lastMeasureTime;
        lastMeasureTime = now;

        if (dt == 0) dt = 1;

        rpm = (currentPulseCount / pulsesPerRevolution) * (60000.0 / dt);

        if (rpm < rpmTarget && pwmValue < 255) {
            pwmValue += 5;
            if (pwmValue > 255) pwmValue = 255;
        } else if (rpm > rpmTarget && pwmValue > 80) {
            pwmValue -= 5;
            if (pwmValue < 0) pwmValue = 0;
        }

        analogWrite(pwmPin, pwmValue);

        if (rpm >= rpmWarnLow && rpm <= rpmWarnHigh) {
            setLeds(true, false, false);
        } else if ((rpm >= rpmMin && rpm < rpmWarnLow) || (rpm > rpmWarnHigh && rpm <= rpmMax)) {
            setLeds(false, true, false);
        } else {
            setLeds(false, false, true);
        }

        Serial.print("RPM:");
        Serial.print(rpm);
        Serial.print(" PWM:");
        Serial.println(pwmValue);
    }
}
