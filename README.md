Le programme principal `dispatch` délègue le travail à 4 petits programmes indépendants (`add`, `sub`, `mult`, `div`). 
Il discute avec eux en envoyant et en recevant des données à travers des pipes.

Pour tester, compilez avec :
$ make
$ ./dispatch

exemples:
$ add 5 5
10
$ div 64 2
32