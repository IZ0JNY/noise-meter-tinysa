# Noise Meter per tinySA: nota e manuale

Firmware modificato da DC-Lab, versione v1.4-356, 25 dicembre 2026. Versione non ufficiale: il firmware originale è di Erik Kaashoek e degli altri autori di tinySA.

![Il tinySA Ultra+ con la pagina Noise Meter aperta](tinysa-noise-meter-photo.jpg)

## La modifica in breve

Perché farlo? Perché così ti porti dietro uno strumento piccolo, a batteria, con un solo cavetto. Lo colleghi all'uscita IF del tuo setup e misuri al volo, lì davanti alla parabola: sposti il feed e vedi subito come va.

Noise Meter mostra in tempo reale di quanti dB cambia il rumore che esce dalla IF di un transverter. Serve a trovare il punto migliore dell'illuminatore di una parabola puntata sul Sole, spostandolo a mano e guardando un solo numero.

Il firmware di partenza è quello ufficiale V1.4354 del 13 dicembre 2026. Tutto il resto dello strumento funziona come prima. Sono cambiate tre cose:

- la schermata iniziale ha una quarta riga, **Noise Meter**, sotto Calibration Output;
- la stessa funzione si apre anche da MEASURE > NOISE METER;
- dalla console USB c'è il comando `measure noise_meter {frequenza}`.

## Cosa si vede

![La pagina Noise Meter](noise-meter.png)

Ecco che cosa si vede quando il feed si allinea: il rumore sale e il numero diventa verde. Schermata reale, segnale simulato al banco.

| Sullo schermo | Significato |
| --- | --- |
| Numero grande | Livello in dB rispetto allo zero. Verde se sale, rosso se scende, bianco se è fermo |
| Freccia | Su o giù appena il cambiamento supera il rumore della misura |
| MAX | Il livello più alto raggiunto dall'ultimo zero |
| Numero accanto a MAX | Quanto manca per tornare al massimo |
| Riga piccola | Livello in dBm, scala del grafico, durata del grafico |
| Grafico | Andamento nel tempo. La linea bianca è lo zero, quella tratteggiata è il massimo |

![Il segnale scende e il massimo resta segnato](noise-meter-falling.png)

Qui il segnale è appena sceso: numero e freccia sono rossi, MAX ricorda +2,17 dB e accanto si legge che mancano 2 dB. Anche questa è una prova al banco.

![La schermata iniziale con la riga Noise Meter](start-screen.png)

## Come si usa

1. Collega l'uscita IF del transverter all'ingresso RF del tinySA. Prima controlla che sul connettore non ci sia tensione continua e che il transverter non possa andare in trasmissione. Sullo strumento sono indicati i limiti dell'ingresso: +6 dBm e 5 V in continua.
2. Punta la parabola sul Sole e lascia attivo l'inseguimento.
3. Tocca **Noise Meter** nella schermata iniziale. La pagina si apre a 144 MHz.
4. Aspetta qualche secondo e tocca **ZERO**.
5. Sposta l'illuminatore poco alla volta. Se il numero è verde e la freccia sale, la direzione è giusta.
6. Quando il numero comincia a scendere hai passato il punto migliore. Torna indietro finché il numero accanto a MAX è vicino a zero.
7. Blocca l'illuminatore e controlla che il valore non sia cambiato.

Se cambi qualcosa nella catena, per esempio un cavo o un attenuatore, tocca di nuovo **ZERO**.

### Le tre velocità

Il terzo pulsante a destra cambia la velocità. Si può cambiare anche con la rotellina.

| Velocità | Media | Durata del grafico | Quando usarla |
| --- | --- | --- | --- |
| FAST | 0,3 s | 30 s | Mentre muovi l'illuminatore |
| MEDIUM | 1 s | 90 s | Per rifinire la posizione |
| SLOW | 5 s | 450 s | Per confrontare due posizioni vicine |

### Il menu della pagina

Tocca il grafico per aprirlo.

| Voce | Cosa fa |
| --- | --- |
| ZERO | Il livello attuale diventa 0 dB e il massimo riparte |
| MAX RESET | Riparte solo il massimo |
| SPEED | Cambia la velocità |
| AUTO SCALE | Adatta la scala del grafico da sola |
| SCALE | Sceglie una scala fissa, da 0,1 a 10 dB per divisione |
| IF FREQ | Cambia la frequenza IF. Resta memorizzata finché non spegni |
| LNA | Accende o spegne il preamplificatore interno |
| EXIT | Torna alla schermata iniziale |

### Impostazioni usate

La pagina misura a frequenza fissa con filtro di 850 kHz, preamplificatore acceso e attenuatore a 0 dB. L'attenuatore non è automatico, così il guadagno non cambia durante la misura. Se il livello in entrata è alto e il numero si muove poco, prova a spegnere LNA.

## Installazione

> ⚠️ L'installazione è a tuo rischio. Fai prima la copia di sicurezza: è l'unico modo per tornare esattamente a com'era il tuo strumento.

**Strumenti adatti:** solo tinySA Ultra e Ultra+. Non va bene per il tinySA base. È stato provato solo su un Ultra+ ZS407, hardware V0.5.4.

### 1. Metti il tinySA in modalità DFU

Spegnilo, collega il cavo USB, tieni premuta la rotellina e riaccendilo. Lo schermo resta nero: è normale.

### 2. Fai la copia di sicurezza

Installa STM32CubeProgrammer, scegli USB e premi Connect. Leggi dall'indirizzo `0x08000000` una dimensione di `0x40000` e salva il file. Da riga di comando:

```
STM32_Programmer_CLI -c port=USB1 -u 0x08000000 0x40000 tinySA_originale.bin
```

Il file deve essere di 262144 byte. Leggilo due volte e controlla che le due copie siano identiche. Dentro c'è anche la tua calibrazione.

### 3. Scrivi il firmware

Chiudi STM32CubeProgrammer e usa dfu-util 0.11, dalla cartella del file:

```
dfu-util -d 0483:df11 -a 0 -s 0x08000000 -D tinySA4_NoiseMeter_v1.4-356.bin
```

Alla fine deve comparire "File downloaded successfully".

Con STM32CubeProgrammer 2.24.0 la scrittura non è riuscita: vede solo 128 KB di memoria e si ferma con "Operation exceeds memory limits". La lettura invece funziona. Non usare la cancellazione completa della memoria (full chip erase): perderesti configurazione e preset.

Sul PC della prova il tinySA in DFU usava il driver WinUSB di STMicroelectronics e non è servito cambiarlo.

### 4. Riavvia e calibra

1. Spegni il tinySA e riaccendilo senza premere la rotellina.
2. In CONFIG > VERSION controlla che compaia `v1.4-356`.
3. Collega CAL a RF con un cavo SMA corto.
4. Esegui CONFIG > SELF TEST e poi CONFIG > LEVEL CAL.

Se arrivi da una versione vecchia, le impostazioni possono tornare a quelle di fabbrica. Se il tocco è impreciso, usa CONFIG > TOUCH > TOUCH CAL.

### Se la porta USB cambia

Con le versioni recenti il tinySA si presenta al PC con un altro identificativo USB (VID 1781, PID 0A44). Windows può quindi assegnare una nuova porta COM. La tinySA-App ufficiale riconosce entrambi. Altri programmi potrebbero avere bisogno di un aggiornamento.

### Aggiornare dalla scheda SD

Se il tinySA ha già la versione 1.4-245 o una successiva, il firmware ufficiale prevede l'aggiornamento senza PC. Copia il file nella cartella principale della scheda SD e scegli STORAGE > MORE > UPDATE FIRMWARE. Con questo firmware noi non lo abbiamo ancora provato.

### Tornare indietro

Rimetti il tinySA in DFU e scrivi con dfu-util il file della copia di sicurezza, con lo stesso comando del punto 3.

## Cosa è stato provato

- **Sullo strumento:** avvio, apertura della pagina, collegamento USB e LEVEL CAL su un Ultra+ ZS407.
- **In simulazione:** variazioni di 0,5 e 1 dB lette con un errore di circa 0,05 dB. In FAST la freccia si accende in meno di 0,3 secondi.
- **Non ancora misurato:** la precisione delle differenze in dB sullo strumento vero.

## Licenza e crediti

Il firmware è software libero con licenza GNU GPL versione 3 o successiva, senza alcuna garanzia. Il firmware tinySA è di Erik Kaashoek, basato sul lavoro di TAKAHASHI Tomohiro (edy555) per NanoVNA e con contributi di Dmitry (DiSlord). Usa ChibiOS di Giovanni Di Sirio e FatFs di ChaN. La pagina Noise Meter è di DC-Lab.

DC-Lab non è collegata agli autori di tinySA. Per problemi con questa versione scrivi a info@dc-lab.it, non agli autori originali. Il firmware ufficiale è su [github.com/erikkaashoek/tinySA](https://github.com/erikkaashoek/tinySA).
