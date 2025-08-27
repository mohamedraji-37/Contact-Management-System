#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nom[50];
    char telephone[20];
    char email[50];
} Contact;

void ajouterContact(FILE *f) {
    Contact c;
    printf("Nom: ");
    scanf("%s", c.nom);
    printf("Telephone: ");
    scanf("%s", c.telephone);
    printf("Email: ");
    scanf("%s", c.email);

    fseek(f, 0, SEEK_END);
    fwrite(&c, sizeof(Contact), 1, f);
    printf("Contact ajoute avec succes !\n");
}

void afficherContacts(FILE *f) {
    Contact c;
    rewind(f);
    printf("\n Liste des contacts:\n");
    while (fread(&c, sizeof(Contact), 1, f)) {
        printf("Nom: %s | Tel: %s | Email: %s\n", c.nom, c.telephone, c.email);
    }
}

void rechercherContact(FILE *f) {
    char nom[50];
    Contact c;
    int trouve = 0;

    printf("Entrez le nom a rechercher: ");
    scanf("%s", nom);

    rewind(f);
    while (fread(&c, sizeof(Contact), 1, f)) {
        if (strcmp(c.nom, nom) == 0) {
            printf(" Contact trouve: %s | %s | %s\n", c.nom, c.telephone, c.email);
            trouve = 1;
            break;
        }
    }
    if (!trouve) {
        printf("Aucun contact trouve avec ce nom.\n");
    }
}

void supprimerContact(FILE *f) {
    char nom[50];
    Contact c;
    int trouve = 0;

    FILE *temp = fopen("temp.dat", "w+b");
    if (!temp) {
        printf("Erreur lors de la suppression.\n");
        return;
    }

    printf("Entrez le nom du contact à supprimer: ");
    scanf("%s", nom);

    rewind(f);
    while (fread(&c, sizeof(Contact), 1, f)) {
        if (strcmp(c.nom, nom) != 0) {
            fwrite(&c, sizeof(Contact), 1, temp);
        } else {
            trouve = 1;
        }
    }

    fclose(f);
    fclose(temp);
    remove("contacts.dat");
    rename("temp.dat", "contacts.dat");

    f = fopen("contacts.dat", "a+b"); // rouvrir le fichier principal
    if (trouve)
        printf(" Contact supprime avec succes.\n");
    else
        printf("Aucun contact trouve a supprimer.\n");
}

int main() {
    FILE *f = fopen("contacts.dat", "a+b");
    if (!f) {
        printf("Erreur d'ouverture du fichier.\n");
        return 1;
    }

    int choix;

    do {
        printf("\n--- Gestion de Contacts ---\n");
        printf("1. Ajouter un contact\n");
        printf("2. Afficher tous les contacts\n");
        printf("3. Rechercher un contact\n");
        printf("4. Supprimer un contact\n");
        printf("0. Quitter\n");
        printf("Votre choix: ");
        scanf("%d", &choix);

        switch(choix) {
            case 1: ajouterContact(f); break;
            case 2: afficherContacts(f); break;
            case 3: rechercherContact(f); break;
            case 4: supprimerContact(f); f = fopen("contacts.dat", "a+b"); break;
            case 0: printf(" Au revoir!\n"); break;
            default: printf("Choix invalide!\n");
        }
    } while(choix != 0);

    fclose(f);
    return 0;
}
