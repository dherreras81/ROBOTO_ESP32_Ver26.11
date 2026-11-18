//**********************************************************************
//****
#include <Arduino.h>

#include <ROBOTO_Ver26.11.h>

// Include Library
#include <SimpleCLI.h>

#include <CLI.h>  

//****  PRESIONAR Y SOLTAR AMBOS BOTONES PARA PROGRAMAR ****//
void setup(){
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200); 

//**** Comunicacion I2C
// Usa GPIO 21 (SDA) y GPIO 22 (SCL) por defecto
  Wire.begin(SDA_1, SCL_1);   // para PCF 1 y 2 
//  Wire.setClock(400000);

  //**** Inicio PCF8574
  PCF_22.begin(400000U);
  Wire.beginTransmission(0x22);
  Wire.write(0xFF); // Pone los 8 pines (P0 a P7) en HIGH (modo lectura)
  Wire.endTransmission();

  PCF_24.begin();
  Wire.beginTransmission(0x24);
  Wire.write(0xFF); // Pone los 8 pines (P0 a P7) en HIGH (modo lectura)
  Wire.endTransmission();

// Inicializar segundo bus I2C usando Wire1 y los nuevos pines
  Wire1.begin(SDA_2, SCL_2);  // para PCA1 - MOTORES PCA2 - Servos
  Wire.setClock(400000);

//**** Inicio PCA9685
  PCA9685_40.begin(); 
  PCA9685_41.begin(); 

//**** Inicio MCP23017
  MCP_20.begin(0x0000); 
//  MCP_20.pinMode8(0, 0xFF); // Iniciar puerto A como salida (0x00) y puerto B como entrada (0xFF)
//  MCP_20.pinMode8(1, 0xFF); // Iniciar puerto A como salida (0x00) y puerto B como entrada (0xFF)

  MCP_20.setPullup16(0x0000);
  MCP_20.pinMode16(0xFFFF);
  MCP_20.write16(0x0000);

//**** Checkeo de modulos I2C
  Check_PCF_22();
  Check_PCF_24();
  Check_PCA9685_40();
  Check_PCA9685_41();
  Check_MCP23017();

//  CONFIGURACION DE PINES PARA LECTURA
  PCF_22.pinMode(P0,INPUT);
  PCF_22.pinMode(P1,INPUT);
  PCF_22.pinMode(P2,INPUT);
  PCF_22.pinMode(P3,INPUT);

//**************************************************************//
//  Configuracion CLI  
  Serial.println("**************************************************************");
  Conf_CLI(); 
  Serial.println("**************************************************************");
//**************************************************************//

}

void loop(){
  digitalWrite(ledPin, HIGH);
  delay(300);
  
// Check if user typed something into the serial monitor
  if (Serial.available()) {
      // Read out string from the serial monitor
      String input = Serial.readStringUntil('\n');

      // Echo the user input
      Serial.print("# ");
      Serial.println(input);

      // Parse the user input into the CLI
      cli.parse(input);
    }

// Check for newly parsed commands
  if (cli.available()) {
      // Get command out of queue
      Command cmd = cli.getCmd();
  }

// Check for parsing errors
  if (cli.errored()) {
      // Get error out of queue
      CommandError cmdError = cli.getError();

      // Print the error
      Serial.print("ERROR: ");
      Serial.println(cmdError.toString());

      // Print correct command structure
      if (cmdError.hasCommand()) {
          Serial.print("Did you mean \"");
          Serial.print(cmdError.getCommand().toString());
          Serial.println("\"?");
      }
  }

//**************************************************************//
//  PROBAR CODIGO DIRECTAMENTE 


//**************************************************************//
  digitalWrite(ledPin, LOW);
  delay(300);

}






//  LECTURA DE SENSORES DE PRESENCIA IR
/*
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
*/


//  
/*
void setup() {
    // Configure PCF8574 pins
  PCF_24.pinMode(trigPinPCF, OUTPUT);
  PCF_24.pinMode(echoPinPCF, INPUT);

  // Initialize TRIG pin to LOW
  PCF_24.digitalWrite(trigPinPCF, LOW);

  if(PCF_24.isOnline()){
    Serial.println("PCF OK !");
  }
  else Serial.println("REVISAR !");
}

  // Generate trigger pulse using PCF8574
  PCF_24.digitalWrite(trigPinPCF, LOW);
  delayMicroseconds(2);
  PCF_24.digitalWrite(trigPinPCF, HIGH);
  delayMicroseconds(10);
  PCF_24.digitalWrite(trigPinPCF, LOW);

  // Measure ECHO pulse duration
  unsigned long duration = PCF_24.pulseIn(echoPinPCF, HIGH, 60000UL); // 30ms timeout
  unsigned long distanceCm = duration / 29 / 2;

  Serial.print("duration: "); Serial.println(duration);
  Serial.print("distanceCm: "); Serial.println(distanceCm);
  Serial.println(" ");

*/