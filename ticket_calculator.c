#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 2048
#define MAX_NAME_LEN 256
#define MAX_BUYERS 10000

// Struct to hold our aggregated data
typedef struct {
    char name[MAX_NAME_LEN];
    int count;
    int cost;
} Buyer;

Buyer buyers[MAX_BUYERS];
int num_buyers = 0;

// Recreated Cost Formula
int calculate_cost(int count) {
    int cost = 0;
    while (count > 0) {
        if (count >= 30) {
            cost += 100;
            count -= 30;
        } else if (count >= 10) {
            cost += 40;
            count -= 10;
        } else if (count >= 5) {
            cost += 20;
            count -= 5;
        } else {
            cost += 5 * count;
            count = 0;
        }
    }
    return cost;
}

// Function to extract the 4th column (holderName) from a CSV line
void extract_holder_name(const char* line, char* holderName) {
    int col = 0;
    int i = 0, j = 0;
    int in_quotes = 0;
    
    holderName[0] = '\0'; // Initialize empty string
    
    while(line[i] != '\0' && line[i] != '\n' && line[i] != '\r') {
        if(line[i] == '"') {
            in_quotes = !in_quotes;
        } else if(line[i] == ',' && !in_quotes) {
            col++;
            if(col == 4) break; // We've moved past the 4th column
        } else if(col == 3) {
            // We are inside the 4th column (index 3)
            if (j < MAX_NAME_LEN - 1) {
                holderName[j++] = line[i];
            }
        }
        i++;
    }
    holderName[j] = '\0';
}

int main(int argc, char *argv[]) {
    // Require the file path as a command-line argument
    if (argc < 2) {
        printf("Usage: %s <path_to_tickets_csv>\n", argv[0]);
        return 1;
    }

    // Open the file using the provided path
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Error: Could not open file at '%s'. Please check the path and try again.\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LEN];
    char holderName[MAX_NAME_LEN];
    
    // Read and skip the CSV header line
    if (fgets(line, sizeof(line), file) == NULL) {
        printf("Error: File is empty.\n");
        fclose(file);
        return 1;
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        extract_holder_name(line, holderName);
        
        // Skip empty names 
        if (strlen(holderName) == 0) continue;

        // Search for existing buyer to aggregate count
        int found = 0;
        for (int i = 0; i < num_buyers; i++) {
            if (strcmp(buyers[i].name, holderName) == 0) {
                buyers[i].count++;
                found = 1;
                break;
            }
        }

        // If new buyer, add to the array
        if (!found && num_buyers < MAX_BUYERS) {
            strcpy(buyers[num_buyers].name, holderName);
            buyers[num_buyers].count = 1;
            num_buyers++;
        }
    }
    fclose(file);

    // 1. Print Number of Buyers
    printf("Number of Buyers: %d\n", num_buyers);
    printf("--------------------------------------------------\n");
    
    // Print Table Header
    printf("%-30s | %-5s | %-5s\n", "holderName", "count", "cost");
    printf("--------------------------------------------------\n");

    // 2. Apply cost formula and print the final "dataframe"
    for (int i = 0; i < num_buyers; i++) {
        buyers[i].cost = calculate_cost(buyers[i].count);
        printf("%-30s | %-5d | %-5d\n", buyers[i].name, buyers[i].count, buyers[i].cost);
    }

    return 0;
}