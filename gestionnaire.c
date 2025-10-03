#include <stdio.h>
#include <stdlib.h>
#include <string.h>



typedef struct Contact
{
    char nom[50]; 
    char numero[50]; 
    char email[50]; 
}Contact;


void print_all_contact();
void sauvegarder(); 
int add_contact(Contact *c); 
int search(char *nom); 
int delete_contact(char *nom);
Contact *charger(); 


int nb_contact = 0 ;  
Contact *contacts = NULL; 




int main() {
    char option = '0';
    Contact temp_contact;

    contacts = charger();
    while (option != '5')
    {
        printf("\nMenu:\n");
        printf("1. Ajouter un contact\n");
        printf("2. Rechercher un contact\n");
        printf("3. Afficher tous les contacts\n");
        printf("4. Supprimer un contact\n");
        printf("5. Quitter\n");
        printf("Choisissez une option : ");
        scanf(" %c", &option);

        switch (option)
        {
        case '1': {
            char nom[100];
            printf("Entrez le nom du contact : ");
            scanf("%99s", nom);
            strcpy(temp_contact.nom, nom);

            char numero[20];
            printf("Entrez le numéro du contact : ");
            scanf("%19s", numero);
            strcpy(temp_contact.numero, numero);

            char email[100];
            printf("Entrez l'email du contact : ");
            scanf("%99s", email);
            strcpy(temp_contact.email, email);

            int added = add_contact(&temp_contact);

            if (added == 1)
            {
                printf("Le contact n'a pas pu être ajouté\n");
            }
            else
            {
                printf("Contact ajouté avec succès\n");
            }
            break;
        }
        case '2': {
            char nom[100];
            printf("Entrez le nom à rechercher : ");
            scanf("%99s", nom);
            int found = search(nom);

            if (found == 1)
            {
                printf("Aucun contact ne correspond à votre recherche\n");
            }
            break;
        }
        case '3': {
            print_all_contact();
            break;
        }
        case '4': {
            char nom[100];
            printf("Entrez le nom du contact à supprimer : ");
            scanf("%99s", nom);
            int deleted = delete_contact(nom);
            if (deleted == 1) {
                printf("Aucun contact trouvé avec ce nom\n");
            } else {
                printf("Contact supprimé avec succès\n");
            }
            break;
        }
        case '5':
            printf("Au revoir !\n");
            sauvegarder(); 
            break;
        default:
            printf("Option invalide\n");
            break;
        }
    }
    // Free allocated memory before exiting
    free(contacts);
    return 0;
}

int add_contact(Contact *c)
{ 
    contacts = realloc(contacts, (nb_contact + 1) * sizeof(Contact)); 
    if(contacts == NULL)
    {
        return 1; 
    }
    strcpy(contacts[nb_contact].nom, c->nom); 
    strcpy(contacts[nb_contact].numero, c->numero);
    strcpy(contacts[nb_contact].email, c->email);
    nb_contact ++; 
    return 0; 
}


int search(char *nom)
{
    for (int i = 0; i < nb_contact; i ++)
    {
        if (strcmp(nom, contacts[i].nom) == 0)
        {
            printf("Nom : %s", contacts[i].nom);
            printf("Numéro : %s", contacts[i].numero);
            printf("email : %s", contacts[i].email); 
            return 0; 
        }
    }
    return 1; 
}
void print_all_contact()
{
    if (nb_contact == 0)
    {
        printf("Vous n'avez aucun contact\n"); 
        return; 
    }

    for (int i = 0; i < nb_contact; i++)
    {
        printf("%d- Nom : %s\n", i + 1, contacts[i].nom);
        printf("   Numéro : %s\n", contacts[i].numero);
        printf("   Email : %s\n", contacts[i].email);
    }

}



int delete_contact(char *nom)
{
    for (int i = 0; i < nb_contact; i ++)
    {
        if (strcmp(nom, contacts[i].nom) == 0)
        {
            nb_contact --; 
            // Shift all contacts after the deleted one to fill the gap
            for (int j = i; j < nb_contact; j++) {
                contacts[j] = contacts[j + 1];
            }
            contacts = realloc(contacts, nb_contact * sizeof(Contact));
            return 0;
        }
    }
    return 1; 
}


Contact *charger()
{
    FILE *file = fopen("contact.dat","rb"); 

    if(!file) return NULL; 
    Contact buffer; 

    while(fread(&buffer, sizeof(Contact), 1, file)==1)
    {
        contacts = realloc(contacts, (nb_contact + 1)* sizeof(Contact)); 
        contacts[nb_contact ++] = buffer; 
    }

    fclose(file); 
    return contacts; 
}

void sauvegarder()
{
    FILE *file = fopen("contact.dat", "wb"); 

    for (int i = 0; i < nb_contact; i++)
    {
        fwrite(&contacts[i], sizeof(Contact), 1, file); 
    }
    fclose(file); 
}

