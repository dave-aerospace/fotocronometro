# Fotocronometro Didattico con Arduino

Un fotocronometro basato su **Arduino Uno** e sensori ottici a infrarossi **E18-D80NK**, progettato per laboratori scolastici di fisica, cinematica e attività STEM. 

---

## Obiettivi e Applicazioni Didattiche

Questo dispositivo nasce dall’esigenza di un laboratorio scolastico di fisica di misurare con precisione intervalli di tempo durante le prove sperimentali. Spinti dalla curiosità e dal desiderio di apprendere le basi dell’elettronica e della stampa 3D, io e un compagno di classe abbiamo ideato e sviluppato un fotocronometro, rendendo poi il progetto open source su questa piattaforma. Il dispositivo consente agli studenti di misurare intervalli di tempo con una risoluzione al millisecondo (`mm:ss.mmm`), risultando ideale per esperimenti pratici in classe:
- **Cinematica e moto rettilineo:** calcolo della velocità media e istantanea su rotaie o piani inclinati.
- **Caduta libera:** stima dell'accelerazione di gravità $g$.
- **Pendolo e oscillazioni:** misura del periodo di oscillazione.
- **Coding e elettronica:** introduzione ad Arduino, lettura di sensori digitali, gestione di display LCD e segnali acustici.

---

## Lista dei Materiali (BOM)

| Quantità | Componente | Note |
| :---: | :--- | :--- |
| 1 | **Arduino Uno** (o esp32) | Microcontrollore |
| 2 | **Sensore IR E18-D80NK** | Sensori di prossimità a infrarossi (range 3–80 cm) |
| 1 | **Display LCD 1602 (16×2)** | Interfaccia visiva |
| 1 | **Cicalino (Buzzer)** | Per feedback acustico di avvio, misura e reset |
| 1 | **Pulsante normalmente aperto (NO)** | Pulsante di reset |
| 1 | **Resistenza 10 kΩ** | Pull-down per il pulsante di reset |
| 1 | **Resistenza 220 Ω** *(opzionale)* | Limitazione corrente retroilluminazione LCD (`LED+`) |
| 1 | **Box stampato in 3D** *(opzionale)* | Contenitore con alloggiamento per LCD, pulsante, USB/DC e connettori |
| q.b. | **Cavi jumper / connettori 3 pin** | Per cablaggio interno ed esterno |

---

## Schema dei Collegamenti e Pinout

### Tabella Pinout Arduino

| Pin Arduino | Componente | Funzione / Segnale |
| :---: | :--- | :--- |
| **2** | LCD 1602 | `D7` (Dato) |
| **3** | LCD 1602 | `D6` (Dato) |
| **4** | LCD 1602 | `D5` (Dato) |
| **5** | LCD 1602 | `D4` (Dato) |
| **6** | Pulsante Reset | Ingresso digitale (+ resistenza 10 kΩ verso `GND`) |
| **7** | Cicalino (Buzzer) | Uscita `tone()` (`+` buzzer) |
| **9** | Sensore 1 (`t_inizio`) | Segnale sensore 1 |
| **10** | Sensore 2 (`t_fine`) | Segnale sensore 2 |
| **11** | LCD 1602 | `E` (Enable) |
| **12** | LCD 1602 | `RS` (Register Select) |
| **5V** | Alimentazione comune | `5V` sensori, pulsante Reset, `VDD` e `LED+` LCD |
| **GND** | Massa comune | `GND` sensori, `-` buzzer, pull-down Reset, `VSS`, `V0`, `RW`, `LED-` LCD |

### Diagramma dei Collegamenti

![Schema dei Collegamenti](wiring_diagram.svg)

---

## Installazione e Utilizzo

1. **Caricamento del codice:**
   - Apri il file [`fotocronometro.ino`](fotocronometro.ino) con **Arduino IDE**.
   - Seleziona la scheda **Arduino Uno** e la porta COM corretta.
   - Compila e carica lo sketch sulla scheda.
2. **Modalità silenziosa:**
   - Se vuoi disattivare tutti i suoni del cicalino, imposta `const bool muto = true;` all'inizio di `fotocronometro.ino`.
3. **Utilizzo:**
   - All'accensione il display mostra `"FOTOCRONOMETRO"` per 2 secondi ed emette il tono di avvio.
   - Quando il sensore avvia il conteggio, il tempo viene aggiornato in tempo reale su LCD e inviato anche su **Seriale (9600 baud)**.
   - Premi il pulsante **RESET** per azzerare e preparare una nuova misurazione.

---

## Licenza

Questo progetto è rilasciato come **Open Source** per uso didattico e scolastico.
