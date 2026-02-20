#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char sale_date[20];
    long product_id;
    char product_name[50];
    char category[50];
    char subcategory[50];
    double unit_price;
    int quantity_sold;
    char country[50];
    char city[50];
} Sale;

int main() {
    FILE *file = fopen("sales.csv", "r");

    if (file == NULL) {
        printf("Eroare: Nu am gasit fisierul 'sales.csv' in folderul proiectului!\n");
        printf("Asigura-te ca ai copiat fisierul langa main.c\n");
        return 1;
    }

    char line[1024];
    double total_general = 0;
    int count = 0;

    // Ignoram prima linie (header-ul)
    fgets(line, 1024, file);

    // Citim si afisam primele 10 randuri pentru test
    printf("%-15s | %-15s | %-10s\n", "Data", "Produs", "Suma");
    printf("--------------------------------------------\n");

    while (fgets(line, 1024, file)) {
        Sale s;
        char *token = strtok(line, ",");
        if(token) strcpy(s.sale_date, token);

        token = strtok(NULL, ",");
        if(token) s.product_id = atol(token);

        token = strtok(NULL, ",");
        if(token) strcpy(s.product_name, token);

        token = strtok(NULL, ","); // categorie
        token = strtok(NULL, ","); // subcategorie

        token = strtok(NULL, ",");
        if(token) s.unit_price = atof(token);

        token = strtok(NULL, ",");
        if(token) s.quantity_sold = atoi(token);

        double valoare_tranzactie = s.unit_price * s.quantity_sold;
        total_general += valoare_tranzactie;
        count++;

        if(count <= 10) { // Afisam doar primele 10 sa vedem ca merge
            printf("%-15s | %-15s | %-10.2f\n", s.sale_date, s.product_name, valoare_tranzactie);
        }
    }

    printf("\n...\n");
    printf("--------------------------------------------\n");
    printf("TOTAL INREGISTRARI: %d\n", count);
    printf("VENIT TOTAL: %.2f\n", total_general);
    printf("--------------------------------------------\n");

    fclose(file);
    return 0;
}
