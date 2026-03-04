#include <BleMouse.h>
#include <Adafruit_MPU6050.h>

#define LEFTBUTTON   32
#define RIGHTBUTTON  33
#define SPEED        10

#define ENC_CLK 15
#define ENC_DT  2

Adafruit_MPU6050 mpu;
BleMouse bleMouse;

bool sleepMPU = true;

// Rotary encoder
int lastEncState = 5;

void setup()
{
  Serial.begin(115200);

  pinMode(LEFTBUTTON, INPUT_PULLUP);
  pinMode(RIGHTBUTTON, INPUT_PULLUP);

  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);

  bleMouse.begin();
  delay(1000);

  if (!mpu.begin())
  {
    Serial.println("Failed to find MPU6050 chip");
    while (1)
    {
      delay(10);
    }
  }

  Serial.println("MPU6050 Found!");

  mpu.enableSleep(sleepMPU);

  lastEncState = digitalRead(ENC_CLK);
}

void loop()
{
  if (bleMouse.isConnected())
  {
    if (sleepMPU)
    {
      delay(3000);
      Serial.println("MPU6050 awakened!");
      sleepMPU = false;
      mpu.enableSleep(sleepMPU);
      delay(500);
    }

    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    float x = SPEED * (-g.gyro.z - 0.073);
    float y = SPEED * (-g.gyro.y);

    Serial.print(x);
    Serial.print("  ");
    Serial.println(y);

    bleMouse.move(x, y);

    //Left click
    if (!digitalRead(LEFTBUTTON))
    {
      Serial.println("Left click");
      bleMouse.click(MOUSE_LEFT);
      delay(500);
    }

    // Right click
    if (!digitalRead(RIGHTBUTTON))
    {
      Serial.println("Right click");
      bleMouse.click(MOUSE_RIGHT);
      delay(500);
    }

    // Rotary encoder scrolling
    int currentEncState = digitalRead(ENC_CLK);
    if (currentEncState != lastEncState)
    {
      Serial.println(currentEncState);
      if (digitalRead(ENC_DT) != currentEncState)
      {
        // Scroll up
        Serial.println("Up");
        bleMouse.move(0, 0, -1);
      }
      else
      {
        // Scroll down
        Serial.println("Down");
        bleMouse.move(0, 0, 1);
      }
    }

    lastEncState = currentEncState;
  }
}
