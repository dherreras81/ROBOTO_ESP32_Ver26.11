
//**********************************************************************
//****  PINOUT ESP32
//
//  Izquierdo
//  EN
//  5  D36   // ADC1_0  VP  // INPUT ONLY     Sensor US Distancia FD. ECHO
#define Echo_FD 36
//  8  D39   // ADC1_3  VN  // INPUT ONLY     Sensor US Distancia FI. ECHO
#define Echo_FI 39
//  10 D34   // ADC1_6      // INPUT ONLY     Sensor US Distancia TD. ECHO
#define Echo_TD 34
//  11 D35   // ADC1_7      // INPUT ONLY     Sensor US Distancia TI. ECHO
#define Echo_TI 35

//  12 D32   // ADC1_4  RTC                   Sensor US Distancia FD. TRIGGER
//  13 D33   // ADC1_5                        Sensor US Distancia FI. TRIGGER
//  14 D25   // ADC2_8  DAC 1                 Sensor US Distancia TD. TRIGGER
//  15 D26   // ADC2_9  DAC 2                 Sensor US Distancia TI. TRIGGER
//  16 D27   // ADC2_7
//  17 D14   // ADC2_6
//  18 D12   // ADC2_5
//
//  20 GPIO13   ADC2_4

//  DERECHO
//  36 GPIO23   MOSI
//  39 GPIO22   I2C SCL   RTS 0               I2C_1 SCL
//  41 GPIO1    TXD CLK3
//  40 GPIO3    RXD CLK2
//  42 GPIO21   I2C SDA                       I2C_1 SDA
//  38 GPIO19   MISO                          I2C_2 SCL
//  35 GPIO18   SCK                           I2C_2 SDA
//  34 GPIO5    SS
//  27 GPIO17   TXD 2                         
//  25 GPIO16   RXD 2                         
//  24 GPIO4    ADC2_0
//  22 GPIO2    ADC2_2
//  21 GPIO15   ADC2_3

//  PCF_22 (Izquierdo)    PCF_24 (Derecho)
//  P0  Detector FD IR    P0
//  P1  Detector FI IR    P1
//  P2  Detector TD IR    P2
//  P3  Detector TI IR    P3
//  P4                    P4
//  P5                    P5
//  P6                    P6
//  P7                    P7

//  PCA_40 (Izquierdo)    PCA_41 (Derecho)
//    MOTORES               SERVOS
//  0  ENA   MTR_FD       0
//  1  EN1   MTR_FD       1
//  2  EN2   MTR_FD       2
//  3                     3

//  4  ENB   MTR_FI       4
//  5  EN3   MTR_FI       5
//  6  EN4   MTR_FI       6
//  7                     7

//  8  ENA   MTR_TD       8
//  9  EN1   MTR_TD       9
//  10 EN2   MTR_TD       10
//  11                    11

//  12 ENB   MTR_TI       12
//  13 EN3   MTR_TI       13
//  14 EN4   MTR_TI       14
//  15                    15

//**********************************************************************
//****      libreria I2C

// Definir pines para el primer bus I2C (Wire)
#define SDA_1 21
#define SCL_1 22

// Definir pines para el primer bus I2C (Wire1)
#define SDA_2 18 
#define SCL_2 19 

#include <PCF8574_library.h>

#define PCF_22_addr 0x22
#define PCF_24_addr 0x24

PCF8574 PCF_22(0x22); // Sensores Ultrasonicos
PCF8574 PCF_24(0x24); // Sensores Infrarrojos

#include "MCP23017.h"
MCP23017 MCP_20(0x20); // Expansor de pines

#include "PCA9685.h"
PCA9685 PCA9685_40(0x40, &Wire1); // Motores     // Direccion, Canal I2C
PCA9685 ServoControl(0x40, &Wire1);

PCA9685 PCA9685_41(0x41, &Wire1); // Servos      // Direccion, Canal I2C
PCA9685 MotorControl(0x41, &Wire1);
//**************************************************************************************************
//  LISTO
void Check_PCF_22()
{
  if (PCF_22.isOnline())
  {
    Serial.println("PCF8574_22 SENSORES ULTRASONICOS Conectado!");
    //    Serial.print("PCF8574_LIB_VERSION: ");Serial.println(PCF8574_LIB_VERSION);
    //    Serial.print("PCF8574_DIRECCION: "); Serial.println(PCF_22.getAddress(), HEX);
    Serial.println(" ");
  }
  else
  {
    Serial.println("PCF8574_22 SENSORES ULTRASONICOS NO_Conectado! REVISAR !!!");
  }
}
//**************************************************************************************************
//  LISTO
void Check_PCF_24()
{
  if (PCF_24.isOnline())
  {
    Serial.println("PCF8574_24 SENSORES IR Conectado!");
    //    Serial.print("PCF8574_LIB_VERSION: ");Serial.println(PCF8574_LIB_VERSION);
    //    Serial.print("PCF8574_DIRECCION: "); Serial.println(PCF_24.getAddress(), HEX);
    Serial.println(" ");
  }
  else
  {
    Serial.println("PCF8574_24 SENSORES IR NO_Conectado! REVISAR !!!");
  }
}
//**************************************************************************************************
//  LISTO
void Check_MCP23017()
{
  if (MCP_20.begin() == true)
  {
    Serial.print("MCP23017 Conectado!");
    Serial.print("DIRECCION: ");
    Serial.println(MCP_20.getAddress(), HEX);
    Serial.print("MCP23017_LIB_VERSION: ");
    Serial.println(MCP23017_LIB_VERSION);
    Serial.println(" ");
  }
  else
  {
    Serial.println("MCP23017 NO_Conectado! REVISAR !!!");
  }
}
//**************************************************************************************************
//  LISTO
void Check_PCA9685_41()
{
  if (PCA9685_41.begin() == true)
  {
    Serial.print("PCA9685_SERVOS Conectado!");
    Serial.print("DIRECCION: ");
    Serial.println(PCA9685_41.getAddress(), HEX);
    Serial.print("PCA9685_LIB_VERSION: ");
    Serial.println(PCA9685_LIB_VERSION);
    Serial.println(" ");
  }
  else
  {
    Serial.print("PCA9685 SERVOS NO_Conectado! REVISAR !!!");
    Serial.print("DIRECCION: ");
    Serial.println(PCA9685_41.getAddress(), HEX);
  }
}
//**************************************************************************************************
//  LISTO
void Check_PCA9685_40()
{
  if (PCA9685_40.begin() == true)
  {
    Serial.print("PCA9685_MOTOR Conectado!");
    Serial.print("DIRECCION: ");
    Serial.println(PCA9685_40.getAddress(), HEX);
    Serial.print("PCA9685_LIB_VERSION: ");
    Serial.println(PCA9685_LIB_VERSION);

    Serial.println(" ");
  }
  else
  {
    Serial.print("PCA9685_40 MOTOR NO_Conectado! REVISAR !!!");
    Serial.print("DIRECCION: ");
    Serial.println(PCA9685_40.getAddress(), HEX);
  }
}
//**************************************************************************************************
//  LISTO
void Init_I2C()
{

  //**** Comunicacion I2C
  // INICIO I2C 0
  // Usa GPIO 21 (SDA) y GPIO 22 (SCL) por defecto
  // para PCF 1 y 2
  Wire.begin(SDA_1, SCL_1);
  Wire.setClock(400000); // más velocidad = mejor resolución de medida
  Wire.write(0xFF);      // Pone los 8 pines (P0 a P7) en HIGH (modo lectura)

  //**** Inicio MCP23017
  //  MCP_20.pinMode8(0, 0xFF); // Iniciar puerto A como salida (0x00) y puerto B como entrada (0xFF)
  //  MCP_20.pinMode8(1, 0xFF); // Iniciar puerto A como salida (0x00) y puerto B como entrada (0xFF)
  MCP_20.begin(0x0000);
  MCP_20.setPullup16(0x0000);
  MCP_20.pinMode16(0xFFFF);
  MCP_20.write16(0x0000);
  Check_MCP23017();

  //**** Inicio PCF_22
  PCF_22.begin(0x22);
  Check_PCF_22();

  //**** Inicio PCF_24
  PCF_24.begin(0x24);
  Check_PCF_24();

  // INICIO I2C 0
  // Usa GPIO 21 (SDA) y GPIO 22 (SCL) por defecto
  // para PCF 1 y 2
  Wire1.begin(SDA_2, SCL_2, 100000);

  //**** Inicio PCA_40
  PCA9685_40.begin();
  Check_PCA9685_40();

  //**** Inicio PCA_41
  PCA9685_41.begin();
  Check_PCA9685_41();
}
//**************************************************************************************************
//  LISTO
// Chequeo de pines de los modulos I2C
void Prueba_pins_PCF_22()
{
  //  Serial.println("TEST 0x22 read(pin)");

  for (int pin = 0; pin < 8; pin++)
  {
    int val = PCF_22.digitalRead(pin);
    Serial.print(val);
    Serial.print('\t');
  }
  Serial.println("TEST 0x22 digitalRead(pin)");
}
//**************************************************************************************************
//  LISTO
void Prueba_pins_PCF_24()
{
  //  Serial.println("TEST 0x24 read(pin)");

  for (int pin = 0; pin < 8; pin++)
  {
    int val = PCF_24.digitalRead(pin);
    Serial.print(val);
    Serial.print('\t');
  }
  Serial.println("TEST 0x24 read(pin)");
}
//**************************************************************************************************
//  LISTO
void Prueba_pins_MCP_20()
{

  for (int pin = 0; pin < 16; pin++)
  {
    int val = MCP_20.read1(pin);
    Serial.print(val);
    Serial.print('\t');
  }
  Serial.println("TEST 0x20 read(pin)");
}
//**************************************************************************************************
//  PENDIENTE
void Prueba_pins_PCA9685_40()
{
  Serial.println("TEST 0x40 write(pin)");
}
//**************************************************************************************************
//  LISTO EN EL CALLBACK
void Prueba_pins_PCA9685_41()
{
  Serial.println("TEST 0x41 write(pin)");
}
//**************************************************************************************************
//  LISTO
void I2C_Scan()
{
  // put your main code here, to run repeatedly:
  byte error, address;
  int nDevices;

  Serial.println("Scanning...");

  nDevices = 0;
  for (address = 1; address < 127; address++)
  {
    // The i2c_scanner uses the return value of
    // the Write.endTransmisstion to see if
    // a device did acknowledge to the address.
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0)
    {
      Serial.print("I2C device found at address 0x");
      if (address < 16)
        Serial.print("0");
      Serial.print(address, HEX);
      Serial.println("  !");

      nDevices++;
    }
    else if (error == 4)
    {
      Serial.print("Unknown error at address 0x");
      if (address < 16)
        Serial.print("0");
      Serial.println(address, HEX);
    }
  }
  if (nDevices == 0)
    Serial.println("No I2C devices found\n");
  else
    Serial.println("done\n");
  Wire.endTransmission();
}
//**************************************************************************************************
//  LISTO
void I2C_Scan1(int C)
{
  byte error, address;
  int nDevices;

  Serial.println("Scanning...");

  if (C == 0)
  {
    Wire.begin(SDA_1, SCL_1); // para PCF 1 y 2
    Serial.println("I2C SCANNER Canal 0 -> Wire      SDA_1 21 y SCL_1 22");
    nDevices = 0;
    for (address = 1; address < 127; address++)
    {
      // The i2c_scanner uses the return value of
      // the Write.endTransmisstion to see if
      // a device did acknowledge to the address.
      Wire.beginTransmission(address);
      error = Wire.endTransmission();

      if (error == 0)
      {
        Serial.print("I2C device found at address 0x");
        if (address < 16)
          Serial.print("0");
        Serial.print(address, HEX);
        Serial.println("  !");

        nDevices++;
      }
      else if (error == 4)
      {
        Serial.print("Unknown error at address 0x");
        if (address < 16)
          Serial.print("0");
        Serial.println(address, HEX);
      }
    }
    if (nDevices == 0)
      Serial.println("No I2C devices found\n");
    else
      Serial.println("done\n");
    Wire.endTransmission();
  }
  else if (C == 1)
  {
    Wire1.begin(SDA_2, SCL_2); // para PCA1 - MOTORES PCA2 - Servos
    Serial.println("I2C SCANNER Canal 1 -> Wire1     SDA_2 18 y SCL_2 19");
    nDevices = 0;
    for (address = 1; address < 127; address++)
    {
      // The i2c_scanner uses the return value of
      // the Write.endTransmisstion to see if
      // a device did acknowledge to the address.
      Wire1.beginTransmission(address);
      error = Wire1.endTransmission();

      if (error == 0)
      {
        Serial.print("I2C device found at address 0x");
        if (address < 16)
          Serial.print("0");
        Serial.print(address, HEX);
        Serial.println("  !");

        nDevices++;
      }
      else if (error == 4)
      {
        Serial.print("Unknown error at address 0x");
        if (address < 16)
          Serial.print("0");
        Serial.println(address, HEX);
      }
    }
    if (nDevices == 0)
      Serial.println("No I2C devices found\n");
    else
      Serial.println("done\n");
    Wire1.endTransmission();
  }
}

//**************************************************************************************************
//  LISTO
void Init_pins()
{
  PCF_22.pinMode(P0, INPUT, HIGH);
  PCF_22.pinMode(P1, INPUT, HIGH);
  PCF_22.pinMode(P2, INPUT, HIGH);
  PCF_22.pinMode(P3, INPUT, HIGH);
  /*
      PCF_22.digitalWrite(P0,LOW);
      PCF_22.digitalWrite(P1,LOW);
      PCF_22.digitalWrite(P2,LOW);
      PCF_22.digitalWrite(P3,LOW);
  */
}

bool Lect_P0;
bool Lect_P1;
bool Lect_P2;
bool Lect_P3;
bool Lect_P4;

//**************************************************************************************************
//  LISTO
void Read_4Sensores_PresenciaIR()
{
  Lect_P0 = PCF_22.digitalRead(P0);
  Lect_P1 = PCF_22.digitalRead(P1);
  Lect_P2 = PCF_22.digitalRead(P2);
  Lect_P3 = PCF_22.digitalRead(P3);
}

//**************************************************************************************************
//  LISTO
void Prueba_SPresenciaIR()
{

  bool Lect_P0 = PCF_22.digitalRead(P0);
  bool Lect_P1 = PCF_22.digitalRead(P1);
  bool Lect_P2 = PCF_22.digitalRead(P2);
  bool Lect_P3 = PCF_22.digitalRead(P3);

  Serial.println("Lectura PCF_22");
  Serial.print("P0: ");
  Serial.println(Lect_P0); // 0 = Activo
  Serial.print("P1: ");
  Serial.println(Lect_P1);
  Serial.print("P2: ");
  Serial.println(Lect_P2);
  Serial.print("P3: ");
  Serial.println(Lect_P3);
  Serial.println(" ");
}

//**************************************************************************************************
//  PENDIENTE
void Prueba_Giroscopio() {}

//**************************************************************************************************
//  PENDIENTE
void Leer_Giroscopio() {}

//**********************************************************************
//  Motores (Sentido, Velocidad) 150MAh x 4 = 600MAh + -
//
//  void output_high(int pin){pwmController.setChannelOn(pin);} // Pin High
//
//  void output_low(int pin){pwmController.setChannelOff(pin);} // Pin Low
//
//  void ouput_pwm(int pin, int duty){pwmController.setChannelPWM(pin, duty);} // Pin Duty: 0 - 100%
//
//  Motores(int Sentido, int Velocidad)      // Original
//  Velocidad: PWM
//  Sentido:
//    0 DETENIDO
//    1 AVANZA
//    2 RETROCEDE
//    3 GIRO IZQUIERDA
//    4 GIRO DERECHA
//    5 FRENA !!
//
//**********************************************************************
//  PINOUT MOTORES
//  FD :                    FI:
//      PWM:     CH0,ENA     PWM:     CH6,ENB
//      SENTIDO: CH1,CH2     SENTIDO: CH4,CH5
//
//  TD :                    TI:
//      PWM:     CH8,ENA     PWM:     CH14,ENB
//      SENTIDO: CH9,CH10    SENTIDO: CH12,CH13
//
//    ENCODER:              ENCODER:
//
//**********************************************************************
//  PINOUT MOTORES CON ENCODER INTEGRADO
//
//  ROJO     : MOTOR +
//  NEGRO    : Encoder Negativo - 3.3-5v
//  AMARILLO : Feedback (vuelta completa 11 pulsos)
//  VERDE    : Feedback (vuelta completa 11 pulsos)
//  AZUL     : Encoder Positivo + 3.3-5v
//  BLANCO   : MOTOR -
//
//**********************************************************************
//
//  MOTORES FRONTALES CON PCA9685 pwmController(0x41); // 0x41 es la direccion del periférico
//
//  Variables de velocidad por lado
int Vel_Izq;
int Vel_Izq_Raw;
int Vel_Der;
int Vel_Der_Raw;

void output_high(int pin)
{
  // MotorControl.setChannelOn(pin);
  MotorControl.write1(pin, HIGH);
}

void output_low(int pin)
{
  // MotorControl.setChannelOff(pin);
  MotorControl.write1(pin, LOW);
}

void ouput_pwm(int pin, int duty)
{
  // MotorControl.setChannelPWM(pin, duty);
  // setPWM(uint8_t channel, uint16_t onTime, uint16_t offTime);
  // setPWM(uint8_t channel, uint16_t offTime);
  MotorControl.setPWM(pin, duty);
}
/*
void output(int pin, bool state)
{
  if (state == '1')
  {
    MotorControl.write1(pin, HIGH);
  }
  if (state == '0')
  {
    MotorControl.write1(pin, LOW);
  }
}
*/
//**********************************************************************
//  PRUEBA DE MOTORES
//
void Motores(int Sentido, int Velocidad)
{

  // igualo las velocidades para girar sobre si mismo.
  Vel_Izq = Velocidad;
  Vel_Der = Velocidad;

  // me "devuelvo" introduzco un % para el encendido
  // Vel_Der = 25; // 0 - 100%
  // Vel_Izq = 25; // 0 - 100%

  // lo converto en "int"
  Vel_Der_Raw = map(Vel_Der, 0, 101, 0, 4096); // funcion de escalado
  Vel_Izq_Raw = map(Vel_Izq, 0, 101, 0, 4096); // funcion de escalado

  // REVISAR EL PINOUT EN EL DRIVER

  switch (Sentido)
  {
  //*************************************************
  //  DETENIDO
  case 0:
    Serial.println("Sentido 0 Detenido");
    // TRASERO - IZQUIERDO
    output_low(0); // ENA, Velocidad %
    output_low(1); // IN1
    output_low(2); // IN2
    // CH 3 no usado
    // TRASERO - DERECHO
    output_low(4); // IN3
    output_low(5); // IN4
    output_low(6); // ENB, Velocidad %
    // CH 7 no usado
    // FRONTAL - IZQUIERDO
    output_low(8);  // ENA, Velocidad %
    output_low(9);  // IN1
    output_low(10); // IN2
    // CH 11 no usado
    // FRONTAL - DERECHO
    output_low(12); // IN3
    output_low(13); // IN4
    output_low(14); // ENB, Velocidad %
    // CH 15 no usado

    break;
  //*************************************************
  //  AVANZA
  case 1:
    Serial.println("Sentido 1 Avanza");
    // FRONTALES
    // FRONTAL - IZQUIERDO
    ouput_pwm(8, Vel_Izq_Raw); // ENA, Velocidad %
    output_low(9);             // IN1
    output_high(10);           // IN2
    // CH 11 no usado
    // FRONTAL - DERECHO
    output_high(12);            // IN3
    output_low(13);             // IN4
    ouput_pwm(14, Vel_Der_Raw); // ENB, Velocidad %
    // CH 15 no usado
    // TRASEROS
    // TRASERO - IZQUIERDO
    ouput_pwm(0, Vel_Izq_Raw); // ENA, Velocidad %
    output_low(1);             // IN1
    output_high(2);            // IN2
    // CH 3 no usado
    // TRASERO - DERECHO
    output_high(4);            // IN3
    output_low(5);             // IN4
    ouput_pwm(6, Vel_Der_Raw); // ENB, Velocidad %
                               // CH 7 no usado
    break;
  //*************************************************
  //  RETROCEDE
  case 2:
    Serial.println("Sentido 2 Retrocede");
    // FRONTALES
    // FRONTAL - IZQUIERDO
    ouput_pwm(8, Vel_Izq_Raw); // ENA, Velocidad %
    output_high(9);            // IN1
    output_low(10);            // IN2
    // CH 11 no usado
    // FRONTAL - DERECHO
    output_low(12);             // IN3
    output_high(13);            // IN4
    ouput_pwm(14, Vel_Der_Raw); // ENB, Velocidad %
    // CH 15 no usado
    // TRASEROS
    // TRASERO - IZQUIERDO
    ouput_pwm(0, Vel_Izq_Raw); // ENA, Velocidad %
    output_high(1);            // IN1
    output_low(2);             // IN2
    // CH 3 no usado
    // TRASERO - DERECHO
    output_low(4);             // IN3
    output_high(5);            // IN4
    ouput_pwm(6, Vel_Der_Raw); // ENB, Velocidad %
                               // CH 7 no usado
    break;
  //*************************************************
  //  GIRO IZQUIERDA
  case 3:
    Serial.println("Sentido 3 Gira Izq");
    // FRONTAL
    // - IZQUIERDO - RETRO
    ouput_pwm(8, Vel_Izq_Raw); // ENA, Velocidad %
    output_high(9);            // IN1
    output_low(10);            // IN2
    // CH 11 no usado
    // - DERECHO   - AVANZA
    output_high(12);            // IN3
    output_low(13);             // IN4
    ouput_pwm(14, Vel_Der_Raw); // ENB, Velocidad %
    // CH 15 no usado
    // TRASERO
    // - IZQUIERDO - RETRO
    ouput_pwm(0, Vel_Izq_Raw); // ENA, Velocidad %
    output_high(1);            // IN1
    output_low(2);             // IN2
    // CH 3 no usado
    // - DERECHO   - AVANZA
    output_high(4);            // IN3
    output_low(5);             // IN4
    ouput_pwm(6, Vel_Der_Raw); // ENB, Velocidad %
                               // CH 7 no usado
    break;
  //*************************************************
  //  GIRO DERECHA
  case 4: 
    Serial.println("Sentido 4 Gira Der");
    // FRONTAL - IZQUIERDO - AVANZA
    ouput_pwm(8, Vel_Izq_Raw); // ENA, Velocidad %
    output_low(9);             // IN1
    output_high(10);           // IN2
    // CH 11 no usado
    // FRONTAL - DERECHO   - RETRO
    output_low(12);             // IN3
    output_high(13);            // IN4
    ouput_pwm(14, Vel_Der_Raw); // ENB, Velocidad %
    // CH 15 no usado
    // TRASERO
    // TRASERO - IZQUIERDO - AVANZA
    ouput_pwm(0, Vel_Izq_Raw); // ENA, Velocidad %
    output_low(1);             // IN1
    output_high(2);            // IN2
    // CH 3 no usado
    // TRASERO - DERECHO   - RETRO
    output_low(4);             // IN3
    output_high(5);            // IN4
    ouput_pwm(6, Vel_Der_Raw); // ENB, Velocidad %
                               // CH 7 no usado
    break;
  //*************************************************
  //  FRENA !!
  case 5: 
    Serial.println("Sentido 5 FRENO");
    // FRONTAL - IZQUIERDO
    output_high(8);  // ENA, Velocidad %
    output_high(9);  // IN1
    output_high(10); // IN2
    // CH 11 no usado

    // FRONTAL - DERECHO
    output_high(12); // IN3
    output_high(13); // IN4
    output_high(14); // ENB, Velocidad %
    // CH 15 no usado

    // TRASERO - IZQUIERDO
    output_high(0); // ENA, Velocidad %
    output_high(1); // IN1
    output_high(2); // IN2
    // CH 3 no usado

    // TRASERO - DERECHO
    output_high(4); // IN3
    output_high(5); // IN4
    output_high(6); // ENB, Velocidad %
                    // CH 7 no usado
    break;
  }
}


void Lado_Derecho(int Sentido, int Velocidad){

//*************************************************
//  AVANZA - Lado Derecho
    Serial.println("Sentido 1 Avanza");
    // FRONTALES
    // FRONTAL - DERECHO
    output_high(12);            // IN3
    output_low(13);             // IN4
    ouput_pwm(14, Vel_Der_Raw); // ENB, Velocidad %
    // CH 15 no usado

    // TRASEROS
    // TRASERO - DERECHO
    output_high(4);            // IN3
    output_low(5);             // IN4
    ouput_pwm(6, Vel_Der_Raw); // ENB, Velocidad %

}

void Lado_Izquierdo(int Sentido, int Velocidad){

//*************************************************
//  AVANZA - Lado Derecho
    Serial.println("Sentido 1 Avanza");
    // FRONTALES
    // FRONTAL - IZQUIERDO
    ouput_pwm(8, Vel_Izq_Raw); // ENA, Velocidad %
    output_low(9);             // IN1
    output_high(10);           // IN2
    // CH 11 no usado

    // TRASEROS
    // TRASERO - IZQUIERDO
    ouput_pwm(0, Vel_Izq_Raw); // ENA, Velocidad %
    output_low(1);             // IN1
    output_high(2);            // IN2
    // CH 3 no usado

}


void Motores_v2(int  Sentido, int Velocidad)
{
  // igualo las velocidades para girar sobre si mismo.
  Vel_Izq = Velocidad;
  Vel_Der = Velocidad;

  // lo converto en "int"
  Vel_Der_Raw = map(Vel_Der, 0, 101, 0, 4096); // funcion de escalado
  Vel_Izq_Raw = map(Vel_Izq, 0, 101, 0, 4096); // funcion de escalado

//*************************************************
//  AVANZA - Lado Derecho
    Serial.println("Sentido 1 Avanza");
    // FRONTALES
    // FRONTAL - IZQUIERDO
    ouput_pwm(8, Vel_Izq_Raw); // ENA, Velocidad %
    output_low(9);             // IN1
    output_high(10);           // IN2
    // CH 11 no usado
    // FRONTAL - DERECHO
    output_high(12);            // IN3
    output_low(13);             // IN4
    ouput_pwm(14, Vel_Der_Raw); // ENB, Velocidad %
    // CH 15 no usado
    // TRASEROS
    // TRASERO - IZQUIERDO
    ouput_pwm(0, Vel_Izq_Raw); // ENA, Velocidad %
    output_low(1);             // IN1
    output_high(2);            // IN2
    // CH 3 no usado
    // TRASERO - DERECHO
    output_high(4);            // IN3
    output_low(5);             // IN4
    ouput_pwm(6, Vel_Der_Raw); // ENB, Velocidad %
                               // CH 7 no usado
}
//******************************************************************************
//  INTERRUPCION DE ENCODER
//  CLK : 16 //  EXTERNAL INTERRUPT - INT1 //  ENCODER DERECHA
//  DT  : 17 //
//  
//  CLK : 4  //  EXTERNAL INTERRUPT - INT1 //  ENCODER DERECHA
//  DT  : 5  //
//                         _______         _______       
//              CLK ______|       |_______|       |______ Pin1
// negative <--        _______         _______         __     --> positive
//              DT  __|       |_______|       |_______|   Pin2

//****** HABRIA QUE PROBAR CAMBIO EN EL INCREMENTO O DECREMENTO EN EL ENCODER. ******//

//******************************************************************************
// Encoders
//
//attachInterrupt(Int,Funcion, Flanco);
//    Int = 0 = JD02
//    Int = 1 = JE07      //  RUEDA DERECHA
//    Int = 2 = JF07      //  RUEDA IZQUIERDA
//    Int = 3 = J7-1 J7-2
//    Int = 4 = J7-3 J7-4
// LOW to trigger the interrupt whenever the pin is low,          // OK 
// CHANGE to trigger the interrupt whenever the pin changes value // OK
// RISING to trigger when the pin goes from low to high,          // OK
// FALLING for when the pin goes from high to low. 
// OK
//******************************************************************************

//**************************************************************//
//  ENCODER DERECHO
const uint8_t pinCLK_Der = 4; // Canal A / CLK
const uint8_t pinDT_Der  = 2; // Canal B / DT

volatile int contador_Der = 0;
volatile bool cambio_Der = false;

//  INTERRUPCION ENCODER DERECHO
void IRAM_ATTR leerEncoder_Der() {
  if (digitalRead(pinCLK_Der) == digitalRead(pinDT_Der)) {
    contador_Der++;
  } else {
    contador_Der--;
  }
  cambio_Der = true;
}

//**************************************************************//
//  ENCODER IZQUIERDO
const uint8_t pinCLK_Izq = 17; // Canal A / CLK
const uint8_t pinDT_Izq  = 16; // Canal B / DT

volatile int contador_Izq = 0;
volatile bool cambio_Izq = false;

//  INTERRUPCION ENCODER IZQUIERDO
void IRAM_ATTR leerEncoder_Izq() {
  if (digitalRead(pinCLK_Izq) == digitalRead(pinDT_Izq)) {
    contador_Izq++;
  } else {
    contador_Izq--;
  }
  cambio_Izq = true;
}

//**************************************************************//
//  SETUP ENCODERS
void Setup_Encoders(){

  //***************************************
  //  ENCODER RUEDA DERECHA
    pinMode(pinCLK_Der, INPUT_PULLUP);
    pinMode(pinDT_Der, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(pinCLK_Der), leerEncoder_Der, CHANGE);
    
  //*************************************** 
  //  ENCODER RUEDA IZQUIERDA
    pinMode(pinCLK_Izq, INPUT_PULLUP);
    pinMode(pinDT_Izq, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(pinCLK_Izq), leerEncoder_Izq, CHANGE);
    

}

//**************************************************************************************************
//  PENDIENTE
void setServo(int channel, int position) {}

//*******************************************************
//  Conector " A " - ESP32 -> Sensores Ultra Sonido
//  1,2 Vcc
//  3,4 GND
//  5   D 34     ECHO    FD
//  6   D 35     ECHO    FI
//  7   D 32     ECHO    TD
//  8   D 33     ECHO    TI
//  9   D 25     TRIGGER FD
//  10  D 26     TRIGGER FI
//  11  D 27     TRIGGER TD
//  12  D 14     TRIGGER TI

// ---------- Configuración (ajusta a tu conexión) ----------

#define ECHO_FD 34
#define TRIG_FD 25

#define ECHO_FI 35
#define TRIG_FI 26

#define ECHO_TD 32
#define TRIG_TD 27

#define ECHO_TI 33
#define TRIG_TI 14
//**************************************************************************************************
//  LISTO
void hcsr04Begin()
{
  pinMode(TRIG_FD, OUTPUT);
  pinMode(ECHO_FD, INPUT);

  pinMode(TRIG_FI, OUTPUT);
  pinMode(ECHO_FI, INPUT);

  pinMode(TRIG_TD, OUTPUT);
  pinMode(ECHO_TD, INPUT);

  pinMode(TRIG_TI, OUTPUT);
  pinMode(ECHO_TI, INPUT);
  Serial.println("HC-SR04 PINES OK");
  Serial.println(" ");
}

float duration, distance;
//**************************************************************************************************
//  LISTO
float hcsr04_cm(int Echo_, int Trigger_)
{
  digitalWrite(Trigger_, LOW);
  delayMicroseconds(2);
  digitalWrite(Trigger_, HIGH);
  delayMicroseconds(10);
  digitalWrite(Trigger_, LOW);

  duration = pulseIn(Echo_, HIGH);
  distance = (duration * .0343) / 2;
  // Serial.print("Distance: "); Serial.println(distance);

  if (distance > 150)
  {
    distance = 150;
    Serial.print("Distance: ");
    Serial.println("fuera de rango");
  }

  // Serial.print("ECHO: ");     Serial.println(Echo_);
  // Serial.print("TRIGGER: ");  Serial.println(Trigger_);

  return distance;
}

float distance_FD;
float distance_FI;
float distance_TD;
float distance_TI;
//**************************************************************************************************
//  LISTO
float Read_4Sensores_Distancia_US()
{
  hcsr04_cm(ECHO_FD, TRIG_FD);
  distance_FD = distance;

  hcsr04_cm(ECHO_FI, TRIG_FI);
  distance_FI = distance;

  hcsr04_cm(ECHO_TD, TRIG_TD);
  distance_TD = distance;

  hcsr04_cm(ECHO_TI, TRIG_TI);
  distance_TI = distance;

  return distance;
}

//**************************************************************************************************
//  LISTO
void Prueba_SDistancia_US()
{

  Read_4Sensores_Distancia_US();

  Serial.print("distance_FD: ");
  Serial.println(distance_FD);
  Serial.println("");
  Serial.print("distance_FI: ");
  Serial.println(distance_FI);
  Serial.println("");
  Serial.print("distance_TD: ");
  Serial.println(distance_TD);
  Serial.println("");
  Serial.print("distance_TI: ");
  Serial.println(distance_TI);
  Serial.println("");
}

//**************************************************************************************************
//  PRUEBA DE MOVIMIENTOS CON ENCODER
// contador_Der
// contador_Izq
int VA_Av=0;  int Vel_AV=0; boolean Flag_Av=0;
void Avanzar(int SP_Av,int Vel_AV){

  Serial.println("F Avanzar");
  contador_Izq=0;

  while(VA_Av>=0){
    //Posicion_Izq= -Posicion_Izq;  // 07.08 agrego cambio de signo
    VA_Av=SP_Av-contador_Izq;       //  Toma Encoder Trasero_Izq

    if(VA_Av>0){             
      Motores(1,Vel_AV);            //  Avanza,Velocidad 
      delay(30);                    //  Error 3/40.3/50.
      Flag_Av=0;
      }  
      
    if(VA_Av==0){
      Flag_Av=1;
      Motores(0,0);                 //  Detenido
      }

    if(VA_Av<0){
      Flag_Av=1;
      Motores(0,0);                 //  Detenido
      }

    delay(50); 

    Serial.println("en F_Avanzar ");
    Serial.print("SP: ");Serial.print(SP_Av);Serial.print(" Vel: ");Serial.println(Vel_AV);
    Serial.print("VA_Av: ");Serial.println(VA_Av);
    Serial.print("Flag_Av: ");Serial.println(Flag_Av);
  }

}

int VA_Ret=0; int Vel_Ret=0; boolean Flag_Ret=0;
void Retroceder(int SP_Ret, int Vel_Ret){

  Serial.println("F Retroceder");
  contador_Izq=0;

  while(VA_Ret<=0){
    //Posicion_Izq= -Posicion_Izq;  // 07.08 agrego cambio de signo
    VA_Ret=(-SP_Ret)-contador_Izq;       //  Toma Encoder Trasero_Izq

    if(VA_Ret<0){             
      Motores(2,Vel_Ret);            //  Retroceder,Velocidad 
      delay(30);                    //  Error 3/40.3/50.
      Flag_Ret=0;
      }  
      
    if(VA_Ret==0){
      Flag_Ret=1;
      Motores(0,0);                 //  Detenido
      }

    if(VA_Ret>0){
      Flag_Ret=1;
      Motores(0,0);                 //  Detenido
      }

    delay(50); 

    Serial.println("en F_Retroceder ");
    Serial.print("SP: ");Serial.print(SP_Ret);Serial.print(" Vel: ");Serial.println(Vel_Ret);
    Serial.print("VA_Ret: ");Serial.println(VA_Ret);
    Serial.print("Flag_Ret: ");Serial.println(Flag_Ret);
  }

}

int VA_G_Der=0; int Vel_G_Der=0;  boolean Flag_G_Der=0;
void Girar_Derecha(int SP_G_Der, int Vel_G_Der){  
  Serial.println("F GiroDer");
  contador_Izq=0;
  contador_Der=0;

}

int VA_G_Izq=0; int Vel_G_Izq=0;  boolean Flag_G_Izq=0;
void Girar_Izquierda(int SP_G_Izq, int Vel_G_Izq){  }

//**********************************************************************************
//  Programa 1
//      DETECTAR OBJETOS Y ESQUIVAR
//      Sentido
//          = 0 : Detenido       = 1 : AVANZA        = 2 : RETROCEDE
//          = 3 : GIRO IZQUIERDA = 4 : GIRO DERECHA  = 5 : FRENA !!
//      ALGORITMO
//          Detecta Objetos adelante,
//          Der > dist minima -> Avanza
//          Izq > dist minima
//
//          (Der+Izq)/2 < dist minima -> Detener
//
//          Der < dist minima -> Gira Izq x Grados
//          Izq > dist minima
//
//          Der > dist minima -> Gira Der x Grados
//          Izq < dist minima

//**************************************************************************************************
//  PENDIENTE.
void Programa_1()
{

  Read_4Sensores_Distancia_US();
  Read_4Sensores_PresenciaIR();

  /*
  Lect_P0
  Lect_P1
  Lect_P2
  Lect_P3

  distance_FD
  distance_FI
  distance_TD
  distance_TI
  */

  Serial.print("Presencia_FD: ");
  Serial.println(Lect_P0);
  Serial.print("Presencia_FI: ");
  Serial.println(Lect_P1);
  Serial.print("Presencia_TD: ");
  Serial.println(Lect_P2);
  Serial.print("Presencia_TI: ");
  Serial.println(Lect_P3);

  Serial.print("distance_FD: ");
  Serial.println(distance_FD);
  Serial.print("distance_FI: ");
  Serial.println(distance_FI);
  Serial.print("distance_TD: ");
  Serial.println(distance_TD);
  Serial.print("distance_TI: ");
  Serial.println(distance_TI);
}

//*************************************//


