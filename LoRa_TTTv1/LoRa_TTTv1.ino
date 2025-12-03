// Incluir bibliotecas
#include <heltec.h>
#include "images.h"
#include <OneWire.h>
#include <DallasTemperature.h>

// configuracion LoRa Banda ISM en Región 915Mhz
#define BAND 915E6         // 433E6,868E6,915E6
byte spread_factor = 8;    // rango 6-12, default 7

// Mensaje LoRa a enviar por direcciones
byte dir_local   = 0xD4;  // Dispositivo 1 dirección local
byte dir_destino = 0xc2;  // Dispositivo 2 dirección local
byte id_msjLoRa  = 0;     // ID del mensaje (contador)

// Mensaje LoRa recibido
byte dir_envio   = 0xD4; 
byte dir_remite  = 0xc1; 
String paqueteRcb = "";
byte paqRcb_ID    = 0;
byte paqRcb_Estado= 0;  
// 0:vacio, 1:nuevo, 2:incompleto, 3:otro destinatario, 4:Broadcast

// variables para mensajes por Puerto Serial activa
volatile boolean serial_msj = true;  

// SENSORES
#define senHumSuelo 39  // Pin de Humedad del suelo (%) (Cable blanco)
#define senGasC     37  // Pin del monóxido de carbono MQ-135 (Cable Narnja)
#define senTemp     13  // Pin de temperatura DS18B20 (Cable Morado)(5v) 
#define BattPIN     36  // Pin de la batería

String battNivel; 

// Instancia de las clases
OneWire oWireTemp(senTemp);   
DallasTemperature DS18B20(&oWireTemp);  

// Variables para almacenar la lectura
String humedad  = "";
String Gas_C    = "";
String Tem_Cel  = "";

// intervalo
long tiempo_antes     = 0;
long tiempo_intervalo = 5000;
int rssi_lora = 0;
int snr_lora  = 0;

void logo(){
  Heltec.display->clear();
  Heltec.display->drawXbm(0,5,logo_width,logo_height,(const unsigned char *)logo_bits);
  Heltec.display->display();
}

void setup() {
  DS18B20.begin();  //Inicia el sensor de temperatura

  // Inicializar la comunicación LoRa, display, etc.
  Heltec.begin(true,   // Display
               true,   // LoRa no inicial
               serial_msj,
               true,   // PA_BOOST
               BAND);  // Frecuencia
  LoRa.setSpreadingFactor(spread_factor);
  LoRa.receive();

  // Display
  Heltec.display->init(); 
  logo();
  delay(1500);

  Heltec.display->clear();
  Heltec.display->drawString(0, 0, "Conexion con pantalla OK");
  Heltec.display->drawString(0, 20, "Direccion local: " + String(dir_local, HEX));
  Heltec.display->drawString(0, 30, "Estableciendo pines");
  Heltec.display->display();
  Heltec.display->clear();

  // Inicializa pines de sensores
  pinMode(senHumSuelo, INPUT);
  pinMode(senGasC, INPUT);
  pinMode(BattPIN, INPUT);  // Batería
  delay(1000);
}

void loop() {
  // Enviar mensajes entre intervalos
  long tiempo_ahora = millis();
  long t_transcurrido = tiempo_ahora - tiempo_antes;

  if (t_transcurrido >= tiempo_intervalo) {
    // Actualizar los sensores
    sensor_revisa();
    sensorBateria();

    // Construcción de mensaje JSON (sin bomba ni LDR)
    String paqueteEnv = "{\"Humedad\":"   + humedad +
                        ",\"CO2\":"       + Gas_C +
                        ",\"Temperatura\":"+ Tem_Cel +
                        ",\"Volts\":"     + battNivel +
                        "}";

    // Enviar mensaje LoRa
     envia_lora(dir_destino, dir_local, id_msjLoRa, paqueteEnv);
    id_msjLoRa = id_msjLoRa + 1;

    yield();

    // Mensajes por monitor serial
    if (serial_msj == true) {
      Serial.print("Enviado:  ");
      Serial.print(String(dir_destino, HEX)); 
      Serial.print(",");
      Serial.print(String(dir_local, HEX)); 
      Serial.print(",");
      Serial.print(id_msjLoRa - 1);
      Serial.print(",");
      Serial.println(paqueteEnv);
    }

    // Actualizar tiempo e intervalo
    tiempo_antes = millis();
    tiempo_intervalo = 3000 + random(2000);

    // Parpadeo LED (indicador de envío)
    digitalWrite(LED, HIGH); delay(50);
    digitalWrite(LED, LOW);  delay(50);

    // Mostrar en pantalla
    pantalla_Mostrar();
    Heltec.display->display();
  }

  // Revisar mensajes LoRa entrantes
  int msjRcbLoRa = LoRa.parsePacket();
  if (msjRcbLoRa != 0){
    recibe_lora(msjRcbLoRa);
    rssi_lora = LoRa.packetRssi();
    snr_lora  = LoRa.packetSnr();

    if (serial_msj) {
      if (paqRcb_Estado == 1){
        Serial.print("Recibido: ");
        Serial.print(String(dir_remite,HEX)); 
        Serial.print(",");
        Serial.print(String(dir_envio,HEX));
        Serial.print(",");
        Serial.print(paqRcb_ID);  
        Serial.print(",");
        Serial.print(paqueteRcb); 
        Serial.print(",");
        Serial.print(rssi_lora);
        Serial.print(",");
        Serial.print(snr_lora);
        Serial.print(",");
        Serial.println();
      } else {
        Serial.print("Paquete recibido Estado: ");
        Serial.println(paqRcb_Estado);
      }
    }
    // Parpadeo LED (indicador de recepción)
    digitalWrite(LED, HIGH); delay(50);
    digitalWrite(LED, LOW);  delay(50);
    digitalWrite(LED, HIGH); delay(50);
    digitalWrite(LED, LOW);
  }

  delay(100);
  yield();
  Heltec.display->clear();
}

void sensorBateria(){
  int lectura = analogRead(BattPIN);
  // convierte a equivalente en voltios
  float voltaje = (float(lectura)/4096.0)*3.8*3.0/2.0;
  // Calcula el porcentaje de batería
  float porcentaje = (voltaje / 1.49) * 100.0;
  porcentaje = constrain(porcentaje, 0, 100);

  battNivel = String(porcentaje).c_str();
  delay(10);
}
