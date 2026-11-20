
//**********************************************************************
//****  PINOUT ESP32
//
//  Izquierdo
//  EN
//  5  GPIO36   ADC1_0  VP  // INPUT ONLY
//  8  GPIO39   ADC1_3  VN  // INPUT ONLY
//  10 GPIO34   ADC1_6      // INPUT ONLY
//  11 GPIO35   ADC1_7      // INPUT ONLY
//  12 GPIO32   ADC1_4  RTC
//  13 GPIO33   ADC1_5  
//  14 GPIO25   ADC2_8  DAC 1
//  15 GPIO26   ADC2_9  DAC 2
//  16 GPIO27   ADC2_7
//  17 GPIO14   ADC2_6
//  18 GPIO12   ADC2_5
//
//  20 GPIO13   ADC2_4   

//  DERECHO
//  36 GPIO23   MOSI
//  39 GPIO22   I2C SCL   RTS 0
//  41 GPIO1    TXD CLK3
//  40 GPIO3    RXD CLK2
//  42 GPIO21   I2C SDA
//  38 GPIO19   MISO
//  35 GPIO18   SCK
//  34 GPIO5    SS
//  27 GPIO17   TXD 2
//  25 GPIO16   RXD 2
//  24 GPIO4    ADC2_0
//  22 GPIO2    ADC2_2
//  21 GPIO15   ADC2_3

//**********************************************************************
//****      libreria I2C


// Definir pines para el primer bus I2C (Wire)
#define SDA_1 21
#define SCL_1 22

// Definir pines para el primer bus I2C (Wire1)
#define SDA_2 16
#define SCL_2 17

#include <PCF8574_library.h>

PCF8574 PCF_22(0x22);      // Sensores Ultrasonicos
PCF8574 PCF_24(0x24);      // Sensores Infrarrojos

#include "MCP23017.h"
MCP23017 MCP_20(0x20);     // Expansor de pines

#include "PCA9685.h"
PCA9685 PCA9685_40(0x40,&Wire1);  // Motores     // Direccion, Canal I2C
PCA9685 PCA9685_41(0x41,&Wire1);  // Servos      // Direccion, Canal I2C

void Check_PCF_22(){
  if (PCF_22.isOnline()) {
    Serial.println("PCF8574_22 SENSORES ULTRASONICOS Conectado!");
//    Serial.print("PCF8574_LIB_VERSION: ");Serial.println(PCF8574_LIB_VERSION);
//    Serial.print("PCF8574_DIRECCION: "); Serial.println(PCF_22.getAddress(), HEX);
    Serial.println(" ");

  }
  else {
    Serial.println("PCF8574_22 SENSORES ULTRASONICOS NO_Conectado! REVISAR !!!");
  }
}

void Check_PCF_24(){
  if (PCF_24.isOnline()) {
    Serial.println("PCF8574_24 SENSORES IR Conectado!");
//    Serial.print("PCF8574_LIB_VERSION: ");Serial.println(PCF8574_LIB_VERSION);
//    Serial.print("PCF8574_DIRECCION: "); Serial.println(PCF_24.getAddress(), HEX);
    Serial.println(" ");
  }
  else {
    Serial.println("PCF8574_24 SENSORES IR NO_Conectado! REVISAR !!!");
  }
}

void Check_MCP23017(){
  if (MCP_20.begin() == true) {
    Serial.print("MCP23017 Conectado!"); Serial.print("DIRECCION: "); Serial.println(MCP_20.getAddress(), HEX);
    Serial.print("MCP23017_LIB_VERSION: ");Serial.println(MCP23017_LIB_VERSION);
    Serial.println(" ");
  }
  else {
    Serial.println("MCP23017 NO_Conectado! REVISAR !!!");
  }
}

void Check_PCA9685_41(){
  if (PCA9685_41.begin() == true) {
    Serial.print("PCA9685_SERVOS Conectado!"); Serial.print("DIRECCION: "); Serial.println(PCA9685_41.getAddress(), HEX);
    Serial.print("PCA9685_LIB_VERSION: ");Serial.println(PCA9685_LIB_VERSION);
    Serial.println(" ");
  }
  else {
    Serial.print("PCA9685 SERVOS NO_Conectado! REVISAR !!!"); Serial.print("DIRECCION: "); Serial.println(PCA9685_41.getAddress(), HEX);
  }
}

void Check_PCA9685_40(){
  if (PCA9685_40.begin() == true) {
    Serial.print("PCA9685_MOTOR Conectado!"); Serial.print("DIRECCION: "); Serial.println(PCA9685_40.getAddress(), HEX);
    Serial.print("PCA9685_LIB_VERSION: ");Serial.println(PCA9685_LIB_VERSION);

    Serial.println(" ");
  }
  else {
    Serial.print("PCA9685_40 MOTOR NO_Conectado! REVISAR !!!"); Serial.print("DIRECCION: "); Serial.println(PCA9685_40.getAddress(), HEX);
  }
}

void Init_I2C(){

//**** Comunicacion I2C
  // INICIO I2C 0 
  // Usa GPIO 21 (SDA) y GPIO 22 (SCL) por defecto
  // para PCF 1 y 2
  Wire.begin(SDA_1, SCL_1,100000);    
  Wire.write(0xFF); // Pone los 8 pines (P0 a P7) en HIGH (modo lectura)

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
  Wire1.begin(SDA_2, SCL_2,100000);    

  //**** Inicio PCA_40
  PCA9685_40.begin();
  Check_PCA9685_40();
  
  //**** Inicio PCA_41
  PCA9685_41.begin();
  Check_PCA9685_41();

}

// Chequeo de pines de los modulos I2C
void Prueba_pins_PCF_22(){
//  Serial.println("TEST 0x22 read(pin)");

  for (int pin = 0; pin < 8; pin++){
    int val = PCF_22.digitalRead(pin);
    Serial.print(val);
    Serial.print('\t');
  }
  Serial.println("TEST 0x22 digitalRead(pin)");}

void Prueba_pins_PCF_24(){
//  Serial.println("TEST 0x24 read(pin)");

  for (int pin = 0; pin < 8; pin++){
    int val = PCF_24.digitalRead(pin);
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



//**************************************************************************************************
//  PCF8574_24 SENSORES INFRARROJOS
//  INT
//   PO Frente  Der.Sensor IR  
//   P1 Frente  Izq.Sensor IR 
//   P2 Trasero Der.Sensor IR 
//   P3 Trasero Izq.Sensor IR 
//   P4 
//   P5 
//   P6 
//   P7 
void Init_pins(){
    PCF_22.pinMode(P0,INPUT,HIGH);
    PCF_22.pinMode(P1,INPUT,HIGH);
    PCF_22.pinMode(P2,INPUT,HIGH);
    PCF_22.pinMode(P3,INPUT,HIGH);
/*
    PCF_22.digitalWrite(P0,LOW);
    PCF_22.digitalWrite(P1,LOW);
    PCF_22.digitalWrite(P2,LOW);
    PCF_22.digitalWrite(P3,LOW);
*/
}

void Prueba_SPresenciaIR(){

    bool Lect_P0 = PCF_22.digitalRead(P0);
    bool Lect_P1 = PCF_22.digitalRead(P1);
    bool Lect_P2 = PCF_22.digitalRead(P2);
    bool Lect_P3 = PCF_22.digitalRead(P3);

    Serial.println("Lectura PCF_22");
    Serial.print("P0: ");Serial.println(Lect_P0); // 0 = Activo
    Serial.print("P1: ");Serial.println(Lect_P1);
    Serial.print("P2: ");Serial.println(Lect_P2);
    Serial.print("P3: ");Serial.println(Lect_P3);
    Serial.println(" ");

}

//**************************************************************************************************

void Prueba_SDistancia_US(){


}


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

