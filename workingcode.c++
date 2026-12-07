int S1 = 2;   // left outer
int S2 = 3;   // left inner
int S3 = 4;   // right inner
int S4 = 7;   // right outer

int ENA = 5;
int ENB = 6;
int IN1 = 8;
int IN2 = 9;
int IN3 = 10;
int IN4 = 11;

int baseSpeed = 150;
int turnSpeed = 120;
int sharpSpeed = 130;
int maxSpeed = 180;

int mode = 0;      // 0 = black line, 1 = white line
int lastTurn = 0;  // -1 = left, 1 = right

void setup()
{
  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  Serial.begin(9600);
  
  // THIS FUNCTION CHECKS IF THE LINE IS BLACK OR WHITE
  autoDetectMode(); 
}

void loop()
{
  int r1 = digitalRead(S1);
  int r2 = digitalRead(S2);
  int r3 = digitalRead(S3);
  int r4 = digitalRead(S4);

  int A = r1;
  int B = r2;
  int C = r3;
  int D = r4;

  // IF IT DETECTED A WHITE PATH AT STARTUP, IT FLIPS THE READINGS
  // This means the rest of the code only ever has to think about black lines!
  if (mode == 1)
  {
    A = !r1;
    B = !r2;
    C = !r3;
    D = !r4;
  }

  Serial.print("Mode=");
  if (mode == 0) Serial.print("BLACK ");
  else Serial.print("WHITE ");
  Serial.print(" Sensors=");
  Serial.print(A);
  Serial.print(B);
  Serial.print(C);
  Serial.println(D);

  // centered
  if (A == 1 && B == 0 && C == 0 && D == 1)
  {
    forward(maxSpeed);
  }

  // slight left
  else if ((A == 1 && B == 1 && C == 0 && D == 0) ||
           (A == 1 && B == 0 && C == 0 && D == 0))
  {
    slightLeft();
    lastTurn = -1;
  }

  // slight right
  else if ((A == 0 && B == 0 && C == 1 && D == 1) ||
           (A == 0 && B == 0 && C == 0 && D == 1))
  {
    slightRight();
    lastTurn = 1;
  }

  // sharp left
  else if ((A == 0 && B == 0 && C == 0 && D == 1) ||
           (A == 0 && B == 1 && C == 1 && D == 1))
  {
    sharpLeft();
    lastTurn = -1;
  }

  // sharp right
  else if ((A == 1 && B == 0 && C == 0 && D == 0) ||
           (A == 1 && B == 1 && C == 1 && D == 0))
  {
    sharpRight();
    lastTurn = 1;
  }

  // all on line = junction
  else if (A == 1 && B == 1 && C == 1 && D == 1)
  {
    handleJunction();
  }

  // line lost
  else if (A == 0 && B == 0 && C == 0 && D == 0)
  {
    if (lastTurn == -1)
      sharpLeft();
    else
      sharpRight();
  }

  else
  {
    forward(baseSpeed);
  }

  delay(5);
}

// THIS IS THE CALIBRATION FUNCTION
void autoDetectMode()
{
  int blackCount = 0;
  int whiteCount = 0;
  unsigned long startTime = millis();

  // For the first 1.5 seconds, scan the floor
  while (millis() - startTime < 1500)
  {
    int a = digitalRead(S1);
    int b = digitalRead(S2);
    int c = digitalRead(S3);
    int d = digitalRead(S4);

    // black line center = 1001
    if (a == 1 && b == 0 && c == 0 && d == 1)
      blackCount++;

    // white line center = 0110
    if (a == 0 && b == 1 && c == 1 && d == 0)
      whiteCount++;

    delay(5);
  }

  // Decide which path we are on based on what we saw most
  if (whiteCount > blackCount)
    mode = 1; // It's a white line
  else
    mode = 0; // It's a black line

  Serial.print("Detected mode: ");
  if (mode == 0) Serial.println("BLACK");
  else Serial.println("WHITE");
}

void forward(int spd)
{
  analogWrite(ENA, spd);
  analogWrite(ENB, spd);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void slightLeft()
{
  analogWrite(ENA, 90);
  analogWrite(ENB, turnSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void slightRight()
{
  analogWrite(ENA, turnSpeed);
  analogWrite(ENB, 90);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void sharpLeft()
{
  analogWrite(ENA, sharpSpeed);
  analogWrite(ENB, sharpSpeed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  delay(35);
}

void sharpRight()
{
  analogWrite(ENA, sharpSpeed);
  analogWrite(ENB, sharpSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  delay(35);
}

void handleJunction()
{
  forward(baseSpeed);
  delay(40);

  int r1 = digitalRead(S1);
  int r2 = digitalRead(S2);
  int r3 = digitalRead(S3);
  int r4 = digitalRead(S4);

  int A = r1;
  int B = r2;
  int C = r3;
  int D = r4;

  // Even in junctions, we flip the readings if we are on a white line
  if (mode == 1)
  {
    A = !r1;
    B = !r2;
    C = !r3;
    D = !r4;
  }

  if (A == 1 && B == 1)
  {
    sharpLeft();
    lastTurn = -1;
  }
  else if (C == 1 && D == 1)
  {
    sharpRight();
    lastTurn = 1;
  }
  else
  {
    forward(baseSpeed);
  }
}

void stopBot()
{
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}