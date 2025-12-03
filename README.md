# 📡 Sistema de Monitoreo Ambiental con LoRa y MQTT

Sistema IoT para monitoreo de condiciones ambientales en compostaje/biodigestores usando comunicación LoRa de largo alcance y publicación de datos a través de MQTT.

## 🎯 Descripción del Proyecto

Este proyecto implementa una red de sensores inalámbricos que utiliza tecnología LoRa para comunicación de largo alcance y bajo consumo entre dispositivos remotos y un gateway central que publica los datos a un servidor MQTT.

### Arquitectura del Sistema

```
┌─────────────────┐
│  Nodo Sensor    │
│  (LoRa_TTTv1)   │
│                 │
│  • Humedad      │
│  • CO2/Gas      │──────┐
│  • Temperatura  │      │
│  • Batería      │      │ LoRa 915MHz
└─────────────────┘      │
                         │
                         ▼
                  ┌──────────────┐
                  │   Gateway    │
                  │(LoRa_MQTT)   │      WiFi      ┌──────────────┐
                  │              │◄──────────────►│ MQTT Broker  │
                  │  ESP32 LoRa  │                │              │
                  └──────────────┘                └──────────────┘
```

## 🔧 Hardware Requerido

### Gateway (Concentrador)
- **Heltec WiFi LoRa 32 V2/V3**
- Display OLED integrado
- Conexión WiFi y LoRa simultánea

### Nodo Sensor
- **Heltec WiFi LoRa 32 V2/V3**
- **Sensores:**
  - DS18B20: Sensor de temperatura (1-Wire)
  - Sensor de humedad del suelo (analógico)
  - MQ-135/MQ-7: Sensor de gas CO2/CO
  - Módulo de medición de batería
- Display OLED integrado

## 📦 Componentes del Proyecto

### `LoRa_MQTT.2Resptor/` - Gateway/Concentrador
Recibe datos de múltiples nodos sensores vía LoRa y los publica a un broker MQTT.

**Archivos principales:**
- `LoRa_MQTT.2Resptor.ino` - Programa principal
- `Pantalla.ino` - Funciones para display OLED
- `images.h` - Imágenes del logo
- `config.h` - Configuración (credenciales WiFi/MQTT)

### `LoRa_TTTv1/` - Nodo Sensor
Lee sensores ambientales y transmite datos vía LoRa al gateway.

**Archivos principales:**
- `LoRa_TTTv1.ino` - Programa principal
- `Sensore.ino` - Lectura y calibración de sensores
- `Enviar.ino` - Funciones de transmisión LoRa
- `recibir.ino` - Funciones de recepción LoRa
- `Pantalla.ino` - Funciones para display OLED
- `images.h` - Imágenes del logo
- `config.h` - Configuración del dispositivo

## 🚀 Instalación y Configuración

### 1. Requisitos de Software

- **Arduino IDE 1.8+** o **PlatformIO**
- **Librerías necesarias:**
  ```
  - Heltec ESP32 Dev-Boards (por Heltec Automation)
  - PubSubClient (para MQTT)
  - OneWire
  - DallasTemperature
  ```

### 2. Instalación de Librerías

#### Arduino IDE:
1. Ve a `Herramientas → Administrar Bibliotecas`
2. Busca e instala cada librería listada arriba
3. Instala el soporte para placas Heltec desde el gestor de tarjetas:
   - URL: `https://github.com/Heltec-Aaron-Lee/WiFi_Kit_series/releases/download/0.0.7/package_heltec_esp32_index.json`

#### PlatformIO:
```ini
[env:heltec_wifi_lora_32_V2]
platform = espressif32
board = heltec_wifi_lora_32_V2
framework = arduino
lib_deps = 
    heltecautomation/Heltec ESP32 Dev-Boards
    knolleary/PubSubClient
    paulstoffregen/OneWire
    milesburton/DallasTemperature
```

### 3. Configuración Inicial

#### **IMPORTANTE: Antes de compilar**

1. **Copia el archivo de configuración:**
   ```bash
   cp config.h.example config.h
   ```

2. **Edita `config.h` en cada carpeta con tus credenciales:**

   **Para el Gateway (`LoRa_MQTT.2Resptor/config.h`):**
   ```cpp
   #define WIFI_SSID "TU_RED_WIFI"
   #define WIFI_PASSWORD "TU_CONTRASEÑA"
   #define MQTT_SERVER "192.168.1.100"  // IP de tu broker MQTT
   ```

   **Para el Nodo Sensor (`LoRa_TTTv1/config.h`):**
   ```cpp
   #define LORA_LOCAL_ADDRESS 0xD4  // Dirección única del dispositivo
   #define LORA_GATEWAY_ADDRESS 0xC2  // Dirección del gateway
   ```

3. **Ajusta las direcciones LoRa si tienes múltiples nodos:**
   - Cada nodo debe tener una dirección única: `0xD1`, `0xD2`, `0xD3`, `0xD4`, etc.

### 4. Instalación del Broker MQTT

**Opción 1: Mosquitto (Local)**
```bash
# Windows (con Chocolatey)
choco install mosquitto

# Linux/Ubuntu
sudo apt-get install mosquitto mosquitto-clients

# Iniciar el servicio
mosquitto -v
```

**Opción 2: Servicios en la nube**
- HiveMQ Cloud (gratuito)
- CloudMQTT
- AWS IoT Core

### 5. Carga del Código

1. **Conecta el dispositivo Gateway:**
   - Abre `LoRa_MQTT.2Resptor/LoRa_MQTT.2Resptor.ino`
   - Selecciona la placa: `WiFi LoRa 32(V2)` o `WiFi LoRa 32(V3)`
   - Selecciona el puerto COM correcto
   - Carga el código

2. **Conecta el Nodo Sensor:**
   - Abre `LoRa_TTTv1/LoRa_TTTv1.ino`
   - Selecciona la misma placa
   - Carga el código

## 📊 Protocolo de Comunicación

### Formato de Paquete LoRa

```
┌──────────┬────────┬──────────┬────────┬─────────┐
│ Destino  │ Origen │ Paq. ID  │ Tamaño │  Datos  │
│ (1 byte) │(1 byte)│ (1 byte) │(1 byte)│ (JSON)  │
└──────────┴────────┴──────────┴────────┴─────────┘
```

### Formato JSON de Datos

```json
{
  "Humedad": 75,
  "CO2": 450,
  "Temperatura": 25.5,
  "Volts": 85
}
```

### Direcciones LoRa

| Dispositivo | Dirección | Descripción |
|-------------|-----------|-------------|
| Gateway     | `0xC2`    | Concentrador principal |
| Sensor D1   | `0xD1`    | Nodo sensor 1 |
| Sensor D2   | `0xD2`    | Nodo sensor 2 |
| Sensor D3   | `0xD3`    | Nodo sensor 3 |
| Sensor D4   | `0xD4`    | Nodo sensor 4 |
| Broadcast   | `0xFF`    | Difusión a todos |

## 📡 Tópicos MQTT

El gateway publica datos en tópicos específicos según el dispositivo:

```
LoRa_D1/sensor      → Datos del dispositivo D1
LoRa_D2/sensor      → Datos del dispositivo D2
LoRa_D3/Composta    → Datos del dispositivo D3 (compostaje)
LoRa_D4/Composta    → Datos del dispositivo D4 (compostaje)
LoRa_D-/cambia      → Comandos para actuadores
```

## 🔍 Monitoreo y Depuración

### Monitor Serial

El sistema envía información de depuración por el puerto serial (115200 baud):

**Gateway:**
```
WiFi Conectando a XFIBRA310
Estado: 3
IP: 192.168.1.75
MQTT Conectando a 192.168.137.83
MQTT Conectado: 1
remite,msjID,mensaje,estado,Rssi,Snr
d4,25,{"Humedad":75,"CO2":450,...},1,-65,8.5
```

**Nodo Sensor:**
```
Enviado: c2,d4,25,{"Humedad":75,"CO2":450,"Temperatura":25.5,"Volts":85}
```

### Display OLED

**Gateway muestra:**
- Remitente del paquete
- Número de paquete recibido
- RSSI (intensidad señal)
- SNR (relación señal/ruido)

**Nodo Sensor muestra:**
- Número de paquetes enviados
- Valores de sensores en tiempo real
- Nivel de batería

## 🛠️ Calibración de Sensores

Edita los valores en `config.h` según tus mediciones:

```cpp
// Humedad del suelo
#define HUMIDITY_MIN 800   // Lectura en suelo muy húmedo
#define HUMIDITY_MAX 4095  // Lectura en suelo muy seco

// Sensor de gas
#define GAS_MIN 300        // Aire limpio
#define GAS_MAX 10000      // Concentración alta

// Temperatura
#define TEMP_OFFSET 0.0    // Ajuste de calibración
```

## 📝 Comandos MQTT para Pruebas

```bash
# Suscribirse a todos los tópicos
mosquitto_sub -h 192.168.1.75 -t "LoRa_D#"

# Suscribirse a un dispositivo específico
mosquitto_sub -h 192.168.1.75 -t "LoRa_D3/Composta"

# Enviar comando a dispositivo
mosquitto_pub -h 192.168.1.75 -t "LoRa_D4/cambia" -m "ON"
```

## ⚡ Especificaciones Técnicas

### LoRa
- **Frecuencia:** 915 MHz (ISM Band)
- **Spreading Factor:** 8
- **Alcance:** 2-5 km (línea de vista)
- **Consumo:** ~100 mA TX, ~15 mA RX

### Sensores
- **DS18B20:** Rango -55°C a +125°C, precisión ±0.5°C
- **Humedad suelo:** 0-100% (calibrado)
- **MQ-135:** CO2, NH3, NOx, alcohol, benzeno, humo
- **Batería:** Lectura ADC de 0-3.3V

### Intervalos de Transmisión
- Lectura de sensores: cada 3-5 segundos
- Reintento WiFi: 10 intentos
- Reintento MQTT: 5 intentos

## 🔐 Seguridad

- ✅ **Credenciales fuera de Git** (usando `config.h`)
- ✅ **`.gitignore` configurado** para proteger datos sensibles
- ⚠️ **Sin encriptación LoRa** (usar para entornos no críticos)
- ⚠️ **MQTT sin TLS** (considera usar mosquitto con SSL)

## 🐛 Solución de Problemas

### Gateway no conecta a WiFi
- Verifica SSID y contraseña en `config.h`
- Revisa que estés en rango del router
- Comprueba el monitor serial para ver errores

### No recibe datos LoRa
- Verifica que ambos dispositivos usen la misma frecuencia (915 MHz)
- Comprueba las direcciones LoRa en `config.h`
- Revisa RSSI/SNR (valores muy bajos indican mala señal)

### Datos no llegan a MQTT
- Verifica que el broker MQTT esté ejecutándose
- Comprueba la IP del servidor en `config.h`
- Revisa los tópicos MQTT configurados

### Lecturas de sensores incorrectas
- Calibra los sensores ajustando los valores MIN/MAX en `config.h`
- Verifica las conexiones de los sensores
- Comprueba el voltaje de alimentación (3.3V)

## 📄 Licencia

Este proyecto está bajo licencia MIT. Ver archivo `LICENSE` para más detalles.

## 👥 Contribuciones

Las contribuciones son bienvenidas. Por favor:
1. Haz fork del proyecto
2. Crea una rama para tu feature (`git checkout -b feature/AmazingFeature`)
3. Commit tus cambios (`git commit -m 'Add AmazingFeature'`)
4. Push a la rama (`git push origin feature/AmazingFeature`)
5. Abre un Pull Request

## 📧 Contacto

Proyecto de Servicio Social - Universidad

## 🙏 Agradecimientos

- Heltec Automation por las placas ESP32 LoRa
- Comunidad Arduino
- Librerías de código abierto utilizadas

---

**⚠️ NOTA:** Este es un proyecto educativo. Para uso en producción, considera implementar:
- Encriptación en comunicación LoRa
- Autenticación MQTT con TLS/SSL
- Validación de integridad de datos
- Manejo robusto de errores
- Watchdog timer para recuperación automática
