#include <stdio.h>
#include <assert.h>
#include <math.h>
#pragma warning (disable : 4996)

//definition des constantes nombre de charactères maximum et nombre d'etudiants inscrit maximum
enum {
    MAX_CHAR = 31,
    MAX_ETUDIANT = 100,
    NB_NOTES = 6,
    NB_SEMESTRES = 6,
    NB_MAGIQUE_1 = 1,
    NOTE_ADM = 10,
    EN_COURS = 1,
    DEMISSION = 2,
    DEFAILLANCE = 3,
    DIPLOME = 4,
    AJOURNEE = 5
};

//def des chaines de characteres prenom et nom
typedef char prenom[MAX_CHAR];
typedef char nom[MAX_CHAR];

//definition d un type etudiant composé d'un prénom, d'un nom, d'un identifiant, et d'une matrice de toutes ses notes
typedef struct {
    prenom p;
    nom n;
    int id;
    float matrice_notes[NB_SEMESTRES][NB_NOTES];
    int semestre_en_cours;
    int status;
}Etudiant;

//Declaration des fonctions

void inscrire(Etudiant etu[], int* place_tab);
void cursus(Etudiant etu[], int* place_tab);
void note(Etudiant etu[], int* place_tab);
void etudiants(Etudiant etu[], int* place_tab);
void demission(Etudiant etu[], int* place_tab);
void defaillance(Etudiant etu[], int* place_tab);
void jury(Etudiant etu[], int* place_tab);

int main() {

    char cde[MAX_CHAR] = "";

    Etudiant etu[MAX_ETUDIANT];

    int place_tab = 0;
    int id = 0;


    //Tant que EXIT n'est pas entré verifier les commandes
    do {
        scanf("%s", cde);
        if (strcmp(cde, "INSCRIRE") == 0) {
            inscrire(etu, &place_tab);
        }
        else if (strcmp(cde, "CURSUS") == 0) {
            cursus(etu, &place_tab);
        }
        else if (strcmp(cde, "NOTE") == 0) {
            note(etu, &place_tab);
        }
        else if (strcmp(cde, "ETUDIANTS") == 0) {
            etudiants(etu, &place_tab);
        }
        else if (strcmp(cde, "DEMISSION") == 0) {
            demission(etu, &place_tab);
        }
        else if (strcmp(cde, "DEFAILLANCE") == 0) {
            defaillance(etu, &place_tab);
        }
        else if (strcmp(cde, "JURY") == 0) {
            jury(etu, &place_tab);
        }
    } while (strcmp(cde, "EXIT") != 0);
    return 0;
}

//Fonction inscrire qui demande d'entrer un prenom et un nom qui sont stocké temporairement. 
//En paramètres, le tableau etu qui stocke tous les etudiants enregistrés, l'entier nb_etudiant qui permet de se situer dans le tableau et de donner un id
//Ils sont comparés aux noms / prenoms deja enregistrer afin d'eviter les doublons

void inscrire(Etudiant etu[], int* place_tab) {
    prenom temp_p;
    nom temp_n;
    if (*place_tab < MAX_ETUDIANT) {
        etu[*place_tab].semestre_en_cours = 1;
        etu[*place_tab].status = EN_COURS;

        scanf("%s %s", temp_p, temp_n);

        int trouve = 0;

        for (int i = 0; i < *place_tab; i++) {
            if (strcmp(etu[i].n, temp_n) == 0) {
                if (strcmp(etu[i].p, temp_p) == 0) {
                    trouve = 1;
                    break;
                }
            }
        }

        if (trouve)
            printf("Nom incorrect \n");

        else {
            strcpy(etu[*place_tab].n, temp_n);
            strcpy(etu[*place_tab].p, temp_p);
            etu[*place_tab].id = *place_tab + 1;
            printf("Inscription enregistree (%d) \n", etu[*place_tab].id);

            for (int i = 0; i < NB_SEMESTRES; i++)
                for (int j = 0; j < NB_NOTES; j++)
                    etu[*place_tab].matrice_notes[i][j] = -1;
            (*place_tab)++;
        }
    }
}

//FONCTION CURSUS qui sert à consulter les notes d'un etudiant depuis son id.
//Elle a comme paramètre la structure etu ainsi que l'entier designant la derniere place occupée dans le tableau

void cursus(Etudiant etu[], int* place_tab) {

    int id_temp;
    scanf("%d", &id_temp);
    id_temp--;

    if (id_temp < 0 || id_temp >= *place_tab)
        printf("Identifiant incorrect\n");

    else {
        printf("%d %s %s\n", etu[id_temp].id, etu[id_temp].p, etu[id_temp].n);

        for (int semestre = 0; semestre < NB_SEMESTRES; semestre++) {
            printf("S%d ", semestre + 1);


            for (int note = 0; note < NB_NOTES; note++) {
                if (etu[id_temp].matrice_notes[semestre][note] == -1)
                    printf("- * (*) ");
                else {
                    printf("- %.1f ", floorf(etu[id_temp].matrice_notes[semestre][note] * 10.f) / 10.f);
                    if (etu[id_temp].matrice_notes[semestre][note] >= NOTE_ADM)
                        printf("(ADM) ");
                    else
                        printf("(AJ) ");

                }
            }
            if (etu[id_temp].semestre_en_cours - 1 == semestre) {
                switch (etu[id_temp].status) {
                case EN_COURS:
                    printf("- en cours\n");
                    break;
                case DEMISSION:
                    printf("- demission\n");
                    break;
                case DEFAILLANCE:
                    printf("- defaillance\n");
                    break;
                case DIPLOME:
                    printf("- diplome\n");
                    break;
                case AJOURNEE:
                    printf("- ajourne\n");
                    break;
                default:
                    break;
                }
                break;
            }
            printf("-\n");
        }
    }
}

//FONCTION NOTE qui sert à inserer une note.
//Elle a pour parametre le tableau etu ainsi que la variable place_tab permettant de connaitre le nombre d'etudiant inscrit.
//On y verifie si les données rentrées sont corrects (1<UE<6,0<note<20,etudiant connu et en formation).
//Si les conditions sont respectées, la note est enregistrée.
void note(Etudiant etu[], int* place_tab) {
    int id_temp, num_UE;
    float note;

    scanf("%d %d %f", &id_temp, &num_UE, &note);
    id_temp--;
    num_UE--;

    if (id_temp < 0 || id_temp >= *place_tab) {
        printf("Identifiant incorrect\n");
        return;
    }
    else if (etu[id_temp].status != 1) {
        printf("Etudiant hors formation\n");
        return;
    }
    else if (note < 0 || note > 20) {
        printf("Note incorrecte\n");
        return;
    }
    else if (num_UE < 0 || num_UE > 5) {
        printf("UE incorrecte\n");
        return;
    }

    etu[id_temp].matrice_notes[etu[id_temp].semestre_en_cours - 1][num_UE] = note;
    printf("Note enregistree\n");

}

//FONCTION ETUDIANT servant à afficher la liste des etudiants inscrit ainsi que leurs infos (id, prenom, nom, semestre en cours et status)
//Elle a pour parametre le tableau etu ainsi que la variable place_tab permettant de connaitre le nombre d'etudiant inscrit.
void etudiants(Etudiant etu[], int* place_tab) {
    for (int id_temp = 0; id_temp < *place_tab; id_temp++) {
        printf("%d - %s %s - S%d - ", etu[id_temp].id, etu[id_temp].p, etu[id_temp].n, etu[id_temp].semestre_en_cours);
        switch (etu[id_temp].status) {
        case EN_COURS:
            printf("en cours\n");
            break;
        case DEMISSION:
            printf("demission\n");
            break;
        case DEFAILLANCE:
            printf("defaillance\n");
            break;
        case DIPLOME:
            printf("diplome\n");
            break;
        case AJOURNEE:
            printf("ajourne\n");
            break;
        default:
            break;
        }
    }
}

//FONCTION Demission servant àchanger le status d'un etudiant à demissionaire
//Elle a pour parametre le tableau etu ainsi que la variable place_tab permettant de connaitre le nombre d'etudiant inscrit.

void demission(Etudiant etu[], int* place_tab) {

    int id_temp;
    scanf("%d", &id_temp);
    id_temp--;

    if (id_temp < 0 || id_temp >= *place_tab) {
        printf("Identifiant incorrect\n");
        return;
    }
    else if (etu[id_temp].status != EN_COURS) {
        printf("Etudiant hors formation\n");
        return;
    }

    etu[id_temp].status = DEMISSION;
    printf("Demission enregistree\n");
}

//FONCTION Defaillance servant àchanger le status d'un etudiant à defaillant
//Elle a pour parametre le tableau etu ainsi que la variable place_tab permettant de connaitre le nombre d'etudiant inscrit.
void defaillance(Etudiant etu[], int* place_tab) {

    int id_temp;
    scanf("%d", &id_temp);
    id_temp--;

    if (id_temp < 0 || id_temp >= *place_tab) {
        printf("Identifiant incorrect\n");
        return;
    }
    else if (etu[id_temp].status != EN_COURS) {
        printf("Etudiant hors formation\n");
        return;
    }
    //CREER UNE FONCTION VERIF ??
    etu[id_temp].status = DEFAILLANCE;
    printf("Defaillance enregistree\n");
}

//FONCTION JURY servant à verifier si des etudiants peuvent passer au semestre suivant et dans le cas ou tous les étudiant ont toutes leur notes, incrémenter leur semestre en cours.
//Elle a pour parametre le tableau etu ainsi que la variable place_tab permettant de connaitre le nombre d'etudiant inscrit.
void jury(Etudiant etu[], int* place_tab) {

    int sem_temp;
    int note_valid = 0;
    int eleves_sem_term = 0;
    scanf("%d", &sem_temp);

    if (sem_temp < 0 || sem_temp > NB_SEMESTRES) {
        printf("Semestre incorrect\n");
        return;
    }

    for (int id_temp = 0; id_temp < *place_tab; id_temp++) {

        if (etu[id_temp].semestre_en_cours == sem_temp) {

            if (etu[id_temp].status == EN_COURS) {

                for (int note = 0; note < NB_NOTES; note++) {

                    if (etu[id_temp].matrice_notes[etu[id_temp].semestre_en_cours - 1][note] == -1) {
                        printf("Des notes sont manquantes\n");
                        return;
                    }
                    else {
                        note_valid++;
                    }
                }
                if (note_valid == NB_NOTES) {
                    eleves_sem_term++;
                }
            }
        }

    }
    for (int id_temp = 0; id_temp < *place_tab; id_temp++) {

        if (etu[id_temp].semestre_en_cours == sem_temp) {

            if (etu[id_temp].status == EN_COURS) {
                etu[id_temp].semestre_en_cours++;
            }
        }
    }
    printf("Semestre termine pour %d etudiant(s)\n", eleves_sem_term);
}