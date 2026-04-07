# Požadavky

|                    |                |
|--------------------|----------------|
|Compiler            | GCC  11+       |
| CMake              | 3.10+          |
| RAM                | min. 512 MB    |
| Diskspace          | aspoň 100 MB   |


# Spuštění programu

Pro spuštění souboru vytvořte ve složce src složku build pomocí 
```
mkdir build
cd build
```
Po spuštění 
```
cmake ..
cmake --build .
```
se ve složce build vytvoří soubor StrategyBattle. 

Hra potřebuje na vstupu dva textové soubory obsahující validní strategie, poté lze hru spustit se dvěmi argumenty následovně
```
./StrategyBattle /path/to/firstStrategy.txt /path/to/secondStrategy.txt
```
Hra se odehraje a vypíše se vítěz, například

Player 1 wins by reaching Player 2's castle!
Game finished.
![ukázka hry](image.png)
Průběh hry se uloží do /logs/game.log, příklad začátku hry může vypadat takto:

Game map
Position 0: Terrain Swamp, Obstacle None
Position 1: Terrain Mountains, Obstacle Cliff
Position 2: Terrain Mountains, Obstacle Cliff
Position 3: Terrain Forest, Obstacle None
Position 4: Terrain Plain, Obstacle None
Position 5: Terrain Mountains, Obstacle None
Position 6: Terrain Plain, Obstacle None
Position 7: Terrain Mountains, Obstacle None
Position 8: Terrain Plain, Obstacle None
Position 9: Terrain Mountains, Obstacle None
Position 10: Terrain Forest, Obstacle None
Round 1
Current Position: 5
Current field: Terrain Mountains, Obstacle None
Player 1 sending: Horse=3, Heavy=0, Light=0, Constructors=0, Normal=15
Player 2 sending: Horse=0, Heavy=7, Light=0, Constructors=0, Normal=8
Power Player 1: 15.75
Power Player 2: 11.5
SamePlace: false
Player 1 wins this round!
Round 2
Current Position: 6
Current field: Terrain Plain, Obstacle None
Player 1 sending: Horse=4, Heavy=0, Light=0, Constructors=0, Normal=15
Player 2 sending: Horse=0, Heavy=0, Light=0, Constructors=0, Normal=20
Power Player 1: 25
Power Player 2: 20
SamePlace: false
Player 1 wins this round!