# Avanzamento

## 1.0 – prima implementazione

- [x] Repository pubblico separato su ulustario.
- [x] Generazione casuale delle ore/minuti senza domande consecutive identiche.
- [x] Quadrante analogico ridimensionabile, lancetta delle ore proporzionale ai minuti.
- [x] Verifica, punteggio, messaggio e spiegazione, nuova domanda.
- [x] Test automatici della logica e smoke test Win32 attraverso l'EXE avviabile.
- [x] Test logica C++17 su Linux (GCC): PASS; 10.000 domande testate, tutti i 720 orari osservati, controlli invalidi e punteggio.
- [ ] Verifica del risultato della prima pipeline Windows.
- [ ] Collaudo visivo interattivo su Windows reale.

Nessun asset esterno, motore o musica. In seguito alla conferma dell'utente è stata scelta la versione Windows normale, nativa GDI+, invece di Unreal Engine. Le azioni eseguono soltanto i runner Windows standard; il pacchetto pubblicabile contiene l'EXE e il suo SHA-256.

Riproduzione: fare riferimento ai comandi e prerequisiti nel README. Il test `--smoke` non sostituisce un collaudo visivo o una misura prestazionale su hardware.
