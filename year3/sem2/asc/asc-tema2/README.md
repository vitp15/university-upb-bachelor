Nume: Plămădeală Vadim  
Grupă: 333CB

# Tema 2 Cuda Proof of Work

Organizare
-
1. Explicație pentru soluția aleasă:
> Pentru inceput am ales sa fac functia *find_nonce* in CUDA, practic am facut o functie pentru kernel si am paralelizat acel for ce era in varianta seriala
> Am avut nevoie de sincronizare pentru a nota cand am gasit nonce-ul corect, am folosit atomicExchage pentru a face acest lucru.  
> Dupa aceasta am implementat si functia *construct_merkle_root*, primul for din varianta seriala a fost destul de simplu de implementat in CUDA,
> astfel am obtinut hash-urile pentru fiecare tranzactie, (In acest punct tema deja mergea bine si se vedea diferenta fata de varianta seriala)
> Am decis sa fac si while-ul pentru a combina si creea merkle root-ul tot pe CUDA, am reusit sa fac asta paralelizand fiecare nivel al arborelui pentru a face 
> combinatiile intre perechi, (si asteptand mereu fiecare nivel sa fie procesat)
> Astfel am obtinut varianta finala

> Consider solutia eficienta deoarece ne ajuta sa procesam un numar mare de date in paralel, ceea ce duce la o crestere semnificativa a vitezei de procesare. In plus, utilizarea CUDA ne permite sa profitam de puterea GPU-ului pentru a accelera calculele matematice complexe.

Implementare
-
Tema e implementata complet


Resurse utilizate
-
[lab6 CUDA](https://ocw.cs.pub.ro/courses/asc/laboratoare/06)
