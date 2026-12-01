# holbertonschool-printf

Notre propre version de la fonction `printf` du langage C, appelée `_printf`.

## Description

`_printf` affiche du texte à l'écran (sur la sortie standard) en suivant un **format**.
Le format est une chaîne de caractères qui peut contenir des **directives** commençant par `%`.
Chaque directive est remplacée par une valeur passée en argument.

Exemple :

```c
_printf("Bonjour %s, tu as la note %c !\n", "Noam", 'A');
```

Affiche :

```
Bonjour Noam, tu as la note A !
```

## Prototype

```c
int _printf(const char *format, ...);
```

- `format` : la chaîne à afficher, avec ses directives `%`
- `...` : les valeurs à insérer à la place des directives (nombre variable d'arguments)

## Spécificateurs gérés

| Spécificateur | Ce qui est affiché | Exemple | Résultat |
|---------------|--------------------|---------|----------|
| `%c` | un caractère | `_printf("%c", 'H')` | `H` |
| `%s` | une chaîne de caractères | `_printf("%s", "Salut")` | `Salut` |
| `%%` | le signe `%` | `_printf("100%%")` | `100%` |

Cas particuliers (comme le vrai `printf`) :

- `%s` avec un pointeur `NULL` affiche `(null)`
- un spécificateur inconnu (ex : `%r`) est affiché tel quel : `%r`

## Valeur de retour

- Le **nombre de caractères affichés**
- `-1` en cas d'erreur : si `format` vaut `NULL`, ou si le format se termine par un `%` seul

## Fonctionnement simplifié

1. On lit la chaîne `format` caractère par caractère.
2. Si le caractère **n'est pas** un `%`, on l'affiche directement.
3. Si c'est un `%`, on regarde le caractère **suivant** pour savoir quoi faire :
   - `c` → on récupère un caractère dans les arguments et on l'affiche
   - `s` → on récupère une chaîne dans les arguments et on l'affiche
   - `%` → on affiche un `%`
   - autre chose → on affiche le `%` et ce caractère
4. À chaque affichage, on ajoute le nombre de caractères écrits à un compteur.
5. À la fin, on renvoie ce compteur.

Les arguments sont récupérés un par un grâce aux macros `va_start`, `va_arg` et `va_end`.
L'affichage se fait avec l'appel système `write`.

## Organigramme

```mermaid
flowchart TD
    A((Début)) --> B{format == NULL ?}
    B -- Oui --> R1((Retourne -1))
    B -- Non --> C[va_start<br/>compteur = 0, i = 0]
    C --> D{"format[i] == '\0' ?"}
    D -- Oui --> E[va_end]
    E --> R2((Retourne compteur))
    D -- Non --> F{"format[i] == '%' ?"}
    F -- Non --> G[/"Affiche format[i]"/]
    F -- Oui --> H[i = i + 1]
    H --> I{"format[i] == '\0' ?"}
    I -- Oui --> J[va_end]
    J --> R3((Retourne -1))
    I -- Non --> K{Quel caractère ?}
    K -- c --> L[/"Affiche le caractère<br/>va_arg int"/]
    K -- s --> M[/"Affiche la chaîne<br/>va_arg char *<br/>NULL → (null)"/]
    K -- % --> N[/"Affiche %"/]
    K -- autre --> O[/"Affiche % puis le caractère"/]
    G --> P[compteur += caractères affichés]
    L --> P
    M --> P
    N --> P
    O --> P
    P --> Q[i = i + 1]
    Q --> D
```

**Légende des formes :**

| Forme | Signification |
|-------|---------------|
| ⚪ Cercle | Début ou fin du programme |
| 🔷 Losange | Une question (condition) : on suit la flèche « Oui » ou « Non » |
| ▭ Rectangle | Une action (calcul, initialisation...) |
| ▱ Parallélogramme | Un affichage à l'écran |

## Fichiers

| Fichier | Rôle |
|---------|------|
| `main.h` | Fichier d'en-tête avec tous les prototypes |
| `_printf.c` | Les fonctions `_printf`, `_putchar` et `print_string` |
| `README.md` | Ce fichier |

### Fonctions

- `_printf` : fonction principale, lit le format et gère les directives
- `_putchar` : affiche un seul caractère avec `write`
- `print_string` : affiche une chaîne entière (ou `(null)`) et renvoie sa longueur

## Compilation

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c
```

## Exemple d'utilisation

```c
#include "main.h"

int main(void)
{
	_printf("Caractere : [%c]\n", 'H');
	_printf("Chaine : [%s]\n", "Je suis une chaine !");
	_printf("Pourcentage : [%%]\n");
	_printf("Pointeur NULL : [%s]\n", NULL);
	return (0);
}
```

Résultat :

```
Caractere : [H]
Chaine : [Je suis une chaine !]
Pourcentage : [%]
Pointeur NULL : [(null)]
```

## Auteurs

- **Noam Vinguedassalom**
- **Sylvain Rouquette**
