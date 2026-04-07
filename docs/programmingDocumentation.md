# Rozdělení do souborů

Program je rozdělen do následujících souborů 
- `main.cpp`
- `GameManager.h` a .cpp
- `StrategyParser.h` a .cpp
- `Calculator.h` a .cpp
- `Evaluator.h` a cpp
- `Config.h`

Krátký přehled jednotlivých tříd a jejich hlavních funkcí

- **main.cpp** - inicializuje spdlog a spustí hru zavoláním `Rungame`, metody GameManager
- **GameManager** 
  - inicializuje herní konstanty, například délku počet herních políček
  - zároveň obsahuje pomocné funkce na logování, více o nich níže
  - Obsahuje následující třídy
    - Player
      - udržuje si informaci o hráči, počet zbylých jednotek a strategii
      - odkazuje odkaz na `StrategyParser`
        - zavoláním `GetStrategy` dostane vector  jednotek, které by hráč chtěl poslat
      - zkontroluje, zda je ten hráč má k dispozici jednotky, které chce poslat a případně je upraví     
    - GameField
      - ukládá informace o jednotlivém políčku - terén a překážka
      - umí je vrátit
    - Game
      - funkce `RunGame` zavolá `StartGame`, která vytvoří hráče a inicializuje jejich strategie
        - později volá metoda `Play`
        - `Play` zjistí strategie hráčů s pomocí `FindWinner`, ta řekne, kdo z hráčů vyhrál a upraví pozici, na které se odehrává bitva
        - na konci `RunGame` se vyhodnotí, jestli není splněná nějaká výherní podmínka a případně vyhodnotí hru
      - `StartGame` také zavolá `generateMap`, která vygeneruje mapu bitev

- **StrategyParser**
  - obsahuje třídu `InterpretStrategy`
    - ta si udržuje soubor, kde je uložená strategie
    - obsahuje metodu `getStrategy`, která čte soubor po řádcích
      - `getStrategy` čte jednotky po řádcích a pomocí třídy `Calculator` vyhodnoduje výrazy
      - nakonci vrátí hráčův tah
    - zbylá metoda je `Reset`, která vrátí čtení na začátek
- **Calculator**
  - obsahuje odkaz na `Evaluator`, který vyhodnotí hodnotu výrazu
  - Calculator pomocí `Evaluator` umí vyhodnocovat výrazy s podmínkou nebo jenom spočítat hodnotu výrazu
    - výraz se nejdřív zpracuje do stromu a pak se z listů vyhodnotí
- **Evaluator**
  - základ tvoří třídy `AbstractNode` a `AbstractBoolNode`, obě mají funci `eval`, která pomocí proměnných na vstupu umí vyhodnotit hodnotu v daném vrcholu, `AbstractNode` vrací číselnou hodnotu `AbstractBoolNode` vrací bool
    - z těchto tříd jsou odvozené třídy pro jednotlivé operace, například `PlusNode`, `TimesNode`, `AndNode`, `NotNode`, ...
  - Dále samotná třída `Evaluator` obsahuje metody na zparsování jednotlivých částí výrazů
    - `parse()` spustí rekurzivní zpracování pomocí `ParseA()` - zpracování aditivního výrazu, ta volá `ParseM()` - multiplikativní výraz, nakonec se zavolá `ParseT()`
    - `ParseCondition()` spouští zpracování výrazů s logickými spojkami, které nejdřív zpracuje jednotlivé spojky a později i aritmentické výrazy
    - dále obsahuje pomocné metody pro čtení textu a jednotlivých znaků
- **Config**
  - v souboru jsou uloženy herní konstanty
# Použití externích knihoven

Pro logování se používá knihovna spdlog. Vytvoří soubor logs/game.log, kam zapisuje herní údálosti. 
Na začátku se do daného souboru uloží herní mapa. `GameManager.cpp` obsahuje pomocné funkce na tisk, pomocí funkce `to_string` se jednotky, co byly uloženy jako enum převedou na string. Dále funkce `joinVector` vypíše poslané jednotky.  

Na začátku každého kola se vypíše současné kolo a současná pozice po vyslání jednotek se vypíšou vyslané jednotky, síla každého hráče a zda se na už na daném políčku odehrála bitva, připadně se vypíše, jestli je potřeba speciální jednotka kvůli překážce.

Na konci se vypíše, kdo z hráčů vyhrál. 

# Použití návrhových vzorů

V souboru `Terrain.cpp` jsem použila návrhový vzor factory, aby volající funkce z `GameManager.cpp` měly vymezené rozhraní pro vytváření jednotlivých terénů a překážek.  

# Rozšíření

Přidání dalšího typu jednotku/terénu/překážky by bylo potřeba upravit Config.h, kde se pro danou jednotku/terén/překážku přidá nový kód, číslo další v pořadí. Dále 
- přídávání jednotky
  - počáteční počet vojáčků dané jednotky v `Config.h`
  - efektivita dané jednotky pro každý terén v `Config.h`
  - přiřazení efektivity terénu a zda přejde přes překážku v `Terrain.h`
  - přidání jednotky do `Unit.cpp` a `Unit.h`
- přidávání terénu
  - efektivita každé jednotky v daném terénu
  - v `Terrain.cpp` se musí zvýšit počet jednotek na aktuální v `terrainCreators` a přidat kontruktor pro daný terén
  - vytvoření třídy pro terén v `Terain.h`
- přidávání překážky
  - jednotka potřebná pro její překonání
  - v `Terrain.cpp` zvýšit počet překážek na aktuální `obstacleCreators` a přídat konstruktor pro danou překážku
  - vytvoření třídy pro překážku v `Terrain.h`

Přidání zpracování nového typu operace je podporováno odvozením od `AbstractNode` nebo `AbstractBoolNode` a přidáním parsování této operace. 