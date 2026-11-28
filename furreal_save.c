#include <stdio.h>
#include <time.h>
#include "furreal_save.h"

#define SAVE_FILE "furreal_save.dat"
#define MAX_STAT 100

/* Save pet information and timestamp */
void savePet(const struct Pet *pet)
{
    FILE *file = fopen(SAVE_FILE, "w");

    if (file == NULL) {
        printf("Error saving pet data.\n");
        return;
    }

    time_t currentTime = time(NULL);

    fprintf(file, "%s\n", pet->name);

    fprintf(file, "%d\n", pet->energy);
    fprintf(file, "%d\n", pet->hunger);
    fprintf(file, "%d\n", pet->happiness);
    fprintf(file, "%d\n", pet->hygiene);
    fprintf(file, "%d\n", pet->alive);

    fprintf(file, "%.2f\n", pet->survivalTime);

    fprintf(file, "%lld\n", (long long)currentTime);

    fclose(file);

    printf("Pet successfully saved!\n");
}


/* Load pet information and apply offline depletion */
int loadPet(struct Pet *pet)
{
    FILE *file = fopen(SAVE_FILE, "r");

    if (file == NULL) {
        printf("No saved pet found.\n");
        return 0;
    }

    long long lastSaveTime;
    char name[ MAX_SIZE ];

    int result = fscanf(file,
        "%99s %d %d %d %d %d %lf %lld",
        name,
        &pet->energy,
        &pet->hunger,
        &pet->happiness,
        &pet->hygiene,
        &pet->alive,
        &pet->survivalTime,
        &lastSaveTime
    );

    if (result != 8) {
        fclose(file);
        printf("Invalid save file.\n");
        return 0;
    }

    snprintf(pet->name, MAX_SIZE, "%s", name);

    fclose(file);

    /* Calculate offline time */
    time_t currentTime = time(NULL);

    double offlineSeconds =
        difftime(currentTime, (time_t)lastSaveTime);

    if (offlineSeconds < 0) {
        offlineSeconds = 0;
    }

    /* Calculate complete offline hours */
    int offlineHours = (int)(offlineSeconds / 3600);

    /* Deduct 2 points per hour */
    int decrease = offlineHours * 2;

    pet->energy -= decrease;
    pet->hunger -= decrease;
    pet->happiness -= decrease;
    pet->hygiene -= decrease;

    /* Prevent negative stats */
    if (pet->energy < 0) pet->energy = 0;
    if (pet->hunger < 0) pet->hunger = 0;
    if (pet->happiness < 0) pet->happiness = 0;
    if (pet->hygiene < 0) pet->hygiene = 0;

    checkPetStatus(pet);

    printf("\nWelcome back!\n");
    printf("Your pet was offline for %d complete hours.\n", offlineHours);
    printf("Each stat decreased by %d points.\n", decrease);

    return 1;
}


/* Check pet status */
void checkPetStatus(struct Pet *pet)
{
    if (pet->energy <= 0 ||
        pet->hunger <= 0 ||
        pet->happiness <= 0 ||
        pet->hygiene <= 0) {

        pet->alive = 0;
    }
}