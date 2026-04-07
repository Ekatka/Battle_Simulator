## Specifikace

Program simuluje odehrání bitevních strategií dvou hráčů, kde herné pole je tvořeno úsečkou a hráč vyhraje, pokud dojde na protější konec. Skládá se z následujicíh částí:

- Zpracování uživatelských strategií
- Vytváření herního pole
- Odehrání hry podle strategií
- Logování výsledků

### Zpracování strategií

Hráči podle přiložené dokumentace napíšou svoje strategie, které uloží do souborů. Při spuštění programu se podle těchto strategií hraje. Pokud dojde k syntaktické chybě vrátí se chybové hlášení a program skončí. 

### Herní pole

- Herní pole tvoří úsečka dané délky a vytváří se následnovně
- Každý dílek velikosti jedna by byl v jednom z několika možných terénů (hory, rovina, les...) - podle toho mají různé jednotky vojáků na terénu různé vlastnosti
- Na nějakých dílcích může být určitá překážka (řeka, sráz, ...) - to znamená, že když se nevyšle speciální jednotka, tak i v případě výhry se hráč neposune blíž soupeři. Pokud hráč ale na daném políčku vyhraje podruhý, tak už se blíž k soupeři posune
### Simulace hry
- Začne se na prostředním políčku úsečky
- Hráči umí zjistit na jakém terénu se právě nacházejí a jestli je na daném políčku překážka, zároveň mohou zjistit, jak daleko jsou od soupeřova hradu
- Pro každého každého hráče se spočíta kolik vyjáčků mají vyslat podle jejich strategie
- Podle terénu a překáždy se spočítá, jakým směrem se bitvy pohnou
- Během hry ošetřuju, zda hráči nevyslali víc vojáčků než mají k dispozici
- Hra skončí pokud jeden z hráčů vyhraje nebo se 2 kola za sebou nevyšlou žádní vojáci do bitvy
### Logování
Na logování používám knihovnu spdlog, na začátku vypíšu herní pole a později v každém tahu vypisuji součastný terén a překážku a kolik každý hráč vyslal vojáků do bitvy. Na konci vypíšu vítěze. 