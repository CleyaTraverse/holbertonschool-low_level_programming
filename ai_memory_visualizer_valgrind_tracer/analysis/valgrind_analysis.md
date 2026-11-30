stack_example : 0 erreur

1 allocs, 1 frees : c'est le buffer  de printf, alloué par la bibiliothèque C. All heap blocks were freed -- no leaks are possible.

aliasing_example : 3 erreurs, pas de fuite

Invalid read of size 4	b[2], à 8 octets dans un bloc de 20 octets libéré
Invalid write of size 4	b[3] = 1234, à 12 octets dans le même bloc libéré
Invalid read of size 4	relecture de b[3], même bloc

La durée de vie de B1 s'est terminée au free(a) (ligne 38), b contient toujours son adresse, c'est un dangling pointer. Les accès des lignes 42, 44 et 45 sont des use-after-free. La ligne 40 utilise la valeur de b sans accéder au bloc, afin d'afficher son adresse : comportement indéfini selon le standard C (la valeur de b est indéterminée après free(a)), mais Valgrind ne la signale pas car il ne détecte que les accès à la mémoire. GCC est plus strict là dessus que Valgrind, puisque ça avait été signalé à la compilation.

Pour chaque erreur, Valgrind donne 3 stack traces : l'accès fautif (main), le free (aliasing_example.c:38) et l'allocation (malloc appelé par make_numbers, ligne 12, depuis main, ligne 30). 2 allocs, 2 frees : le bloc B1 et le buffer de printf. Aucune fuite.

Avec Valgrind, reading b[2]=22 : la valeur reste 22. Sans Valgrind, la même lecture donnait une valeur différente. Le invalid read pose problème selon l'éxécution, car les valeurs deviennent imprévisibles.

heap_example : 1 fuite, definitely lost

6 bytes in 1 blocks are definitely lost : bloc alloué dans person_new (ligne 21), appelé depuis main ligne 51.
person_free_partial, appelée ligne 69 pour alice, ne fait que free(p) sur la struct (ligne 41), pas sur p->name ». Après ce free, plus aucun pointeur ne désigne le nom, d'où definitely lost et non indirectly lost. Fuite due à une perte de propriétaire : la struct qui contenait le seul pointeur vers alice->name a été libérée sans libérer le nom.

5 allocs, 4 frees : 4 blocs du code du programme, et un de printf. Il y a un free de moins que de malloc c'est celui de Alice -> name. Les autres blocs sont libérés.

crash_example : écriture invalide à l'adresse 0

Invalid write of size 4 à crash_example.c:32, Address 0x0 is not stack'd, malloc'd or (recently) free'd, puis Process terminating with default action of signal 11 (SIGSEGV). Il affiche aussi 4,096 bytes in 1 blocks are still reachable. Ce n'est donc pas une fuite. C'est le buffer de printf (la stack trace passe par puts, ligne 27) : il n'a pas été libéré parce que le programme a été tué avant la fin.


Valgrind n'a signalé aucune utilisation de mémoire non initialisée (--track-origins=yes) dans les quatre programmes.