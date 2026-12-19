# sdsRustBee

## Objectif, preuve et droits

Porter SDS en Rust sûr, sans unsafe. Le résultat observable de chaque opération doit être identique octet par octet à celui du C, y compris pour les données binaires. La référence est https://github.com/antirez/sds au commit 5347739b1581fcba74fd5cab1fc21d2aef317d71. Les sources sont conservées avec leur licence BSD dans reference/. Le propriétaire confirme pouvoir publier le projet et conserver les mentions de licence.

Les tests comparent les contenus et leurs longueurs, sans exiger la même capacité mémoire. Chaque évaluation tire de nouveaux cas. Des cas privés supplémentaires sont prévus avant publication. Aucune optimisation de vitesse demandée.

## Premier lot

Chaque fichier src/<fonction>.rs définit apply(s: &mut Vec<u8>, arg: &[u8]). Conserver la signature publique. Lire la fonction homonyme de reference/sds.c. Les deux chaînes peuvent contenir des zéros.

- sdstolower et sdstoupper changent la casse ASCII en locale C. Argument vide.
- sdscatlen ajoute arg et sdscpylen remplace le contenu par arg.
- sdsgrowzero reçoit la longueur cible en u32 little-endian. Ne jamais raccourcir.
- sdsrange reçoit deux i32 little-endian, début et fin inclus, relatifs à la fin si négatifs. SDS ramène chaque indice négatif encore hors limites à zéro.

Seul le fichier de la fonction est modifiable. Utiliser uniquement core et alloc, sans import de fichier externe. La commande sh bee/check.sh <fonction> compare la proposition au C.

## Exécution

Toutes les commandes du projet et des contributeurs se lancent uniquement dans le conteneur du projet, sans réseau, avec deux processeurs, 2 Go et trois heures par commande au maximum. Le dépôt se trouve dans /work, les fichiers temporaires dans /tmp. Outils requis : gcc, libc6-dev, rustc, lld et diffutils.

## Provenance

Le lanceur bee/sandbox/sans-docker.sh est adapté de Bee-ruche/cjsonRustBee (licence MIT jointe). La vérification GitHub vient de Bee-ruche/hive, version 31529c93787433be297c5f7ab23006d5d0e8d0fb (licence MIT jointe).

## Unités

| Fonction | Fichier |
|---|---|
| `sdscatlen` | `src/sdscatlen.rs` |
| `sdscpylen` | `src/sdscpylen.rs` |
| `sdsgrowzero` | `src/sdsgrowzero.rs` |
| `sdsrange` | `src/sdsrange.rs` |
| `sdstolower` | `src/sdstolower.rs` |
| `sdstoupper` | `src/sdstoupper.rs` |
| `sdscat` | `src/sdscat.rs` |
| `sdscpy` | `src/sdscpy.rs` |
| `sdstrim` | `src/sdstrim.rs` |
| `sdscmp` | `src/sdscmp.rs` |
| `sdsmapchars` | `src/sdsmapchars.rs` |
| `sdsfromlonglong` | `src/sdsfromlonglong.rs` |
| `sdscatrepr` | `src/sdscatrepr.rs` |
| `sdsupdatelen` | `src/sdsupdatelen.rs` |

## Deuxième lot

Même signature et mêmes contraintes que pour le premier lot. Les huit fonctions sont indépendantes. Ne modifier ni les tests, ni le code C, ni une autre fonction.

La valeur exacte de memcmp dépend de la bibliothèque C. Pour sdscmp, le juge compile les sources SDS inchangées avec la comparaison octet par octet de harness/c/compare.c. Le signe correspond à la comparaison native. La valeur absolue peut différer. Le résultat de cette référence est comparé intégralement.

- `sdscat` — Ajouter les octets de arg précédant le premier zéro, ou tout arg si aucun zéro.
- `sdscpy` — Remplacer s par les octets de arg précédant le premier zéro, ou tout arg si aucun zéro.
- `sdstrim` — Retirer aux deux extrémités de s les octets présents dans arg avant son premier zéro. Le zéro terminal du jeu de caractères compte aussi, comme dans strchr.
- `sdscmp` — Comparer s et arg comme sdscmp. Remplacer s par les 4 octets little-endian du résultat i32 exact de la référence C (écart des premiers octets différents avec la comparaison portable du juge, sinon comparaison des longueurs avec -1, 0 ou 1).
- `sdsmapchars` — Découper arg en deux moitiés de même longueur, source puis destination. Remplacer chaque octet selon sa première correspondance dans la source, une seule fois.
- `sdsfromlonglong` — Lire arg comme un i64 little-endian et placer son écriture décimale ASCII dans s initialement vide, signe moins inclus pour les valeurs négatives.
- `sdscatrepr` — Ajouter à s la représentation de arg entre guillemets, avec les échappements de sdscatrepr en locale C, y compris les octets non imprimables.
- `sdsupdatelen` — Tronquer s au premier octet zéro, sans le conserver. Sans zéro, conserver toute la chaîne. Argument vide.
