stack example:

memory map: stack_example, au point le plus profond (pendant dump_frame("enter", 3)) :
main
walk_stack#0 : depth=0, marker=0
walk_stack#1 : depth=1, marker=10
walk_stack#2 : depth=2, marker=20
walk_stack#3 : depth=3, marker=30
dump_frame : depth=3, local_int=103, p_local pointe vers local_int
Chaque frame disparaît au retour de son appel, dans l'ordre inverse (dump_frame, puis #3, #2, #1, #0).

On the stack we have the variables of all the functions, they're local to the stack. There's the function main, where the program starts, it calls walk_stack with 0 and 3 as arguments, which is then called 3 times in recursive, until depth reaches 3. Dump frame is called at the beginning and end of each walk_stack.

There's nothing on the heap, it's all in the stack, except for the malloc bloc used by printf.

Litterals "enter", "exit", and other litterals of printf live on rodata during all of the process, not on the stack or the heap. 

There's no pointer aliasing in there. 

Adresses of the variables change from one run to the other, that's ASLR. Also, they don't keep the same adress between calls when they are recursive, because the stack frame changes.


aliasing example:

memory map: après la ligne 30 : a pointe vers B1 (20 octets, heap), b=NULL ; le frame de make_numbers est détruit, B1 survit
après la ligne 34 : a et b pointent vers B1 (alias), a en est le propriétaire
après la ligne 38 : B1 libéré, a et b sont dangling

Compilation problems: use after free (pointer b) signaled by the flag Werror, at lines 45, 44, 42 and 40  because it's bloc  was freed at line 38 already, with pointer a. It's the result of  a pointer ownership problem.

stack: main (a, b, n) et make_numbers (n, i, arr).

heap: un seul bloc B1 de 20 octets (5 int), alloué ligne 12 dans make_numbers, libéré ligne 38.

Alias: a et b désignent B1 après la ligne 34, pointer ownership problem par la suite à la lecture de l'adresse que contient b puis des valeurs pointées par b, car l'objet que pointe b, le bloc malloc, a été libéré par a, son propriétaire, et est donc mort. Il n'y a pas eu de crash à l'éxécution, ça aurait pu, mais on a bien fait des use after free.

le pointer arr meurt au retour de make numbers car c'est une variable locale, mais sa valeur est sauvegardée dans a: on peut toujours accèder au bloc malloc.

Ai use and her  mistakes:

(« c'est de l'alias », en parlant de  p_local et local_int) pour stack example, alors que c'est un simple int et d'un pointeur unique.
