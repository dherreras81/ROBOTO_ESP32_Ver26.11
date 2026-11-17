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

// Inicializar segundo bus I2C usando Wire1 y los nuevos pines
  Wire1.begin(SDA_2, SCL_2);  // para PCA1 - MOTORES PCA2 - Servos

//**** Inicio PCF8574
  PCF_22.begin(0x00);       // Iniciar y valor inicial de los pines LOW
  PCF_24.begin(0xFF);       // Iniciar y valor inicial de los pines LOW (0xFF lectura)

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

//**************************************************************//
//  Configuracion CLI  
  Conf_CLI(); 
  Serial.println("**************************************************************");

}

void loop(){
  digitalWrite(ledPin, HIGH);
  delay(100);
  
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
/*
  int Sensor1 = digitalRead(SensorPin);
  Serial.print("Input: "); Serial.println(Sensor1); 
*/
/*
  if (PCF_24.isConnected()) {
    Serial.println("PCF8574_24 SENSORES IR Conectado!");
    
    uint8_t valorPuerto = PCF_24.read8();
    Serial.print("Valor Puerto: "); Serial.println(valorPuerto, BIN);
  }
*/
//  uint8_t Sensor1 = PCF_24.read(0);
//  Serial.print("Lectura Sensor Presencia: ");Serial.println(Sensor1);

  digitalWrite(ledPin, LOW);
  delay(100);

}