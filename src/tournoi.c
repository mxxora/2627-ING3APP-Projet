/*
 * tournoi.c — Fichier de B2 (jours 1, 3, 4 et 5).
 * Les tests sont dans tests/test_tournoi.c.
 */
#include <stdlib.h>
#include "tournoi.h"
#include "combat.h"

/* ===================== TODO(etudiant) — Jour 1 — B2 =====================
 * But       : préparer la liste de toutes les rencontres d'un tournoi où chaque
 *             participant affronte chacun des autres UNE seule fois.
 * Reçoit    : nbParticipants ; rencontres : tableau assez grand (MODIFIÉ).
 * Effet     : remplit rencontres dans l'ordre suivant (exemple avec 4 participants) :
 *                 0-1, 0-2, 0-3, 1-2, 1-3, 2-3
 *             (indice1 < indice2, et vainqueur vaut -1 : pas encore joué).
 * Renvoie   : le nombre de rencontres créées : nbParticipants x (nbParticipants - 1) / 2.
 * Exemples  : 4 -> 6 rencontres ; 8 -> 28 ; 1 -> 0 ; 2 -> 1 (la rencontre 0-1).
 * Pistes    : Deux boucles imbriquées. Où démarre la seconde ?
 *             Il faut un troisième compteur : lequel, et à quoi sert-il ?
 * Tests     : testPlanifierQuatre, testPlanifierToutesLesPaires, testPlanifierUnSeul,
 *             testPlanifierHuit
 * ======================================================================== */

int planifierRencontres(int nbParticipants, Rencontre rencontres[]) {
    int nbRencontres = 0;

    for (int i = 0; i < nbParticipants; i++) {
        for (int j = i + 1; j < nbParticipants; j++) {
            rencontres[nbRencontres].indice1 = i;
            rencontres[nbRencontres].indice2 = j;
            rencontres[nbRencontres].vainqueur = -1;
            nbRencontres++;
        }
    }

    return nbRencontres;
}
/* ===================== TODO(etudiant) — Jour 3 — B2 =====================
 * But       : remettre un combattant en pleine forme avant un nouveau combat du tournoi.
 * Reçoit    : pCombattant (MODIFIÉ).
 * Effet     : PV au maximum, NB_POTIONS_DEPART potions, plus en défense.
 *             ATTENTION : son nombre de victoires ne change pas.
 * Tests     : testRemettreEnForme
 * ======================================================================== */

void remettreEnForme(Combattant *pCombattant) {
    pCombattant->pv = pCombattant->pvMax;
    pCombattant->potions = NB_POTIONS_DEPART;
    pCombattant->enDefense = 0;
}

/* ===================== TODO(etudiant) — Jour 4 — B2 =====================
 * But       : jouer toutes les rencontres du tournoi, sans rien afficher.
 * Reçoit    : participants (MODIFIÉS : PV, victoires...) ;
 *             rencontres (MODIFIÉES : le champ vainqueur) ; nbRencontres.
 * Effet     : pour chaque rencontre, dans l'ordre :
 *             1. les deux combattants sont remis en forme (votre fonction du jour 3) ;
 *             2. ils combattent, sans affichage (combattre, dans combat.c) ;
 *             3. on note dans la rencontre l'INDICE du vainqueur, et on augmente
 *                son nombre de victoires.
 * Pistes    : combattre attend deux ADRESSES de combattants : comment obtenir l'adresse de
 *             la case n° i d'un tableau ? combattre renvoie 1 ou 2 : comment en déduire
 *             l'indice du vainqueur en une ligne ?
 * Tests     : testTournoiToutesLesRencontresJouees, testTournoiTotalDesVictoires,
 *             testTournoiVictoiresCoherentes, testTournoiRemiseEnForme
 * ======================================================================== */

void jouerTournoi(Combattant participants[], Rencontre rencontres[],
                 int nbRencontres) {
    for (int i = 0; i < nbRencontres; i++) {
        Rencontre *rencontre = &rencontres[i];
        int indice1 = rencontre->indice1;
        int indice2 = rencontre->indice2;

        remettreEnForme(&participants[indice1]);
        remettreEnForme(&participants[indice2]);

        int resultat = combattre(&participants[indice1], &participants[indice2], 0);
        rencontre->vainqueur = (resultat == 1) ? indice1 : indice2;
        participants[rencontre->vainqueur].victoires++;
    }
}

/* ===================== TODO(etudiant) — Jour 5 — B2 =====================
 * But       : créer le tableau des rencontres du grand tournoi, dont la taille n'est connue
 *             qu'à l'exécution (allocation dynamique).
 * Reçoit    : nbParticipants ;
 *             pNbRencontres : adresse d'un entier de l'appelant (MODIFIÉ), où l'on écrit
 *             le nombre de rencontres créées.
 * Effet     : calcule le nombre de rencontres, réserve le tableau avec malloc, puis le
 *             remplit (votre fonction du jour 1 fait ça très bien).
 * Renvoie   : l'adresse du tableau. Si nbParticipants < 2 ou si malloc échoue : NULL, et
 *             *pNbRencontres vaut 0. C'est l'APPELANT qui devra libérer ce tableau avec free.
 * Exemples  : 1000 participants -> tableau de 499500 rencontres, *pNbRencontres = 499500
 *             1 participant     -> NULL, *pNbRencontres = 0
 * Pistes    : Relisez d'abord experiences/experience3_malloc.c (jour 4).
 *             planifierRencontres attend un « Rencontre rencontres[] » et vous avez un
 *             « Rencontre * » : est-ce un problème ? Pourquoi ?
 *             Pourquoi le nombre de rencontres passe-t-il par un pointeur, et pas par return ?
 * Tests     : testCreerRencontresInvalide, testCreerRencontresRemplies,
 *             testCreerRencontresBeaucoup
 * ======================================================================== */
Rencontre *creerRencontres(int nbParticipants, int *pNbRencontres) {
    *pNbRencontres = 0;

    if (nbParticipants < 2) {
        return NULL;
    }

    int premierFacteur = nbParticipants;
    int secondFacteur = nbParticipants - 1;

    if (premierFacteur % 2 == 0) {
        premierFacteur = premierFacteur / 2;
    } else {
        secondFacteur = secondFacteur / 2;
    }

    int nbRencontres = premierFacteur * secondFacteur;
    Rencontre *rencontres = malloc(nbRencontres * sizeof(Rencontre));

    if (rencontres == NULL) {
        return NULL;
    }

    *pNbRencontres = planifierRencontres(nbParticipants, rencontres);
    return rencontres;
}

