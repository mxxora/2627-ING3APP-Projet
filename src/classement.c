/*
 * classement.c — Fichier de B2 (jour 2).
 * Les tests sont dans tests/test_classement.c.
 */
#include <stdio.h>
#include <string.h>
#include "classement.h"

/* ===================== TODO(etudiant) — Jour 2 — B2 =====================
 * But       : trier les participants du meilleur au moins bon.
 * Reçoit    : participants (MODIFIÉ : les cases changent de place) ; nbParticipants.
 * Effet     : après l'appel, les participants sont rangés par nombre de victoires
 *             DÉCROISSANT. En cas d'égalité, par ordre ALPHABÉTIQUE du nom.
 * Exemples  : {Kazor 2, Bul 5, Mira 2} -> {Bul 5, Kazor 2, Mira 2}
 * Pistes    : Le tri par sélection (ou le tri à bulles) vu en cours convient très bien.
 *             Une structure s'échange comme un int : Combattant temporaire = participants[i];
 *             Comparer deux chaînes avec < ne compare pas les lettres : quelle fonction
 *             de string.h le fait ? Que renvoie-t-elle ?
 * Tests     : testTriVictoiresDecroissantes, testTriEgaliteAlphabetique, testTriDejaTrie,
 *             testTriUnSeul, testTriDeplaceLesStructuresEntieres
 * ======================================================================== */
void trierParVictoires(Combattant participants[], int nbParticipants) {
    for (int i = 0; i < nbParticipants - 1; i++) {
        int indiceMeilleur = i;

        for (int j = i + 1; j < nbParticipants; j++) {
            if (participants[j].victoires > participants[indiceMeilleur].victoires ||
                (participants[j].victoires == participants[indiceMeilleur].victoires &&
                 strcmp(participants[j].nom, participants[indiceMeilleur].nom) < 0)) {
                indiceMeilleur = j;
            }
        }

        if (indiceMeilleur != i) {
            Combattant temporaire = participants[i];
            participants[i] = participants[indiceMeilleur];
            participants[indiceMeilleur] = temporaire;
        }
    }
}

/* ---------- Fourni : à savoir lire et expliquer ----------
 * Affiche le classement de participants déjà triés, au plus nbLignesMax lignes :
 *     Rang  Nom             Victoires
 *        1  Drathagon               6
 *        2  Kazor                   5
 *        2  Mibul                   5
 *        4  Elrok                   3
 * Deux ex aequo ont le même rang, et le suivant « saute » un rang. */
void afficherClassement(Combattant participants[], int nbParticipants, int nbLignesMax) {
    int nbLignes = nbParticipants < nbLignesMax ? nbParticipants : nbLignesMax;
    int rang = 1;
    int i;

    printf("Rang  Nom             Victoires\n");
    for (i = 0; i < nbLignes; i++) {
        if (i > 0 && participants[i].victoires != participants[i - 1].victoires) {
            rang = i + 1;
        }
        printf("%4d  %-15s %9d\n", rang, participants[i].nom, participants[i].victoires);
    }
}
