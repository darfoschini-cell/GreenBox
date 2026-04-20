# GreenBox
GreenBox is a smart indoor plant monitoring system based on ESP32,  featuring environmental sensors, an animated OLED display and  remote control via the Blynk app.
# 🌿 GreenBox

GreenBox is a smart indoor plant monitoring system built on ESP32.
It monitors environmental conditions in real time and communicates 
them through an animated OLED display and the Blynk mobile app.

## How it works

GreenBox continuously reads data from three environmental sensors:
temperature and umidity of the environment, soil moisture and light level. 
Each value is processed through a wellness algorithm that assigns 
a score from 0 to 255 based on the optimal ranges defined for your plant. 
The result is displayed on the OLED as animated icons, the fuller the icon, 
the healthier the plant. 
If any value drops into a critical range, the buzzer plays a sad tone 
every 10 seconds as an alert. 
When watering is detected (a sudden rise in soil moisture), the buzzer 
plays a happy melody.

## Wellness System

The wellness score for each sensor is calculated based on four 
thresholds situated in the config.h that you must configure 
according to your plant's needs in the config.h file:

|       Zone       |              Description                |
|------------------|-----------------------------------------|
|   **Dead low**   | Below this value the plant is in danger |
|  **Optimal low** |      Start of the healthy range         |
| **Optimal high** |      End of the healthy range           |
|   **Dead high**  | Above this value the plant is in danger |

- Inside the optimal range → wellness = 255 (maximum)
- Between dead and optimal → wellness scales linearly
- Outside dead range → wellness = 0 (critical)

The wellness score is then mapped to a frame index (0–9) that 
selects the corresponding animation frame on the OLED display.

## Sensors and Features

- 🌡️ Air temperature and humidity (DHT11)
- 💧 Soil moisture (capacitive sensor)
- ☀️ Light level (photoresistor)
- 📟 OLED display with animated icons showing plant wellness
- 🔔 Buzzer with a melody triggered when watering is detected
- 📱 Blynk app integration for remote monitoring via WiFi
- 🔊 Volume control via physical potentiometer or in-app slider

## Required Hardware

- ESP32 DevKit
- DHT11 sensor
- Capacitive soil moisture sensor
- Photoresistor
- OLED display SSD1306 (128x64)
- Passive buzzer
- Potentiometer
- Push button

## PIN Map

| PIN | Component |
|-----|-----------|
| D35 | Photoresistor |
| D34 | Soil moisture sensor |
| D32 | Push button |
| D33 | Potentiometer |
| D27 | Buzzer |
| D14 | DHT11 |
| D21 | OLED SDA |
| D22 | OLED SCL |

## Configuration

### Blynk credentials

Before uploading the code, update the credentials in config.h file
```cpp
#define BLYNK_TEMPLATE_ID   "your-id"
#define BLYNK_TEMPLATE_NAME "your-name"
#define BLYNK_AUTH_TOKEN    "your-token"

char ssid[] = "your-network";
char pass[] = "your-password";
```

### Plant wellness values

This is the most important configuration step. You need to set 
the threshold values according to your specific plant's needs.
Look up the ideal conditions for your plant and fill in the 
following defines in the config.h file:

**Temperature (°C)**
```cpp
#define TEMP_DEAD_LOW      13.0f  // below this → critical
#define TEMP_OPT_LOW       18.0f  // optimal range starts
#define TEMP_OPT_HIGH      25.0f  // optimal range ends
#define TEMP_DEAD_HIGH     32.0f  // above this → critical
```

**Light (% of raw sensor range)**
```cpp
#define LIGHT_DEAD_LOW_PCT    5   // below this → critical
#define LIGHT_OPT_LOW_PCT    30   // optimal range starts
#define LIGHT_OPT_HIGH_PCT   75   // optimal range ends
#define LIGHT_DEAD_HIGH_PCT  95   // above this → critical
```

**Soil moisture (% of raw sensor range)**
```cpp
#define SOIL_DEAD_LOW_PCT     10  // below this → critical
#define SOIL_OPT_LOW_PCT      40  // optimal range starts
#define SOIL_OPT_HIGH_PCT     60  // optimal range ends
#define SOIL_DEAD_HIGH_PCT    90  // above this → critical
```

> ⚠️ The raw sensor range for soil moisture depends on your 
> specific sensor. Calibrate it by reading the raw values in 
> dry and wet conditions and update these defines accordingly
> and insert them in the config.h file:
> ```cpp
> #define SOIL_DRY_RAW   2300
> #define SOIL_WET_RAW    890
> ```

## Dependencies

- Blynk
- Adafruit GFX Library
- Adafruit SSD1306
- DHT sensor library

## Blynk Virtual Pins

| Pin | Direction | Data |
|-----|-----------|------|
| V0 | ESP32 → App | Temperature (°C) |
| V1 | ESP32 → App | Soil moisture (%) |
| V2 | ESP32 → App | Light level (%) |
| V3 | ESP32 → App | Air humidity (%) |
| V4 | App → ESP32 | Buzzer volume (0–255) |

## Serial Commands

| Command | Action |
|---------|--------|
| `a` | Toggle sensor alert on/off |

## License

Distributed under the MIT License. See `LICENSE` for details.






# 🌿 GreenBox

GreenBox è un sistema di monitoraggio smart per piante da interno 
basato su ESP32. Monitora le condizioni ambientali in tempo reale 
e le comunica tramite un display OLED animato e l'app mobile Blynk.

## Come funziona

GreenBox legge continuamente i dati da tre sensori ambientali:
temperatura e umidità dell'ambiente, umidità del suolo e livello di luce.
Ogni valore viene elaborato da un algoritmo di wellness che 
assegna un punteggio da 0 a 255 in base ai range ottimali definiti 
per la tua pianta. 
Il risultato viene mostrato sul display OLED come icone animate,
più l'icona è piena, più la pianta sta bene. 
Se un valore scende in zona critica, il buzzer emette una nota triste 
ogni 10 secondi come allarme.
Quando viene rilevata un'annaffiatura (un aumento rapido 
dell'umidità del suolo), il buzzer suona una melodia allegra.

## Sistema di Wellness

Il punteggio di wellness per ogni sensore viene calcolato in base 
a quattro soglie che devi configurare secondo le esigenze della 
tua pianta nel file config.h:

| Zona | Descrizione |
|------|-------------|
| **Dead low** | Sotto questo valore la pianta è in pericolo |
| **Optimal low** | Inizio del range ottimale |
| **Optimal high** | Fine del range ottimale |
| **Dead high** | Sopra questo valore la pianta è in pericolo |

- Nel range ottimale → wellness = 255 (massimo)
- Tra dead e optimal → wellness scala linearmente
- Fuori dal range dead → wellness = 0 (critico)

Il punteggio viene poi mappato su un indice di frame (0–9) che 
seleziona il fotogramma corrispondente dell'animazione OLED.

## Sensori e Funzionalità

- 🌡️ Temperatura e umidità dell'aria (DHT11)
- 💧 Umidità del suolo (sensore capacitivo)
- ☀️ Livello di luce (fotoresistore)
- 📟 Display OLED con icone animate che mostrano il benessere
- 🔔 Buzzer con melodia al rilevamento dell'annaffiatura
- 📱 Integrazione app Blynk per monitoraggio remoto via WiFi
- 🔊 Controllo volume tramite potenziometro fisico o slider nell'app

## Hardware Necessario

- ESP32 DevKit
- Sensore DHT11
- Sensore capacitivo umidità suolo
- Fotoresistore
- Display OLED SSD1306 (128x64)
- Buzzer passivo
- Potenziometro
- Pulsante

## Schema PIN

| PIN | Componente |
|-----|-----------|
| D35 | Fotoresistore |
| D34 | Sensore umidità suolo |
| D32 | Pulsante |
| D33 | Potenziometro |
| D27 | Buzzer |
| D14 | DHT11 |
| D21 | OLED SDA |
| D22 | OLED SCL |

## Configurazione

### Credenziali Blynk

Prima di caricare il codice, aggiorna le credenziali nel file 
config.h:

```cpp
#define BLYNK_TEMPLATE_ID   "il-tuo-id"
#define BLYNK_TEMPLATE_NAME "il-tuo-nome"
#define BLYNK_AUTH_TOKEN    "il-tuo-token"

char ssid[] = "la-tua-rete";
char pass[] = "la-tua-password";
```

### Valori di wellness della pianta

Questo è il passaggio di configurazione più importante. Devi 
impostare le soglie in base alle esigenze specifiche della tua 
pianta. Cerca le condizioni ideali per la tua pianta e compila 
i seguenti define nel file config.h:

**Temperatura (°C)**
```cpp
#define TEMP_DEAD_LOW      13.0f  // sotto → critico
#define TEMP_OPT_LOW       18.0f  // inizio range ottimale
#define TEMP_OPT_HIGH      25.0f  // fine range ottimale
#define TEMP_DEAD_HIGH     32.0f  // sopra → critico
```

**Luce (% del range grezzo del sensore)**
```cpp
#define LIGHT_DEAD_LOW_PCT    5   // sotto → critico
#define LIGHT_OPT_LOW_PCT    30   // inizio range ottimale
#define LIGHT_OPT_HIGH_PCT   75   // fine range ottimale
#define LIGHT_DEAD_HIGH_PCT  95   // sopra → critico
```

**Umidità del suolo (% del range grezzo del sensore)**
```cpp
#define SOIL_DEAD_LOW_PCT     10  // sotto → critico
#define SOIL_OPT_LOW_PCT      40  // inizio range ottimale
#define SOIL_OPT_HIGH_PCT     60  // fine range ottimale
#define SOIL_DEAD_HIGH_PCT    90  // sopra → critico
```

> ⚠️ Il range grezzo del sensore di umidità dipende dal tuo 
> sensore specifico. Calibralo leggendo i valori raw in condizioni 
> di secco e bagnato e aggiorna questi define di conseguenza nel file config.h:
> ```cpp
> #define SOIL_DRY_RAW   2300
> #define SOIL_WET_RAW    890
> ```

## Dipendenze

- Blynk
- Adafruit GFX Library
- Adafruit SSD1306
- DHT sensor library

## Pin Virtuali Blynk

| Pin | Direzione | Dato |
|-----|-----------|------|
| V0 | ESP32 → App | Temperatura (°C) |
| V1 | ESP32 → App | Umidità suolo (%) |
| V2 | ESP32 → App | Luce (%) |
| V3 | ESP32 → App | Umidità aria (%) |
| V4 | App → ESP32 | Volume buzzer (0–255) |

## Comandi Seriale

| Comando | Azione |
|---------|--------|
| `a` | Attiva/disattiva allarme sensori |

## Licenza

Distribuito sotto licenza MIT. Vedi `LICENSE` per dettagli.
