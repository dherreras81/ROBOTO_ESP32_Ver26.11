//**********************************************************************
//****
#include <Arduino.h>
const int ledPin = 2;      // LED azul integrado en la placa

#include <ROBOTO_Ver26.11.h>

// Include Library
#include <SimpleCLI.h>

#include <CLI.h>  

  const uint8_t trigPinPCF =  5; //P1; // PCF8574 pin for TRIG
  const uint8_t echoPinPCF = 18; //P0; // PCF8574 pin for ECHO

//****  PRESIONAR Y SOLTAR AMBOS BOTONES PARA PROGRAMAR ****//
void setup(){
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200); 
  Serial.println("Serial Conf: OK!");
  Serial.println(" ");

  Init_I2C();

  // CONFIGURACION DE PINES PARA LECTURA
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
  //  Conf Pines Sensor Distancia US

  pinMode(trigPinPCF,OUTPUT);
  pinMode(echoPinPCF,INPUT);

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
//  Generate trigger pulse using PCF8574
//  const uint8_t trigPinPCF = P1; // PCF8574 pin for TRIG
//  const uint8_t echoPinPCF = P0; // PCF8574 pin for ECHO
// Both pins are on PCF8574


  // Generate trigger pulse using PCF8574
  digitalWrite(trigPinPCF, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPinPCF, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPinPCF, LOW);

  // Measure ECHO pulse duration
  long duration = pulseIn(echoPinPCF, HIGH, 30000); // 30ms timeout
  float  distanceCm = (duration * 0.0343) / 2;

  Serial.print("  duration :");Serial.println(duration); 
  Serial.print("distanceCm :");Serial.println(distanceCm); 
  Serial.println("  ");

//**************************************************************//

  digitalWrite(ledPin, LOW);
  delay(300);
}
