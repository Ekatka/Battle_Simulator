
# Syntaxe pro uživatelské soubory

### Pravidla a cíl hry

Hráči hrajou similované bitvy na úsečce skládající se z 9 polí. Hráči se poprvé utkají uprostřed a v každém kole se odehraje jedna bitva. Její vítěz se pak přiblíži k soupeřovu hradu, který leží na kraji hracího pole. Hráč, co se dostane do protivníkova hradu se stává vítězem. 

Jednotlivá hrací pole mohou být z různého terény nebo mít na sobě nějakou překážku a hráči mají k dispozici různé jednotky. 

Různé jednotky jsou jinak efektivní na různých terénech, zde je tabulka jejich efektivity 
| Jednotka       |   `Plain`  |    `Mountains`   |   `Forest` | `Swamp` |
| -------------- | -----------| -----------------| -----------| --------|
| `LIGHT`        | 1.0        | 1.5              | 1.25       | 1.2     |
| `HEAVY`        | 2.0        | 0.5              | 0.75       | 0.6     |
| `CONSTRUCTORS` | 1.0        | 0.75             | 0.5        | 0.3     |
| `HORSE`        | 2.5        | 0.25             | 0.5        | 0.3     |
| `NORMAL`       | 1.0        | 1.0              | 1.0        | 1.0     |

Každý hráč má k dispozici 50 vojáčků od každé jednotky, kromě jednotky `Normal`,  kde jich má k dispozici 200.

Zároveň jsou některé jednotky potřeba ke zdolání překážek, konkrétně 

| Překážka | Potřebná jednotka |
| ---------| ------------------|
| `RIVER`  | `CONSTRUCTORS`    |
| `CLIFF`  | `HORSE`           |

Pro výhru a posunutí se ke hradu soupeře musí hřáč mít větší součet síly - počet poslaných vojáčku z každé jednotky se vynásobí její efektivitou na daném terénu a v případě že na políčku není žádná překážka vyhraje v daném kole hráč, jehož součet přes všechny jednotky je větší. 

Pokud je na daném herním poli překážka tak hráč musí mít větší součet síly, ale zároveň poslat víc vojáčků potřebné jednotky než soupeř, jinak nastává remíza a hráči zůstanou na místě. Zároveň pokud se na políčku s překážkou hraje podruhé, tato podmínka se již nepočítá. Tedy k výhře stačí mít jenom větší součet sil. 

Hřáč vyhraje pokud se dostane k soupeřovy hradu, tedy pozice je buď 0 nebo 10, nebo pokud oba hráči nevyšlou žádné jednotky a jeden z hráčů je blíž je ve vzdálenosti 2 od soupeřova hradu (tedy nejvýš 2 nebo nejmíň 8). V opačném případě nastene remíza. 

### Základní chování

 - Program si samostatně zpracovává čtení souboru a v každém kole se soubor čtě od začátku. 
- Při zpracování se nerozlišují velká a malá písmena
- Komenáře se značí pomocí // a vše za tím v rámci jednoho řádku je ignorováno
- Všechny mezery jsou odstraněny

### Práce s proměnnými a funkcemi

Hráči mají k dispozice následující funkce

- GET_TERRAIN() – vrací typ terénu, terén lze porovnat s jeho číslem, ty jsou přesně daná pro jednotlivé terény, tedy (Mountains = 0, Forest = 1, Swamp=2, Plain=3) 
- GET_OBSTACLE() – vrací typ překážky (River=0, Cliff=1, None=2)
- GET_POSITION() – vrátí pozici z pohledu hráče
- GET_WIN() – 1 pokud hráč vyhrál poslední kolo, jinak 0.
- GET_UNIT() – zbývající počet jednotek daného typu (např. GET_HORSE()).
- RAND(min, max) – vrátí celočíselnou hodnotu včetně obou krajních.

Hráči mohou používat proměnné ve tvaru 

- `varName = expression`

`expression` muže být aritmetický výraz s proměnnými

Pokud se stejná proměnná přepíšete vícekrát, bude platit pouze poslední hodnota.

### Odeslání jednotek

Přiřazení do proměnné odpovídající jednomu z pěti typů jednotek (HORSE, HEAVY, LIGHT, CONSTRUCTORS, NORMAL) znamená, že se odešle právě tolik jednotek tohoto typu.

### Podmínky
Podmíněné bloky se otevírají IF …, mohou mít libovolný počet ELSEIF, za každým však musí být podmínka, maximálně jedno ELSE a vždy musí skončit ENDIF.

IF podmínka  
  …příkazy…  
ELSEIF jiná_podmínka  
  …příkazy…  
ELSE  
  …příkazy…  
ENDIF  

Vnořené podmínky jsou podporovány

## Výrazy a operátory

Je podporována následující syntaxe 

- Aritmetika: +, -, *, /
- Porovnání: ==, !=, <, >, <=, >=
- Logické: &&, ||, !
- Závorky ( )

Jednoduchá strategie tak může vypadat například takhle, další příklady jsou v souborech firstStrategy.txt, secondStrategy.txt a thirdStrategy.txt

```
win = GET_WIN()
position = GET_POSITION()

IF win && position > 5
HEAVY = 5
CLASSIC = 10
ELSE IF win
HEAVY = 10
CLASSIC = 2
ELSE
CLASSIC = 10
HEAVY = 10
```


