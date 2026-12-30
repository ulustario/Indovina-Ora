# Indovina l'ora

Gioco educativo per Windows 10/11 x64, in italiano, portabile e senza rete.
Un orologio analogico mostra un orario casuale. Scrivi l'ora da **1 a 12** e i minuti da **00 a 59**, poi premi **Verifica**. La lancetta corta indica l'ora, quella lunga i minuti. La giornata non è ambigua perché si usa soltanto il quadrante a 12 ore, senza AM/PM. Il punteggio conta una sola risposta valida per domanda. Premi **Nuova domanda** per proseguire.

## Scaricare e giocare

**Scarica [Indovina-Ora.exe](https://github.com/ulustario/Indovina-Ora/releases/download/v1.0/Indovina-Ora.exe) oppure [ZIP portabile con checksum](https://github.com/ulustario/Indovina-Ora/releases/download/v1.0/Indovina-Ora-Windows-x64.zip)** dalla [Release v1.0](https://github.com/ulustario/Indovina-Ora/releases/tag/v1.0). In alternativa, nella sezione [Actions](https://github.com/ulustario/Indovina-Ora/actions/workflows/windows.yml) apri un'esecuzione conclusa con successo, scarica l'artefatto `Indovina-Ora-Windows-x64`, estrai lo ZIP e avvia `Indovina-Ora.exe`. Non occorrono installazione, account o connessione internet durante il gioco. Un eseguibile non firmato può mostrare un avviso di SmartScreen: il sorgente è disponibile, non disattivare la protezione del sistema.

## Compilare e collaudare

Occorrono Visual Studio con C++ desktop, Windows SDK, CMake 3.20 o più recente. Nessun motore di gioco di terzi.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\Indovina-Ora.exe
```

C++17, Win32/GDI+ per grafica vettoriale antialias, controlli nativi Windows e runtime C++ statico. La sola logica si può compilare e testare anche su Linux mediante CMake.

Stato delle verifiche: [PROGRESS.md](PROGRESS.md).
