# Simulátor souboje strategií

### Struktura
- README.md - tento soubor
- **docs/**  
  - `firstStrategy.txt` - příklad strategií
  - `secondStrategy.txt`
  - `thirdStrategy.txt` 
  - `codingDocumentation.md` — dokumentace pseudojazyka 
  - `README.md` — návod na instalaci, build a spuštění  
  - `programmingDocumentation.md` — popis architektury
  - `uml.png` — UML schéma tříd
- **src/**
  - **`main.cpp`** — inicializace logování (spdlog), načtení argumentů, spuštění hry  
  - **`GameManager.*`** — třídy `Game`, `Player`, `GameField`, zápis logů, hlavní herní smyčka  
  - **`StrategyParser.*`** — čtení a parsování textové strategie do vektoru jednotek  
  - **`Calculator.*`** — rozhraní k evaluaci výrazů a podmínek  
  - **`Evaluator.*`** — tvorba stromu výpočtů a výpočet hodnoty
  - **`Config`**  — soubor obsahující herní konstanty
