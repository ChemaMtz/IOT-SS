// ============================================================================
// DEFINICIÓN DE CONSTANTES DE CALIBRACIÓN
// ============================================================================

// Humedad del suelo (valores de ejemplo; cámbialos según tus mediciones)
const int HUM_MIN = 800;   // Lectura en suelo muy húmedo
const int HUM_MAX = 4095;  // Lectura en suelo muy seco

// Gas (MQ-7, MQ-135, etc. – valores de ejemplo; ajusta según tu uso)
const int GAS_MIN = 300;     // Lectura mínima (aire limpio, en tu caso)
const int GAS_MAX = 10000;  // Lectura máxima (concentración alta)
const int GAS_OUT_MIN = 300;    // Valor mínimo deseado (por ej. 10)
const int GAS_OUT_MAX = 10000;  // Valor máximo deseado (por ej. 1000)

// Offset de temperatura para el DS18B20 (si detectas desviación)
float DS18B20_OFFSET = 0.0;

// ============================================================================
// FUNCIÓN DE LECTURA Y CALIBRACIÓN: sensor_revisa()
// ============================================================================
void sensor_revisa() {
  // -------------------------------------------------------------------------
  // 1) HUMEDAD DEL SUELO
  // -------------------------------------------------------------------------
  int hume_S = analogRead(senHumSuelo);  // Lectura bruta 0–4095 (ESP32)

  // Forzamos límites para evitar valores fuera de rango:
  if (hume_S < HUM_MIN) hume_S = HUM_MIN;
  if (hume_S > HUM_MAX) hume_S = HUM_MAX;

  // Mapeamos a 0–100% (asumiendo HUM_MIN = 100% húmedo, HUM_MAX = 0% húmedo)
  int humPor = map(hume_S, HUM_MIN, HUM_MAX, 100, 0);

  // Convertir a String (sin .c_str())
  humedad = String(humPor);

  // -------------------------------------------------------------------------
  // 2) GAS (MQ-7, MQ-135, etc.)
  // -------------------------------------------------------------------------
  int Gas_C_S = analogRead(senGasC); // Lectura bruta 0–4095 (ESP32)

  // Forzamos límites:
  if (Gas_C_S < GAS_MIN) Gas_C_S = GAS_MIN;
  if (Gas_C_S > GAS_MAX) Gas_C_S = GAS_MAX;

  // Mapeo de 0–4095 a 10–1000 (o lo que hayas definido)
  int gasVal = map(Gas_C_S, GAS_MIN, GAS_MAX, GAS_OUT_MIN, GAS_OUT_MAX);

  // Convertir a String
  Gas_C = String(gasVal);

  // -------------------------------------------------------------------------
  // 3) TEMPERATURA DS18B20
  // -------------------------------------------------------------------------
  DS18B20.requestTemperatures();
  float Temp_S = DS18B20.getTempCByIndex(0);

  // Verificar sensor desconectado
  if (Temp_S == DEVICE_DISCONNECTED_C) {
    Serial.println("Error: DS18B20 desconectado o no detectado.");
    Tem_Cel = "Error";
  } else {
    // Aplicar offset si fuese necesario
    Temp_S += DS18B20_OFFSET;
    // Convertir a String, 2 decimales si deseas
    Tem_Cel = String(Temp_S, 2); 
  }
}
