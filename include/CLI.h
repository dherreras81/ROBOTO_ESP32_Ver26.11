
// Create CLI Object
SimpleCLI cli;

//**********************************************************************
// Commandos
Command Menu;           //  
Command Clear;          //  
Command P_Scanner_I2C;  //  OK
Command P_SRueda;       //  
Command P_BlueTooth;    //  OK
Command P_SDistancia;   //  
Command P_SLinea;       //  
Command P_Giroscopio;   //  OK solo hay q conectarlo
Command P_Motores;      //  Probando
Command P_ServosCuello; //  OK

Command P_PCF8574;      //  OK
Command P_MCP23017;     //  OK

Command P_SPresenciaIR;  //  OK

#define CHAR_ABORTAR  'q'       // o 0x03 para Ctrl+C
#define LINEA_MAX     64
#define TIMEOUT_CONFIRM_MS  10000   // 0 = esperar indefinidamente
#define RB_SIZE             256       // potencia de 2

//**********************************************************************************
// Callback Funcion para mostrar el menu de programas
void MenuCallback(cmd* a){
  Command cmd(a);
  Serial.println("*****************************");
  Serial.println("*     Version 02.10.26      *");
  Serial.println("*****************************");
  Serial.println("* PRUEBAS DE FUNCIONAMIENTO *");
  Serial.println("1. Scanner_I2C        ");
  Serial.println("2. Prueba_BlueTooth   ");
  Serial.println("3. Prueba_SDistancia  ");
  Serial.println("4. Prueba_SRueda      ");
  Serial.println("5. Prueba_SLinea      ");
  Serial.println("6. Prueba_Giroscopio  ");
  Serial.println("7. Prueba_Motores     ");
  Serial.println("8. Prueba_ServosCuello");  
  Serial.println("9. Funcion_Prueba");
 
  Serial.println("10. Prueba_PCF8574 ");      // Probar PCF8574 1 y 2
  Serial.println("11. Prueba_MCP23017 ");     // Probar MCP23017
  
  Serial.println("12. Prueba_SPresencia ");   // Probar Sensor de Presencia

  Serial.println("# ");  
}

//**********************************************************************************
// ---------- Confirmación y/n        ----------
// Devuelve true si el usuario confirma (y), false si no (n o timeout).
bool confirmarSalida(){
  Serial.println();
  Serial.print("Salir? (y/n): ");

  unsigned long inicio = millis();

  while (true) {
    if (Serial.available()) {
      char c = Serial.read();
      if (c == 'y' || c == 'Y') {
        Serial.println("y");
        return true;
      }
      if (c == 'n' || c == 'N') {
        Serial.println("n");
        return false;
      }
      // cualquier otro carácter se ignora
    }

    if (TIMEOUT_CONFIRM_MS > 0 && millis() - inicio > TIMEOUT_CONFIRM_MS) {
      Serial.println("(timeout, se continua)");
      return false;
    }
  }
}
//**********************************************************************************
// ---------- Cancelación de programa ----------
// Devuelve true si llegó el carácter de abortar. Descarta el resto de bytes pendientes.
bool cancelado(){
  while (Serial.available()) {
    if (Serial.read() == CHAR_ABORTAR) {
      if (confirmarSalida()) {
        return true;
      }
      Serial.println("Continuando...");
    }
  }
  return false;
}

//**********************************************************************************
//  Command Prueba_SDistancia
void P_SPresenciaIRCallback(cmd* c){

    Check_PCF_24();

    while(true){
        if (cancelado()) {
            Serial.println("Programa cancelado por el usuario.");
            Serial.println("# Esperando Comando");
            return;                    // <- aquí se interrumpe el callback
        }

        int Lectura = PCF_24.read(0);
        Serial.print("Lectura Sensor Presencia: ");Serial.println(Lectura);
        delay(500);
    }

}
//**********************************************************************************
//  Command Prueba_PCF8574;
void P_PCF8574Callback(cmd* c){
    Serial.println("EN PRUEBA PCF8574");

    Check_PCF_22();
    Check_PCF_24();

    //*********************************//
//  Prueba de lectura 
    while(true){
        if (cancelado()) {
            Serial.println("Programa cancelado por el usuario.");
            Serial.println("# Esperando Comando");
            return;                    // <- aquí se interrumpe el callback
        }
        Prueba_pins_PCF_22();
        Prueba_pins_PCF_24();
        delay(500);

    }

}

//**********************************************************************************
//  Command Prueba_MCP23017
void P_MCP23017Callback(cmd* c){
    Serial.println("EN PRUEBA MCP23017");

    Serial.println("Prueba de MCP_1 en 0x20");

    if(!MCP_20.begin(0x00)){    //  Lo inicio como lectura, con todos los pines en LOW
        Serial.println("could not initialize...");
        }
    if (!MCP_20.isConnected()){
        Serial.println("=> MCP_1 en 0x20 no conectado !!");
        }
    else{
        Serial.println("=> MCP_1 en 0x20 conectado !!");
        }

    while(true){
        if (cancelado()) {
            Serial.println("Programa cancelado por el usuario.");
            Serial.println("# Esperando Comando");
            return;                    // <- aquí se interrumpe el callback
        }
        Prueba_pins_MCP_20();
        delay(500);

    }


}

//**********************************************************************************
//  Callback Funcion para limpiar la pantalla
void ClearCallback(cmd* c){
  Serial.println("Clear");
  byte i;
  for(i=0;i<10;i++){
    Serial.println(" ");
  }
}

//**********************************************************************************
//  Command Scanner_I2C;    
void P_Scanner_I2CCallback(cmd* c){
    Command cmd(c);
    Argument argA = cmd.getArgument("Canal");
    int C = argA.getValue().toInt(); // Canal
    // Canal 0 -> Wire      SDA_1 21 y SCL_1 22
    // Canal 1 -> Wire1     SDA_2 18 y SCL_2 19

    Serial.println("I2C SCANNER");
    Serial.println(" ");

    Serial.print("Canal: "); Serial.println(C);

    I2C_Scan1(C); // para seleccionar uno de los 2 canales I2C 

}

//**********************************************************************************
//  Command Prueba_BlueTooth; 
void P_BlueToothCallback(cmd* c){
    Serial.println("EN PRUEBA BLUETOOTH");

    while(true){
    if (cancelado()) {
        Serial.println("Programa cancelado por el usuario.");
        Serial.println("# Esperando Comando");
        return;                    // <- aquí se interrumpe el callback
        }
        //Prueba_BTSerial();
//        BTSerial1.printf("hola desde BT01");
//        BTSerial2.printf("hola desde BT02");
        delay(1000);
    }

}

//**********************************************************************************
//  Command Prueba_SDistancia;
void P_SDistanciaCallback(cmd* c){

    Check_PCF_22();

    while(true){
        if (cancelado()) {
            Serial.println("Programa cancelado por el usuario.");
            Serial.println("# Esperando Comando");
            return;                    // <- aquí se interrumpe el callback
        }
        
        Prueba_SDistancia();
        
        Serial.print("Distancia: ");Serial.println(distance_FD);

        Serial.println("EN PRUEBA SENSORES DISTANCIA");
        //Prueba_Sensores_Distancia(); 

        delay(1000);
    }    
}

//**********************************************************************************
//  Command Prueba_SRueda;
void P_SRuedaCallback(cmd* c){

    while(true){
        if (cancelado()) {
            Serial.println("Programa cancelado por el usuario.");
        Serial.println("# Esperando Comando");
            return;                    // <- aquí se interrumpe el callback
        }

        Serial.println("EN PRUEBA SENSORES RUEDA");
        //Prueba_Sensores_Rueda();

        delay(1000);
    } 
}

//**********************************************************************************
//  Command Prueba_SLinea;
void P_SLineaCallback(cmd* c){

    while(true){
        if (cancelado()) {
            Serial.println("Programa cancelado por el usuario.");
            Serial.println("# Esperando Comando");
            return;                    // <- aquí se interrumpe el callback
        }

        Serial.println("EN PRUEBA SENSORES LINEA");
        //Prueba_Sensores_Linea();

        delay(1000);
    } 
}

//**********************************************************************************
//  Command Prueba_Giroscopio;
//
void P_GiroscopioCallback(cmd* c){
    Serial.println("EN PRUEBA GIROSCOPIO");
    Prueba_Giroscopio();

    while(true){
        if (cancelado()) {
            Serial.println("Programa cancelado por el usuario.");
            Serial.println("# ");
            return;                    // <- aquí se interrumpe el callback
        }
        Leer_Giroscopio();
        delay(500);
    } 

}

//**********************************************************************************
//  Command Prueba_Motores;
//
void P_MotoresCallback(cmd* c){

    Command cmd(c);
    Argument argA = cmd.getArgument("Sentido");
    Argument argB = cmd.getArgument("Velocidad");

    int Sentido   = argA.getValue().toInt(); // Canal
    int Velocidad = argB.getValue().toInt(); // Posicion

    Serial.println("Ingresa ");
    Serial.print("Sentido: "); Serial.println(Sentido);
    Serial.print("Velocidad: "); Serial.println(Velocidad);

    while(true){
        if (cancelado()) {
            Motores(0, 0); // Detener motores
            Serial.println("Programa cancelado por el usuario.");
            Serial.println("# Esperando Comando");
            return;                    // <- aquí se interrumpe el callback
        }

        Serial.println("EN PRUEBA MOTORES");
/*
        Motores(Sentido, Velocidad);
        delay(3000);
        Motores(0,0);
*/
//        Serial.print("Pos Enc Der"); Serial.println(Posicion_Der);
//        Serial.print("Pos Enc Izq"); Serial.println(Posicion_Izq);

    } 

}

//**********************************************************************************
//  Command Prueba_ServosCuello;
//  Prueba_ServosCuello -Canal 0 -Posicion 0
//  ejecuta una posicion y se sale del callback
//  Canal 1 - Servo 1 Pos 10 Izq 80 Centro 148 Derecha
//  Canal 2 - Servo 2 Pos 
//  Canal 3 - Servo 3 
//  Canal 4 - Servo 4 
//
//  LAS POSICIONES ESTAN CORRIDAS !!
//
void P_ServosCuelloCallback(cmd* c){
    
    Command cmd(c);
    Argument argA = cmd.getArgument("Canal");
    Argument argB = cmd.getArgument("Posicion");

    int C = argA.getValue().toInt(); // Canal
    int P = argB.getValue().toInt(); // Posicion

    Serial.println("ingresa Canal a Probar 0-15");
    Serial.print("Canal: "); Serial.println(C);
    Serial.print("Posicion: "); Serial.println(P);

    while(true){
        if (cancelado()) {
            Serial.println("Programa cancelado por el usuario.");
            Serial.println("# Esperando Comando");
            return;                    // <- aquí se interrumpe el callback
        }

        setServo(C, P); 
        delay(100);

        Serial.println("# Terminado");
        return;
    } 
}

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
//          Izq < dist minima 
//
//          Der < dist minima -> Gira Izq x Grados
//          Izq > dist minima 
//
//          Der > dist minima -> Gira Der x Grados
//          Izq < dist minima 
//          
void programa_1callback(cmd* c){

    Programa_1();

}

//**********************************************************************************
//  Configuracion CLI
void Conf_CLI(){
    Serial.println("CLI STARTED !");

    //Creo el Comando menu
    Serial.print("Creando Comando: ");Serial.println("menu");
    Menu = cli.addCommand("menu", MenuCallback);

    //Creo el Comando Clear
    Serial.print("Creando Comando: ");Serial.println("Clear");
    Clear = cli.addCommand("Clear", ClearCallback);

    //Creo el Comando 1. Scanner I2C
    Serial.print("Creando Comando: ");Serial.println("Scanner_I2C");
    P_Scanner_I2C = cli.addCommand("Scanner_I2C", P_Scanner_I2CCallback);
    P_Scanner_I2C.addPositionalArgument("Canal");

    //Creo el Comando 2. Prueba BlueTooth
    Serial.print("Creando Comando: ");Serial.println("Prueba BlueTooth");
    P_BlueTooth = cli.addCommand("Prueba_BlueTooth", P_BlueToothCallback);

    //Creo el Comando 3. Prueba Sensores Distancia
    Serial.print("Creando Comando: ");Serial.println("Prueba SensoresDistancia");
    P_SDistancia = cli.addCommand("Prueba_SDistancia", P_SDistanciaCallback);

    //Creo el Comando 4. Prueba Sensores Rueda
    Serial.print("Creando Comando: ");Serial.println("Prueba SensoresRueda");
    P_SRueda = cli.addCommand("Prueba_SRueda", P_SRuedaCallback);

    //Creo el Comando 5. Prueba Sensores Linea
    Serial.print("Creando Comando: ");Serial.println("Prueba SensoresLinea");
    P_SLinea = cli.addCommand("Prueba_SLinea", P_SLineaCallback);

    //Creo el Comando 6. Prueba Giroscopio
    Serial.print("Creando Comando: ");Serial.println("Prueba Giroscopio");
    P_Giroscopio = cli.addCommand("Prueba_Giroscopio", P_GiroscopioCallback);

    //Creo el Comando 3. Prueba Motores
    Serial.print("Creando Comando: ");Serial.println("Prueba Motores");
    P_Motores = cli.addCommand("Prueba_Motores", P_MotoresCallback);
    // Comandos de la funcion 
    P_Motores.addPositionalArgument("Sentido");      // 1er valor sin etiqueta
    P_Motores.addPositionalArgument("Velocidad");   // 2do valor sin etiqueta

    //Creo el Comando 8. Prueba Servos Cuello
    Serial.print("Creando Comando: ");Serial.println("Prueba ServosCuello");
    P_ServosCuello = cli.addCommand("Prueba_ServosCuello", P_ServosCuelloCallback);
    // Comandos de la funcion 
    P_ServosCuello.addPositionalArgument("Canal");      // 1er valor sin etiqueta
    P_ServosCuello.addPositionalArgument("Posicion");   // 2do valor sin etiqueta

    //Creo el Comando 10. Prueba PCF8574
    Serial.print("Creando Comando: ");Serial.println("Prueba PCF8574");
    P_PCF8574 = cli.addCommand("Prueba_PCF8574", P_PCF8574Callback);

    //Creo el Comando 11. Prueba MCP23017
    Serial.print("Creando Comando: ");Serial.println("Prueba MCP23017");    
    P_MCP23017 = cli.addCommand("Prueba_MCP23017", P_MCP23017Callback);

    //Creo el comando 12. Prueba Sensores de Presencia
    Serial.print("Creando Comando: ");Serial.println("Prueba Sensores de Presencia");
    P_SPresenciaIR = cli.addCommand("Prueba_SPresencia", P_SPresenciaIRCallback);


    Serial.println("Listo..");
    Serial.println("Ingresa menu para ver los programas disponibles ");

}
