//**********************************************************************
//****      libreria I2C
#include <Wire.h>

// Definir pines para el primer bus I2C (Wire)
#define SDA_1 21
#define SCL_1 22

// Definir pines para el segundo bus I2C (Wire1)
#define SDA_2 18
#define SCL_2 19

#include "PCF8574.h"
PCF8574 PCF_22(0x22);      // Sensores Ultrasonicos
PCF8574 PCF_24(0x24);      // Sensores Infrarrojos

#include "MCP23017.h"
MCP23017 MCP_20(0x20);     // Expansor de pines

#include "PCA9685.h"
PCA9685 PCA9685_40(0x40);  // Motores
PCA9685 PCA9685_41(0x41);  // Servos      // REVISAR DIRECCION

const int ledPin = 2;      // LED azul integrado en la placa

void Check_PCF_22(){
  if (PCF_22.isConnected()) {
    Serial.println("PCF8574_22 SENSORES ULTRASONICOS Conectado!");
    Serial.print("PCF8574_LIB_VERSION: ");Serial.println(PCF8574_LIB_VERSION);
    Serial.print("PCF8574_DIRECCION: "); Serial.println(PCF_22.getAddress(), HEX);
    Serial.println(" ");

    PCF_22.selectAll();
    delay(10);
    PCF_22.selectNone();
    delay(10);
  }
  else {
    Serial.println("PCF8574_22 SENSORES ULTRASONICOS NO_Conectado! REVISAR !!!");
  }
}

void Check_PCF_24(){
  if (PCF_24.isConnected()) {
    Serial.println("PCF8574_24 SENSORES IR Conectado!");
    Serial.print("PCF8574_LIB_VERSION: ");Serial.println(PCF8574_LIB_VERSION);
    Serial.print("PCF8574_DIRECCION: "); Serial.println(PCF_24.getAddress(), HEX);
    Serial.println(" ");

    PCF_24.selectAll();
    delay(10);
    PCF_24.selectNone();
    delay(10);
  }
  else {
    Serial.println("PCF8574_24 SENSORES IR NO_Conectado! REVISAR !!!");
  }
}

void Check_PCA9685_41(){
  if (PCA9685_41.begin() == true) {
    Serial.println("PCA9685_41 SERVOS Conectado!");
    Serial.print("PCA9685_LIB_VERSION: ");Serial.println(PCA9685_LIB_VERSION);
    Serial.print("PCA9685_DIRECCION: "); Serial.println(PCA9685_41.getAddress(), HEX);
    Serial.println(" ");
  }
  else {
    Serial.println("PCA9685_41 SERVOS NO_Conectado! REVISAR !!!");
  }
}

void Check_MCP23017(){
  if (MCP_20.begin() == true) {
    Serial.println("MCP23017 Conectado!");
    Serial.print("MCP23017_LIB_VERSION: ");Serial.println(MCP23017_LIB_VERSION);
    Serial.print("MCP23017_DIRECCION: "); Serial.println(MCP_20.getAddress(), HEX);
    Serial.println(" ");
  }
  else {
    Serial.println("MCP23017 NO_Conectado! REVISAR !!!");
  }
}

void Check_PCA9685_40(){
  if (PCA9685_40.begin() == true) {
    Serial.println("PCA9685_40 MOTOR Conectado!");
    Serial.print("PCA9685_LIB_VERSION: ");Serial.println(PCA9685_LIB_VERSION);
    Serial.print("PCA9685_DIRECCION: "); Serial.println(PCA9685_40.getAddress(), HEX);
    Serial.println(" ");
  }
  else {
    Serial.println("PCA9685_40 MOTOR NO_Conectado! REVISAR !!!");
  }
}

// Chequeo de pines de los modulos I2C
void Prueba_pins_PCF_22(){
//  Serial.println("TEST 0x22 read(pin)");
  for (int pin = 0; pin < 8; pin++){
    int val = PCF_22.read(pin);
    Serial.print(val);
    Serial.print('\t');
  }
  Serial.println("TEST 0x22 read(pin)");}

void Prueba_pins_PCF_24(){
//  Serial.println("TEST 0x24 read(pin)");
  for (int pin = 0; pin < 8; pin++){
    int val = PCF_24.read(pin);
    Serial.print(val);
    Serial.print('\t');
  }
  Serial.println("TEST 0x24 read(pin)");
}

void Prueba_pins_MCP_20(){

  for (int pin = 0; pin < 16; pin++){
    int val = MCP_20.read1(pin);
    Serial.print(val);
    Serial.print('\t');
  }
  Serial.println("TEST 0x20 read(pin)");
}

void Prueba_pins_PCA9685_40(){
  Serial.println("TEST 0x40 write(pin)");
 
 
} 

void Prueba_pins_PCA9685_41(){
  Serial.println("TEST 0x41 write(pin)");

}

/* 
FUNCION UTIL, SE PUEDE USAR PARA VALIDAR ACCIONES Y DIAGNOSTICO 
si es true entonces el modulo esta conectado y funcionando correctamente

PCF_20.isConnected();   
PCF_24.isConnected();

PCA9685_40.isConnected();
PCA9685_41.isConnected();

MCP_20.isConnected();
*/

void I2C_Scan(){
  // put your main code here, to run repeatedly:
  byte error, address;
  int nDevices;
 
  Serial.println("Scanning...");

  nDevices = 0;
  for(address = 1; address < 127; address++ )
  {
    // The i2c_scanner uses the return value of
    // the Write.endTransmisstion to see if
    // a device did acknowledge to the address.
    Wire.beginTransmission(address);
    error = Wire.endTransmission();
 
    if (error == 0)
    {
      Serial.print("I2C device found at address 0x");
      if (address<16)
        Serial.print("0");
      Serial.print(address,HEX);
      Serial.println("  !");
 
      nDevices++;
    }
    else if (error==4)
    {
      Serial.print("Unknown error at address 0x");
      if (address<16)
        Serial.print("0");
      Serial.println(address,HEX);
    }    
  }
  if (nDevices == 0)
    Serial.println("No I2C devices found\n");
  else
    Serial.println("done\n");
  Wire.endTransmission();
  
}

void I2C_Scan1( int C ){
  byte error, address;
  int nDevices;
 
  Serial.println("Scanning...");

  if( C == 0 ){
    Wire.begin(SDA_1, SCL_1);   // para PCF 1 y 2 
    Serial.println("I2C SCANNER Canal 0 -> Wire      SDA_1 21 y SCL_1 22");
    nDevices = 0;
    for(address = 1; address < 127; address++ )
    {
      // The i2c_scanner uses the return value of
      // the Write.endTransmisstion to see if
      // a device did acknowledge to the address.
      Wire.beginTransmission(address);
      error = Wire.endTransmission();
  
      if (error == 0)
      {
        Serial.print("I2C device found at address 0x");
        if (address<16)
          Serial.print("0");
        Serial.print(address,HEX);
        Serial.println("  !");
  
        nDevices++;
      }
      else if (error==4)
      {
        Serial.print("Unknown error at address 0x");
        if (address<16)
          Serial.print("0");
        Serial.println(address,HEX);
      }    
    }
    if (nDevices == 0)
      Serial.println("No I2C devices found\n");
    else
      Serial.println("done\n");
    Wire.endTransmission();

  }
  else if( C == 1 ){
    Wire1.begin(SDA_2, SCL_2);  // para PCA1 - MOTORES PCA2 - Servos
    Serial.println("I2C SCANNER Canal 1 -> Wire1     SDA_2 18 y SCL_2 19");
    nDevices = 0;
    for(address = 1; address < 127; address++ )
    {
      // The i2c_scanner uses the return value of
      // the Write.endTransmisstion to see if
      // a device did acknowledge to the address.
      Wire1.beginTransmission(address);
      error = Wire1.endTransmission();
  
      if (error == 0)
      {
        Serial.print("I2C device found at address 0x");
        if (address<16)
          Serial.print("0");
        Serial.print(address,HEX);
        Serial.println("  !");
  
        nDevices++;
      }
      else if (error==4)
      {
        Serial.print("Unknown error at address 0x");
        if (address<16)
          Serial.print("0");
        Serial.println(address,HEX);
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
//  PCF PINOUT  
//  P0 P1 P2 P3 P4 P5 P6 P7 INT
//**************************************************************************************************
//  PCF8574_22 SENSORES ULTRASONICOS
//   PO Frente  Der.Sensor US ECHO  
//   P1 Frente  Der.Sensor US TRIG
//   P2 Frente  Izq.Sensor US ECHO
//   P3 Frente  Izq.Sensor US TRIG
//   P4 Trasero Der.Sensor US ECHO
//   P5 Trasero Der.Sensor US TRIG
//   P6 Trasero Izq.Sensor US ECHO
//   P7 Trasero Izq.Sensor US TRIG
//  INT

//  Frente  Der.Sensor US
#define echoPin_FD PCF_22.0  // attach pin Arduino to pin Echo of HC-SR04
#define trigPin_FD PCF_22.1  // attach pin Arduino to pin Trig of HC-SR04
long duration_FD;             // variable for the duration of sound wave travel
int distance_FD;              // variable for the distance measurement

//  Frente  Izq.Sensor US
#define echoPin_FI PCF_22.2  // attach pin Arduino to pin Echo of HC-SR04
#define trigPin_FI PCF_22.3  // attach pin Arduino to pin Trig of HC-SR04
long duration_FI;             // variable for the duration of sound wave travel
int distance_FI;              // variable for the distance measurement
 
//  Trasero Der.Sensor US
#define echoPin_TD PCF_22.4  // attach pin Arduino to pin Echo of HC-SR04
#define trigPin_TD PCF_22.5  // attach pin Arduino to pin Trig of HC-SR04
long duration_TD;             // variable for the duration of sound wave travel
int distance_TD;              // variable for the distance measurement

//  Trasero Izq.Sensor US
#define echoPin_TI PCF_22.6  // attach pin Arduino to pin Echo of HC-SR04
#define trigPin_TI PCF_22.7  // attach pin Arduino to pin Trig of HC-SR04
long duration_TI;             // variable for the duration of sound wave travel
int distance_TI;            // variable for the distance measurement

//  int x = PCF.read();
//  PCF.write(PIN, HIGH);

int Sensor_FD(){

  PCF_22.write(1, HIGH);
  delayMicroseconds(2);

  PCF_22.write(1, HIGH);           // Sets the trigPin HIGH (ACTIVE) for 10 microseconds
  delayMicroseconds(10);

  PCF_22.write(1, LOW);

  duration_FD = pulseIn(0, HIGH);  // Reads the echoPin, returns the sound wave travel time in microseconds
  distance_FD = duration_FD * 0.034 / 2;    // Speed of sound wave divided by 2 (go and back)

  if(distance_FD >200){
    distance_FD = 200;
    }

  return distance_FD;
//  PARA DEBUG
//  Serial.print("Distance_FD: ");
//  Serial.print(distance_FD);
//  Serial.println(" cm");
}

void Prueba_SDistancia(){

  Sensor_FD();

}

//**************************************************************************************************
//  PCF8574_24 SENSORES ULTRASONICOS
//  INT
//   PO Frente  Der.Sensor IR  
//   P1 Frente  Izq.Sensor IR 
//   P2 Trasero Der.Sensor IR 
//   P3 Trasero Izq.Sensor IR 
//   P4 
//   P5 
//   P6 
//   P7 
void Prueba_SPresenciaIR(){

}


//**************************************************************************************************

void Prueba_Giroscopio(){}

//**************************************************************************************************

void Leer_Giroscopio(){}

//**************************************************************************************************

void Motores(int Sentido, int Velocidad){}

//**************************************************************************************************

void setServo(int channel, int position){}

//**************************************************************************************************

void Programa_1(){}

//**********************************************************************
// Definir pines RX y TX para el Bluetooth
/*
#include <SoftwareSerial.h> // REVISAR COMO SE USA ESTA LIBRERIA, PUEDE SER QUE NO SEA NECESARIA
SoftwareSerial BTSerial1(34, 35); // JC01 JC02
SoftwareSerial BTSerial2(32, 32); // JC03 JC04
long baudrate=115200;
*/