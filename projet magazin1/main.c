#include <stdio.h>
#include <string.h>

// Structure pour stocker les informations sur les produits(kima dictionnaire fl python hatina fih les attributs mt3 produits)
typedef struct {
    char nom[50];
    int stock;
    float prix;
    int vendus;
} Produit;

// Fonction pour afficher le menu(menu yothor kif nlansi l prog)
void afficherMenu() {
    printf("\n=== MENU ===\n");
    printf("1. Ajouter un produit\n");
    printf("2. Vendre un produit\n");
    printf("3. Afficher les produits\n");
    printf("4. Calculer le revenu\n");
    printf("5. Évaluer la satisfaction\n");
    printf("6. Quitter\n");
    printf("Choisissez une option : ");
}

// Fonction pour afficher les produits(tableau fih les pds lkol taffichi tableau bl produit bl pds esmou stock..)
void afficherProduits(Produit produits[], int nbProduits) //d5lna tab des pds+nbr de pds
{
    printf("\n--- Liste des produits ---\n");
    for (int i = 0; i < nbProduits; i++) { //parcourir tab
        printf("Produit %d : %s\n", i + 1, produits[i].nom);//pd1:esmou
        printf("  Stock : %d\n", produits[i].stock);//
        printf("  Prix : %.2f\n", produits[i].prix);
        printf("  Vendus : %d\n", produits[i].vendus);
    }
}


// Fonction pour calculer le revenu
float calculerRevenu(Produit produits[], int nbProduits)
{
    float revenu = 0;
    for (int i = 0; i < nbProduits; i++) {
        revenu += produits[i].vendus * produits[i].prix;
    }
    return revenu;
}

// Fonction pour évaluer la satisfaction
void evaluerSatisfaction(Produit produits[], int nbProduits) {
    int totalDemandes = 0, totalVendus = 0;
    for (int i = 0; i < nbProduits; i++) {//parcourir tab
        totalVendus += produits[i].vendus;//nbr de pds vendus
        totalDemandes += produits[i].vendus + produits[i].stock;// nbr de pds en stock
    }
    float satisfaction = (totalDemandes > 0) ? ((float)totalVendus / totalDemandes) * 100 : 0;//(if total vendus>0 satisf=... else te5ou 0)
    printf("Taux de satisfaction des clients : %.2f%%\n", satisfaction);// ken be3t barcha clients satisfaits
}

int main() {
    Produit produits[100];
    int nbProduits = 0;
    int choix;

    do {
        afficherMenu();//afficher fct loula
        scanf("%d", &choix);//nd5lou num
        getchar(); // Pour consommer le caractère de nouvelle ligne (kn whed 4lot hat caractére mch num)
switch (choix) {
            case 1: {
                printf("Ajout d'un produit :\n");
                printf("Nom du produit : ");
                fgets(produits[nbProduits].nom, 50, stdin);//fi 3outh scanf "standard input"
                produits[nbProduits].nom[strcspn(produits[nbProduits].nom, "\n")] = '\0'; // Supprimer le '\n' mn esem l produit eli d5ltou
                printf("Stock initial : ");
                scanf("%d", &produits[nbProduits].stock);
                printf("Prix unitaire : ");
                scanf("%f", &produits[nbProduits].prix);
                produits[nbProduits].vendus = 0;
                nbProduits++;
                printf("Produit ajouté avec succès.\n");
                break;
            }
            case 2: {
                printf("Vente d'un produit :\n");
                afficherProduits(produits, nbProduits);
                int indice, quantite;
                printf("Entrez le numéro du produit à vendre : ");
                scanf("%d", &indice);
                indice--; // Pour correspondre à l'indice du tableau 5tr ena awl produit num1  indice ybda ml1 or tab ybda ml 0
                if (indice >= 0 && indice < nbProduits) {
                    printf("Quantité à vendre : ");
                    scanf("%d", &quantite);
                    if (quantite <= produits[indice].stock) {//ntasti quantité kol mwjouda
                        produits[indice].stock -= quantite;//na7i ml stock
                        produits[indice].vendus += quantite;//nzid ll vendu
                        printf("Vente réussie.\n");
                    } else {
                        printf("Stock insuffisant.\n");
                    }
                } else {
                    printf("Produit invalide.\n");
                }
                break;
            }
            case 3:
                afficherProduits(produits, nbProduits);//fct afficher prd toul
                break;
            case 4:
                printf("Revenu total : %.2f\n", calculerRevenu(produits, nbProduits));//fct calculer revenue affichage toul ml fct
                break;
            case 5:
                evaluerSatisfaction(produits, nbProduits);
                break;
            case 6:
                printf("Au revoir !\n");
                break;
            default://ay case o5ra be5lef hedhom
                printf("Option invalide.\n");
        }
    } while (choix != 6);//skarna do
}
