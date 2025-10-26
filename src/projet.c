#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/sha.h> 


// DÉFINITION DE LA STRUCTURE (AJOUT)
struct HashEntry {
    char hash[65];      // Le condensat SHA-256
    char mot[256];      // Le mot original
};

void hashage(const char *mot_ligne, char *mot_ligne_hachee) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    
    // Calcul du hash SHA-256
    SHA256((unsigned char*)mot_ligne, strlen(mot_ligne), hash);
    
    // Conversion en hexadécimal
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        sprintf(mot_ligne_hachee + (i * 2), "%02x", hash[i]);
    }
    mot_ligne_hachee[64] = '\0';
}




void lookup(const char *fichier_t3c) {
    printf("Mode Lookup - Fichier: %s\n", fichier_t3c);
    printf("Entrez un hash:\n");
    
    char hash_recherche[65];
    
    while (fgets(hash_recherche, sizeof(hash_recherche), stdin)) {
        if (hash_recherche[0] == '\n') {
            printf("Fin du programme.\n");
            break;
        }
        hash_recherche[strcspn(hash_recherche, "\n")] = 0;
        
        FILE *fichier = fopen(fichier_t3c, "r");
        if (fichier == NULL) {
            printf("Erreur ouverture fichier\n");
            return;
        }
        
        char ligne[320];
        int trouve = 0;
        
        while (fgets(ligne, sizeof(ligne), fichier)) {
            char *separateur = strchr(ligne, ':');
            if (separateur != NULL) {
                *separateur = '\0';  // Sépare hash et mot
                char *hash_fichier = ligne;
                char *mot_fichier = separateur + 1;
                
                // Enlever \n du mot
                mot_fichier[strcspn(mot_fichier, "\n")] = 0;
                
                if (strcmp(hash_recherche, hash_fichier) == 0) {
                    printf("%s\n", mot_fichier);
                    trouve = 1;
                    break;
                }
            }
        }
        
        fclose(fichier);
        
        if (!trouve) {
            printf("Non trouvé\n");
        }
        
        printf("Entrez un autre hash:\n");
    }
}




void generate (const char *fichier_dict){

    char buff[255];
    char hash[65];
    
    FILE *dict = fopen(fichier_dict, "r") ;
    FILE *condensats = fopen("table_condensats.txt", "w");
        
        
        if(dict==NULL){
        
        printf("Erreur lors de l'ouverture d'un fichier");
      exit(1);
     }
        else
        printf("Le fichier existe\n");
        while (fgets(buff, sizeof buff, dict) != NULL)
        {
            buff[strcspn(buff, "\n")] = 0; // Ici on enlève le caractère null rajouté par fgets
            
             

            hashage(buff, hash);
            if (strlen(hash) != 64) { // Vérification du hash qui doit faire 64 bits
            printf("ATTENTION: Hash invalide pour '%s': %s (longueur: %lu)\n", buff, hash, strlen(hash));         
        }
        // On affiche le mot et son hash calculé 
            printf("Le Hash de : %s est --> %s\n", buff , hash);
            fprintf(condensats, "%s:%s\n", hash, buff);
            
        }        

fclose(dict);
fclose(condensats);

}






int main(int argc, char *argv[]) {
    // Vérification des lettres tapées par l'utilisateur
    
    if (argc < 3) {
        printf("Voici comment utiliser le programme : \n" " %s et ensuite choisir soit le mode G soit le mode L\n", argv[0]);
        printf("Exemples:\n");
        printf("  %s G dictionnaire.txt\n", argv[0]);
        printf("  %s L table_condensats.txt\n", argv[0]);
        return 1;
    }
    


    // Vérification du mode choisit
    if (strcmp(argv[1], "G") == 0) {
        printf("Vous avez choisi le mode Generate\n");
        printf("Veuillez entrer un fichier dictionnaire: %s\n", argv[2]);
        generate(argv[2]);  // Pour passe le fichier en paramètre   

    } else if (strcmp(argv[1], "L") == 0) {
        printf("Vous avez choisi le mode Lookup\n");
        printf("Veuillez entrer le fichier T3C: %s\n", argv[2]);
        lookup(argv[2]);
        
    } else {
        printf("Ce mode n'est pas disponible. Utilisez plutôt G pour le mode Generate ou L pour le mode Lookup.\n");
        return 1;
    }
    
    return 0;
}
