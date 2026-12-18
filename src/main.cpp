//**********************************************************************
//****
#include <Arduino.h>
const int ledPin = 2;      // LED azul integrado en la placa

#include <ROBOTO_Ver26.11.h>

#include <SimpleCLI.h> // Include Library

#include <CLI.h>  

//****  PRESIONAR Y SOLTAR AMBOS BOTONES PARA PROGRAMAR ****//
void setup(){
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200); 
  Serial.println("Serial Conf: OK!");
  Serial.println(" ");

  // Inicio I2C
  Init_I2C();

  // Inicio los 4 sensores
  hcsr04Begin();

  // Inicio los encoders
  Setup_Encoders();

  //**************************************************************//
  //  Configuracion CLI  
  Serial.println("**************************************************************");
  Conf_CLI(); 
  Serial.println("**************************************************************");
  //**************************************************************//

  PCA9685_40.begin();
  PCA9685_41.begin();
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

//  Motores(1,60); // Avanza 60% de velocidad
/*
 if (cambio_Der) {
    noInterrupts();
    int valorActual = contador_Der;
    cambio_Der = false;
    interrupts();
    Serial.println(valorActual);
  }

 if (cambio_Izq) {
    noInterrupts();
    int valorActual = contador_Izq;
    cambio_Izq = false;
    interrupts();
    Serial.println(valorActual);
  }
*/

//**************************************************************//
  digitalWrite(ledPin, LOW);
  delay(300);
}