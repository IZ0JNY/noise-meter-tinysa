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

Se devi ancora comprarlo, il modello che abbiamo provato è questo: [tinySA Ultra+ ZS407 su Eleshop](https://eleshop.eu/tinysa-ultra-zs-407-spectrum-analyser.html). Controlla sempre la sigla prima di ordinare, perché il tinySA base ha un nome molto simile.

> 📘 **Guida ufficiale tinySA:** [Updating the firmware](https://tinysa.org/wiki/pmwiki.php?n=Main.UpdatingTheFirmware). È in inglese: con il browser puoi farla tradurre in italiano, di solito con il clic destro e "Traduci". Vale anche per Ultra e Ultra+. Qui sotto trovi i passaggi per questo firmware, con la copia di sicurezza che la guida ufficiale non spiega.

### Cosa ti serve

- un PC con Windows 10 o 11 a 64 bit
- un cavo USB che passi anche i dati, non solo la ricarica
- un cavetto SMA corto, per la calibrazione finale
- la batteria del tinySA carica

Useremo due programmi gratuiti: **STM32CubeProgrammer** di ST porta il driver USB e fa la copia di sicurezza, **dfu-util** scrive il firmware.

### 1. Prepara la cartella e scarica il firmware

1. Apri Esplora file, vai nel disco C: e crea una cartella che si chiama `tinysa`.
2. Scarica il [firmware Noise Meter v1.4-356](https://github.com/IZ0JNY/noise-meter-tinysa/raw/main/firmware/tinySA4_NoiseMeter_v1.4-356.bin).
3. Sposta il file `tinySA4_NoiseMeter_v1.4-356.bin` in `C:\tinysa`.

### 2. Scarica STM32CubeProgrammer dal sito ST

1. Apri la [pagina di STM32CubeProgrammer sul sito ST](https://www.st.com/en/development-tools/stm32cubeprog.html).
2. Premi **Get Software**.
3. Nella riga per Windows a 64 bit (**STM32CubePrg-W64**) premi **Get latest**.
4. Accetta la licenza.
5. Entra con il tuo account ST, oppure registrati. Se compare **Download as a guest**, bastano nome ed email.
6. Se ST ti manda il link per email, apri il messaggio e scarica da lì. Se non arriva, guarda nella posta indesiderata.

ST cambia spesso questa pagina, quindi qualche pulsante può avere un nome diverso. Se il sito rifiuta la richiesta, spegni la VPN e riprova.

### 3. Installa STM32CubeProgrammer

1. Fai clic destro sul file .zip scaricato e scegli **Estrai tutto**.
2. Apri la cartella estratta e avvia il programma di installazione, che comincia con `SetupSTM32CubeProgrammer`.
3. Vai avanti con **Next**, accetta la licenza e lascia le scelte proposte.
4. Se Windows chiede di installare un driver di STMicroelectronics, accetta: serve per vedere il tinySA.

### 4. Scarica dfu-util 0.11

1. Scarica [dfu-util-0.11-binaries.tar.xz](https://dfu-util.sourceforge.net/releases/dfu-util-0.11-binaries.tar.xz) dal sito ufficiale.
2. Estrai l'archivio. Con Windows 11 aggiornato basta il clic destro e **Estrai tutto**. Con Windows 10 usa [7-Zip](https://www.7-zip.org/): estrai il file .xz e poi il file .tar che ne esce.
3. Apri la cartella `dfu-util-0.11-binaries` e poi `win64`.
4. Copia in `C:\tinysa` i file `dfu-util.exe` e `libusb-1.0.dll`.

Adesso in `C:\tinysa` ci sono tre file: il firmware, `dfu-util.exe` e `libusb-1.0.dll`.

### 5. Metti il tinySA in modalità DFU

1. Spegni il tinySA.
2. Collegalo al PC con il cavo USB.
3. Tieni premuta la rotellina e, senza lasciarla, accendilo.
4. Lascia la rotellina. Lo schermo resta nero: è normale.

![Illustrazione: come entrare in modalità DFU](install-dfu-it.png)

*Illustrazione, non una foto.*

### 6. Fai la copia di sicurezza

1. Apri STM32CubeProgrammer.
2. In alto a destra, nel menu dove c'è scritto ST-LINK, scegli **USB**.
3. Accanto a **Port** premi il pulsante di aggiornamento. Deve comparire una porta, per esempio USB1.
4. Premi **Connect**.
5. In **Address** scrivi `0x08000000` e in **Size** scrivi `0x40000`.
6. Premi **Read** e aspetta la fine della lettura.
7. Apri il menu del pulsante **Read**, scegli **Save As** e salva in `C:\tinysa` con il nome `tinySA_originale.bin`.
8. Ripeti la lettura e salva una seconda copia, `tinySA_originale_2.bin`.
9. Premi **Disconnect** e chiudi il programma.

![Illustrazione: i comandi di STM32CubeProgrammer per la copia di sicurezza](install-backup-it.png)

*Illustrazione semplificata, non una schermata del programma.*

Ogni file deve essere di 262144 byte: lo vedi con il clic destro, in **Proprietà**. Dentro c'è anche la tua calibrazione. Conserva una copia anche fuori da questo PC.

> ⚠️ In STM32CubeProgrammer non usare **Full chip erase**: cancella tutto, compresi configurazione e preset.

La stessa lettura si può fare da riga di comando, ed è così che l'abbiamo fatta noi:

```
STM32_Programmer_CLI -c port=USB1 -u 0x08000000 0x40000 tinySA_originale.bin
```

### 7. Apri il prompt dei comandi nella cartella

1. In Esplora file apri `C:\tinysa`.
2. Fai clic sulla barra dell'indirizzo in alto, scrivi `cmd` e premi Invio.
3. Si apre una finestra nera. La riga deve cominciare con `C:\tinysa>`.

Controlla che le due copie di sicurezza siano uguali:

```
fc /b tinySA_originale.bin tinySA_originale_2.bin
```

Se dice che non ci sono differenze vai avanti. Altrimenti rifai la copia.

### 8. Scrivi il firmware

Controlla che dfu-util veda il tinySA:

```
dfu-util -l
```

Devono comparire delle righe con `Found DFU: [0483:df11]`. Se non compaiono, rimetti il tinySA in DFU come al punto 5 e riprova.

Poi copia questo comando nella finestra e premi Invio:

```
dfu-util -d 0483:df11 -a 0 -s 0x08000000 -D tinySA4_NoiseMeter_v1.4-356.bin
```

Non staccare il cavo e aspetta la scritta `File downloaded successfully`. Un avviso su "DFU suffix" è normale.

![Illustrazione: la finestra dei comandi con dfu-util](install-write-it.png)

*Illustrazione con testo abbreviato, non una schermata.*

Per scrivere non usare STM32CubeProgrammer: con la versione 2.24.0 si è fermato con "Operation exceeds memory limits", perché vede solo 128 KB di memoria.

### 9. Riavvia e controlla

1. Spegni il tinySA e riaccendilo senza premere la rotellina.
2. Nella schermata iniziale deve esserci la quarta riga, **Noise Meter**.
3. In CONFIG > VERSION controlla che compaia `v1.4-356`.

![La schermata iniziale con la riga Noise Meter](start-screen.png)

### 10. Calibra

1. Collega CAL a RF con il cavetto SMA.
2. Esegui CONFIG > SELF TEST e aspetta la fine.
3. Apri CONFIG > LEVEL CAL e scegli la prima riga, **CALIBRATE 100kHz to 7.370GHz**. La frequenza scritta cambia con il modello.
4. Mentre lavora compare "Calibration busy". Aspetta che finisca e togli il cavetto.

![Il menu LEVEL CAL, con il cavetto fra CAL e RF](level-cal-menu.jpg)

*Il menu LEVEL CAL, con il cavetto fra CAL e RF.*

![La calibrazione in corso](level-cal-running.jpg)

*La calibrazione in corso.*

Se arrivi da una versione vecchia, le impostazioni possono tornare a quelle di fabbrica. Se il tocco è impreciso, usa CONFIG > TOUCH > TOUCH CAL.

### Se qualcosa non va

| Problema | Cosa fare |
| --- | --- |
| In STM32CubeProgrammer non compare nessuna porta USB | Controlla che lo schermo sia nero, prova un altro cavo e un'altra presa USB, poi premi di nuovo aggiorna |
| Il PC ancora non vede il tinySA | Avvia `STM32 Bootloader.bat`, nella cartella `Drivers\DFU_Driver` di STM32CubeProgrammer, e ricollega il tinySA |
| `dfu-util` non è riconosciuto come comando | La finestra non è aperta in `C:\tinysa`, oppure manca `dfu-util.exe` |
| dfu-util vede il tinySA ma non riesce ad aprirlo | Chiudi STM32CubeProgrammer e riprova |
| La scrittura si interrompe | Rimetti il tinySA in DFU e ripeti il punto 8. La modalità DFU funziona anche se il firmware è incompleto |
| Dopo il riavvio lo schermo resta nero | Spegni e riaccendi senza toccare la rotellina. Se resta nero, rimetti la copia di sicurezza |

### Se la porta USB cambia

Con le versioni recenti il tinySA si presenta al PC con un altro identificativo USB (VID 1781, PID 0A44). Windows può quindi assegnare una nuova porta COM. La tinySA-App ufficiale riconosce entrambi. Altri programmi potrebbero avere bisogno di un aggiornamento.

### Aggiornare dalla scheda SD

Se il tinySA ha già la versione 1.4-245 o una successiva, il firmware ufficiale prevede l'aggiornamento senza PC. Copia il file nella cartella principale della scheda SD e scegli STORAGE > MORE > UPDATE FIRMWARE. Con questo firmware noi non lo abbiamo ancora provato.

### Tornare indietro

Rimetti il tinySA in DFU e scrivi con dfu-util il file della copia di sicurezza, dalla cartella `C:\tinysa`:

```
dfu-util -d 0483:df11 -a 0 -s 0x08000000 -D tinySA_originale.bin
```

## Cosa è stato provato

- **Sullo strumento:** avvio, apertura della pagina, collegamento USB e LEVEL CAL su un Ultra+ ZS407.
- **In simulazione:** variazioni di 0,5 e 1 dB lette con un errore di circa 0,05 dB. In FAST la freccia si accende in meno di 0,3 secondi.
- **Non ancora misurato:** la precisione delle differenze in dB sullo strumento vero.

## Licenza e crediti

Il firmware è software libero con licenza GNU GPL versione 3 o successiva, senza alcuna garanzia. Il firmware tinySA è di Erik Kaashoek, basato sul lavoro di TAKAHASHI Tomohiro (edy555) per NanoVNA e con contributi di Dmitry (DiSlord). Usa ChibiOS di Giovanni Di Sirio e FatFs di ChaN. La pagina Noise Meter è di DC-Lab.

DC-Lab non è collegata agli autori di tinySA. Per problemi con questa versione scrivi a info@dc-lab.it, non agli autori originali. Il firmware ufficiale è su [github.com/erikkaashoek/tinySA](https://github.com/erikkaashoek/tinySA).
