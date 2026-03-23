#include <stdio.h>
#include <string.h>

// Structure pour stocker les informations sur les produits
typedef struct {
    char nom[50];
    int stock;
    float prix;
    int vendus;
} Produit;

// Fonction pour afficher le menu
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

// Fonction pour afficher les produits
void afficherProduits(Produit produits[], int nbProduits) {
    printf("\n--- Liste des produits ---\n");
    for (int i = 0; i < nbProduits; i++) {
        printf("Produit %d : %s\n", i + 1, produits[i].nom);
        printf("  Stock : %d\n", produits[i].stock);
        printf("  Prix : %.2f\n", produits[i].prix);
        printf("  Vendus : %d\n", produits[i].vendus);
    }
}

// Fonction pour calculer le revenu
float calculerRevenu(Produit produits[], int nbProduits) {
    float revenu = 0;
    for (int i = 0; i < nbProduits; i++) {
        revenu += produits[i].vendus * produits[i].prix;
    }
    return revenu;
}

// Fonction pour évaluer la satisfaction
void evaluerSatisfaction(Produit produits[], int nbProduits) {
    int totalDemandes = 0, totalVendus = 0;
    for (int i = 0; i < nbProduits; i++) {
        totalVendus += produits[i].vendus;
        totalDemandes += produits[i].vendus + produits[i].stock;
    }

    float satisfaction = (totalDemandes > 0) ? ((float)totalVendus / totalDemandes) * 100 : 0;
    printf("Taux de satisfaction des clients : %.2f%%\n", satisfaction);
}

int main() {
    Produit produits[100];
    int nbProduits = 0;
    int choix;

    do {
        afficherMenu();
        scanf("%d", &choix);
        getchar(); // Pour consommer le caractère de nouvelle ligne

        switch (choix) {
            case 1: {
                printf("Ajout d'un produit :\n");
                printf("Nom du produit : ");
                fgets(produits[nbProduits].nom, 50, stdin);
                produits[nbProduits].nom[strcspn(produits[nbProduits].nom, "\n")] = '\0'; // Supprimer le '\n'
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
                indice--; // Pour correspondre à l'indice du tableau
                if (indice >= 0 && indice < nbProduits) {
                    printf("Quantité à vendre : ");
                    scanf("%d", &quantite);
                    if (quantite <= produits[indice].stock) {
                        produits[indice].stock -= quantite;
                        produits[indice].vendus += quantite;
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
                afficherProduits(produits, nbProduits);
                break;
            case 4:
                printf("Revenu total : %.2f\n", calculerRevenu(produits, nbProduits));
                break;
            case 5:
                evaluerSatisfaction(produits, nbProduits);
                break;
            case 6:
                printf("Au revoir !\n");
                break;
            default:
                printf("Option invalide.\n");
        }
    } while (choix != 6);

    return 0;
}
