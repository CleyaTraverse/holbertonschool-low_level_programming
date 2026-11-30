Crash report : crash_example

Description du crash

crash_example affiche deux lignes dans le terminal, puis plante avec un segmentation fault (SIGSEGV, code de sortie 139 = 128 + 11).

Ce que j'ai observé :
crash_example: deterministic NULL dereference (segmentation fault)
requesting n=0
Segmentation fault
code de sortie : 139

L'instruction qui plante est l'écriture ligne 32 de crash_example.c :
nums[0] = 42;

Le crash est déterministe : n vaut 0 dans le code (ligne 25), donc à chaque exécution le programme suit le même chemin.

Cause racine

Le vrai problème n'est pas le segfault, c'est une valeur de retour qu'on n'a pas vérifiée. La chaîne :

Ligne 24, nums est initialisé à NULL. Ligne 25, n vaut 0.
Ligne 30, nums = allocate_numbers(n); appelle la fonction avec n égal à 0.
Ligne 9 de allocate_numbers, "if (n <= 0)" est vrai, donc la ligne 10 fait "return NULL;". Le malloc de la ligne 12 n'est jamais atteint, donc le programme n'alloue rien.
Dans main, nums contient donc NULL (adresse 0). Rien ne le vérifie entre la ligne 30 et la ligne 32.
Ligne 32, nums[0] = 42; revient à *(nums + 0) = 42; : une écriture de 4 octets à l'adresse 0.
L'adresse 0 n'appartient à aucune mémoire que le programme a le droit d'écrire. Le système arrête le processus avec SIGSEGV.

Les lignes 34 (lecture de nums[0]) et 36 (free(nums)) ne sont jamais exécutées.

Pourquoi cet accès mémoire est invalide
NULL veut dire "ne pointe vers aucun objet". À l'adresse 0, il n'y a rien à lire ni à écrire.
Stack ou heap ? Ni l'un ni l'autre. La variable nums est bien sur la stack (locale de main), mais c'est juste le pointeur. L'écriture vise sa cible, l'adresse 0, qui n'est ni de la stack ni du heap. Il n'y a aucun bloc sur le heap, car le programme n'a jamais appelé malloc.
En C, déréférencer un pointeur nul est un comportement indéfini (undefined behavior). Le segfault est un des effets possibles de cet UB sur ce système (l'adresse 0 n'est pas mamappée), pas une conséquence garantie par le langage.

Valgrind :

Invalid write of size 4
at main (crash_example.c:32)
Address 0x0 is not stack'd, malloc'd or (recently) free'd
Process terminating with default action of signal 11 (SIGSEGV)
Access not within mapped region at address 0x0

Catégorie d'undefined behavior:

Déréférencement d'un pointeur nul (null pointer dereference), causé par une valeur de retour non vérifiée : allocate_numbers renvoie NULL quand n <= 0, et main utilise le résultat sans le tester.

Ce n'est pas un use-after-free (rien n'a été libéré), pas un buffer overflow (il n'y a pas de tableau), pas un pointeur non initialisé (nums est mis à NULL explicitement), pas  pas un stack overflow.

Suggestions de l'IA et critique

J'ai demandé à une IA (Claude) des causes et des corrections possibles. Sa réponse, en résumé :

Cause la plus probable : allocate_numbers(0) renvoie NULL (ligne 10), puis nums[0] = 42 écrit à l'adresse 0.
Autres causes génériques : malloc qui échoue, pointeur non initialisé ou déjà libéré, indice de tableau hors limites.
Corrections : vérifier nums == NULL avant de l'utiliser ; faire que la fonction distingue "n invalide" de "malloc a échoué" ; refuser n <= 0 avant l'appel.

Mon évaluation :

"allocate_numbers(0) renvoie NULL, donc nums est NULL" : correct mais incomplet. Elle ne dit pourquoi la fonction renvoie NULL : c'est n = 0 qui déclenche la ligne 10.
"malloc a échoué" : faux ici. malloc n'est jamais appelé, car la ligne 10 retourne avant.
"Pointeur non initialisé" : faux ici. nums est initialisé à NULL ligne 24.
"Use-after-free" : faux ici. Aucun free avant la ligne 32.
"Indice de tableau hors limites" : faux. Il n'y a pas de tableau, nums est NULL.
"Correction : vérifier la valeur de retour dans main" : correct. Ça supprime le déréférencement de NULL.
"Correction : codes d'erreur séparés / refuser n <= 0 plus tôt" : des choix de conception. Raisonnables, mais pas nécessaires pour arrêter ce crash.

 La cause principale identifiée par Claude était juste. Ses faiblesses : la liste de causes génériques spéculatives, et l'absence d'explication sur pourquoi le pointeur est NULL (n = 0, ligne 10).
