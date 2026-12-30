# Avanzamento

## 1.0 – prima implementazione

- [x] Repository pubblico separato su ulustario.
- [x] Generazione casuale delle ore/minuti senza domande consecutive identiche.
- [x] Quadrante analogico ridimensionabile, lancetta delle ore proporzionale ai minuti.
- [x] Verifica, punteggio, messaggio e spiegazione, nuova domanda.
- [x] Test automatici della logica e smoke test Win32 attraverso l'EXE avviabile.
- [x] Test logica C++17 su Linux (GCC): PASS; 10.000 domande testate, tutti i 720 orari osservati, controlli invalidi e punteggio.
- [x] Pipeline Windows [52784284115](https://github.com/ulustario/Indovina-Ora/actions/runs/52784284115): PASS (2/2 CTest). Logica 0,01 s; interfaccia reale 0,15 s incluse azioni sui controlli Win32 e pixel del quadrante renderizzato.
- [x] Eseguibile Windows x64 Release 161.792 byte; [artefatto ZIP verificato](https://github.com/ulustario/Indovina-Ora/actions/runs/52784284115/artifacts/18254437139) 78.637 byte.
- [x] [Release v1.0 pubblicata](https://github.com/ulustario/Indovina-Ora/releases/tag/v1.0): EXE originale, ZIP, SHA256.txt. Il job automatico [52784524559](https://github.com/ulustario/Indovina-Ora/actions/runs/52784524559) ha verificato l'artefatto ma la pubblicazione via token ha restituito HTTP 403. La pubblicazione è quindi stata completata via interfaccia GitHub autorizzata, senza ricompilazione. SHA-256 dell'EXE confermata sul file locale e sulla Release: `2686b6123634a79586a59e691057f46bf264807c12bc8f73fcfae499345d9e8d`.
- [ ] Collaudo visivo interattivo su Windows reale.

Nessun asset esterno, motore o musica. In seguito alla conferma dell'utente è stata scelta la versione Windows normale, nativa GDI+, invece di Unreal Engine. Le azioni eseguono soltanto i runner Windows standard; il pacchetto pubblicabile contiene l'EXE e il suo SHA-256.

Riproduzione: fare riferimento ai comandi e prerequisiti nel README. Il test `--smoke` non sostituisce un collaudo visivo o una misura prestazionale su hardware.

Prima pipeline [52783909805](https://github.com/ulustario/Indovina-Ora/actions/runs/52783909805): configurazione riuscita, compilazione bloccata dagli header COM richiesti da GDI+ (IStream/PROPID). Correzione: include espliciti e rimozione dell'opzione WIN32_LEAN_AND_MEAN; nuovo run in verifica.

Secondo run [52784079055](https://github.com/ulustario/Indovina-Ora/actions/runs/52784079055): eliminati gli errori GDI+ degli header; correzione ulteriore della risoluzione sovraccarichi MSVC FillEllipse (argomenti float espliciti).
