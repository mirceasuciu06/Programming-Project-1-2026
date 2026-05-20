#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ADS_FILE "ads.txt"
#define DATA_FILE "favorites.dat"
#define NUM_ADS 10

#define COLOR_RESET   "\033[0m"
#define COLOR_TITLE   "\033[1;33m"   /* bold yellow  – property title  */
#define COLOR_PRICE   "\033[1;32m"   /* bold green   – price           */
#define COLOR_LOC     "\033[1;36m"   /* bold cyan    – location        */
#define COLOR_FAV     "\033[1;35m"   /* bold magenta – favorites label */
#define COLOR_ERR     "\033[1;31m"   /* bold red     – error messages  */

struct ad {
    char title[100];
    char description[500];
    int price;
    struct details {
        char location[100];
        int size, rooms, bathrooms, floors, parking, year;
    } details;
    int isFavorite;
    int isBought;      
} fav[NUM_ADS];

struct ad list[NUM_ADS];


static int read_int(const char *prompt) {
    int val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &val) == 1) return val;
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        printf(COLOR_ERR "  Invalid input – please enter a whole number.\n" COLOR_RESET);
    }
}

static int read_int_range(const char *prompt, int lo, int hi) {
    int val;
    while (1) {
        val = read_int(prompt);
        if (val >= lo && val <= hi) return val;
        printf(COLOR_ERR "  Out of range – enter a number between %d and %d.\n" COLOR_RESET, lo, hi);
    }
}

static void wait_enter(void) {
    int c;
    printf("Press ENTER to go back: ");
    while ((c = getchar()) != '\n' && c != EOF);
    getchar();
}


static void init_default_ads(void) {
    struct ad defaults[NUM_ADS] = {
        {"Modern Family House", "Spacious modern home with large garden and open living area.", 320000,
         {"Cluj-Napoca, Romania", 180, 5, 3, 2, 2, 2016}, 0, 0},
        {"City Center Apartment", "Bright apartment close to shops, restaurants and public transport.", 145000,
         {"Timisoara, Romania", 75, 3, 2, 1, 1, 2010}, 0, 0},
        {"Luxury Villa", "Premium villa with swimming pool and large terrace.", 780000,
         {"Bucharest, Romania", 420, 8, 5, 3, 4, 2018}, 0, 0},
        {"Cozy Suburban Home", "Quiet residential area with backyard and garage.", 210000,
         {"Arad, Romania", 140, 4, 2, 2, 2, 2005}, 0, 0},
        {"Downtown Studio Loft", "Compact loft perfect for young professionals.", 98000,
         {"Brasov, Romania", 45, 1, 1, 1, 0, 2014}, 0, 0},
        {"Mountain View Chalet", "Beautiful chalet with wooden interior and mountain views.", 350000,
         {"Sinaia, Romania", 200, 6, 3, 2, 2, 2012}, 0, 0},
        {"Lakeside Cottage", "Relaxing cottage near the lake with private dock.", 265000,
         {"Oradea, Romania", 160, 5, 2, 2, 2, 2008}, 0, 0},
        {"Modern Duplex", "Stylish duplex with separate entrances and garden.", 295000,
         {"Iasi, Romania", 190, 6, 3, 2, 2, 2017}, 0, 0},
        {"Historic Townhouse", "Renovated historic property with classic architecture.", 410000,
         {"Sibiu, Romania", 220, 7, 3, 3, 1, 1935}, 0, 0},
        {"Eco Smart Home", "Energy-efficient home with solar panels and smart systems.", 360000,
         {"Timisoara, Romania", 170, 5, 3, 2, 2, 2021}, 0, 0}
    };

    for (int i = 0; i < NUM_ADS; ++i) {
        list[i] = defaults[i];
        list[i].isFavorite = 0;
        list[i].isBought   = 0;
    }
}


static void save_ads(void) {
    FILE *f = fopen(ADS_FILE, "w");
    if (!f) { perror("Failed to open ads file for writing"); return; }
    for (int i = 0; i < NUM_ADS; ++i) {
        fprintf(f, "%s|%s|%d|%s|%d|%d|%d|%d|%d|%d\n",
                list[i].title, list[i].description, list[i].price,
                list[i].details.location, list[i].details.size,
                list[i].details.rooms, list[i].details.bathrooms,
                list[i].details.floors, list[i].details.parking,
                list[i].details.year);
    }
    fclose(f);
}

static void load_ads(void) {
    FILE *f = fopen(ADS_FILE, "r");
    if (!f) { init_default_ads(); save_ads(); return; }

    char line[1024];
    int idx = 0;
    while (idx < NUM_ADS && fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') continue;

        char *token = strtok(line, "|");
        if (!token) break;
        strncpy(list[idx].title, token, sizeof(list[idx].title)-1);
        list[idx].title[sizeof(list[idx].title)-1] = '\0';

        token = strtok(NULL, "|"); if (!token) break;
        strncpy(list[idx].description, token, sizeof(list[idx].description)-1);
        list[idx].description[sizeof(list[idx].description)-1] = '\0';

        token = strtok(NULL, "|"); if (!token) break; list[idx].price = atoi(token);
        token = strtok(NULL, "|"); if (!token) break;
        strncpy(list[idx].details.location, token, sizeof(list[idx].details.location)-1);
        list[idx].details.location[sizeof(list[idx].details.location)-1] = '\0';

        token = strtok(NULL, "|"); if (!token) break; list[idx].details.size      = atoi(token);
        token = strtok(NULL, "|"); if (!token) break; list[idx].details.rooms     = atoi(token);
        token = strtok(NULL, "|"); if (!token) break; list[idx].details.bathrooms = atoi(token);
        token = strtok(NULL, "|"); if (!token) break; list[idx].details.floors    = atoi(token);
        token = strtok(NULL, "|"); if (!token) break; list[idx].details.parking   = atoi(token);
        token = strtok(NULL, "|"); if (!token) break; list[idx].details.year      = atoi(token);

        list[idx].isFavorite = 0;
        list[idx].isBought   = 0;
        idx++;
    }
    fclose(f);

    if (idx != NUM_ADS) { init_default_ads(); save_ads(); }
}

void save_data(void) {
    FILE *f = fopen(DATA_FILE, "wb");
    if (!f) { perror("Failed to open favorites file for writing"); return; }
    
    int flags[NUM_ADS][2];
    for (int i = 0; i < NUM_ADS; ++i) {
        flags[i][0] = list[i].isFavorite ? 1 : 0;
        flags[i][1] = list[i].isBought   ? 1 : 0;
    }
    fwrite(flags, sizeof(flags), 1, f);
    fclose(f);
}

void load_data(void) {
    load_ads();

    FILE *f = fopen(DATA_FILE, "rb");
    if (!f) {
        for (int i = 0; i < NUM_ADS; ++i) {
            list[i].isFavorite = 0;
            list[i].isBought   = 0;
            fav[i].isFavorite  = 0;
            fav[i].isBought    = 0;
        }
        save_data();
        return;
    }

    int flags[NUM_ADS][2];
    size_t read = fread(flags, sizeof(flags), 1, f);
    fclose(f);

    if (read == 1) {
        for (int i = 0; i < NUM_ADS; ++i) {
            list[i].isFavorite = flags[i][0];
            list[i].isBought   = flags[i][1];
            if (list[i].isFavorite && !list[i].isBought) fav[i] = list[i];
            else fav[i].isFavorite = 0;
        }
    } else {
        for (int i = 0; i < NUM_ADS; ++i) {
            list[i].isFavorite = 0;
            list[i].isBought   = 0;
            fav[i].isFavorite  = 0;
            fav[i].isBought    = 0;
        }
        save_data();
    }
}


static void buy_ad(int index) {
    printf(COLOR_PRICE "\nCongratulations! You have purchased \"%s\" for %d EUR.\n" COLOR_RESET,
           list[index].title, list[index].price);

    list[index].isBought   = 1;
    list[index].isFavorite = 0;
    fav[index].isFavorite  = 0;
    fav[index].isBought    = 1;

    save_data();
}


static void print_ad_line(int i, struct ad *a) {
    printf("%d. " COLOR_TITLE "%s" COLOR_RESET "\n", i, a->title);
}

static void print_ad_summary(struct ad *a) {
    printf("Title:       " COLOR_TITLE "%s" COLOR_RESET "\n", a->title);
    printf("Description: %s\n", a->description);
    printf("Price:       " COLOR_PRICE "%d EUR" COLOR_RESET "\n", a->price);
}

static void print_ad_details(struct ad *a) {
    print_ad_summary(a);
    printf("Location:       " COLOR_LOC "%s" COLOR_RESET "\n", a->details.location);
    printf("Size:           %d m^2\n", a->details.size);
    printf("Rooms:          %d\n",      a->details.rooms);
    printf("Bathrooms:      %d\n",      a->details.bathrooms);
    printf("Floors:         %d\n",      a->details.floors);
    printf("Parking spaces: %d\n",      a->details.parking);
    printf("Year built:     %d\n",      a->details.year);
}


void header(void) {
    printf("--------------\n");
    printf("1 - View ads\n");
    printf("2 - " COLOR_FAV "Favorites list" COLOR_RESET "\n");
    printf("0 - Exit\n");
    printf("--------------\n");
}

void view(void) {
    printf("Available Ads:\n");
    int hasAny = 0;
    for (int i = 0; i < NUM_ADS; i++) {
        if (!list[i].isBought) {
            print_ad_line(i, &list[i]);
            hasAny = 1;
        }
    }
    if (!hasAny) {
        printf("No properties available.\n");
        wait_enter();
        return;
    }

    int choice = read_int_range(
        "Ad number to view details (-1 to go back, 0-9 for an ad): ",
        -1, NUM_ADS - 1);

    if (choice == -1) return;

    if (list[choice].isBought) {
        system("clear");
        printf(COLOR_ERR "That property has already been bought and is no longer available.\n" COLOR_RESET);
        wait_enter();
        return;
    }

    system("clear");
    print_ad_summary(&list[choice]);
    printf("1 - More details\n");
    printf("2 - Add to favorites\n");
    printf("3 - Buy property\n");
    printf("0 - Back to menu\n");

    int action = read_int_range("Enter option (0, 1, 2 or 3): ", 0, 3);

    if (action == 1) {
        system("clear");
        print_ad_details(&list[choice]);
    } else if (action == 2) {
        if (list[choice].isFavorite == 0) {
            list[choice].isFavorite = 1;
            fav[choice] = list[choice];
            save_data();
            printf(COLOR_FAV "Ad added to favorites!\n" COLOR_RESET);
        } else {
            printf(COLOR_ERR "Ad is already in favorites!\n" COLOR_RESET);
        }
    } else if (action == 3) {
        printf("Are you sure you want to buy " COLOR_TITLE "%s" COLOR_RESET
               " for " COLOR_PRICE "%d EUR" COLOR_RESET "?\n",
               list[choice].title, list[choice].price);
        int confirm = read_int_range("Confirm purchase (1 = Yes, 0 = No): ", 0, 1);
        if (confirm == 1) {
            buy_ad(choice);
        } else {
            printf("Purchase cancelled.\n");
        }
    }

    if (action != 0) wait_enter();
}

void favorites(void) {
    printf(COLOR_FAV "Favorite Ads:\n" COLOR_RESET);
    int hasFav = 0;
    for (int i = 0; i < NUM_ADS; i++) {
        if (fav[i].isFavorite && !fav[i].isBought) {
            print_ad_line(i, &fav[i]);
            hasFav = 1;
        }
    }
    if (!hasFav) {
        printf("No favorites yet.\n");
        wait_enter();
        return;
    }

    int choice = read_int_range(
        "Ad number to view details (-1 to go back, 0-9 for an ad): ",
        -1, NUM_ADS - 1);

    if (choice == -1) return;

    if (fav[choice].isFavorite == 0 || fav[choice].isBought) {
        system("clear");
        printf(COLOR_ERR "That ad is not in your favorites!\n" COLOR_RESET);
        wait_enter();
        return;
    }

    system("clear");
    print_ad_summary(&list[choice]);
    printf("1 - More details\n");
    printf("2 - Remove from favorites\n");
    printf("3 - Buy property\n");
    printf("0 - Back to menu\n");

    int action = read_int_range("Enter option (0, 1, 2 or 3): ", 0, 3);

    if (action == 1) {
        system("clear");
        print_ad_details(&list[choice]);
    } else if (action == 2) {
        list[choice].isFavorite = 0;
        fav[choice].isFavorite  = 0;
        save_data();
        printf(COLOR_FAV "Ad removed from favorites!\n" COLOR_RESET);
    } else if (action == 3) {
        printf("Are you sure you want to buy " COLOR_TITLE "%s" COLOR_RESET
               " for " COLOR_PRICE "%d EUR" COLOR_RESET "?\n",
               list[choice].title, list[choice].price);
        int confirm = read_int_range("Confirm purchase (1 = Yes, 0 = No): ", 0, 1);
        if (confirm == 1) {
            buy_ad(choice);
        } else {
            printf("Purchase cancelled.\n");
        }
    }

    if (action != 0) wait_enter();
}

void menu(int op) {
    switch (op) {
    case 1: view();      break;
    case 2: favorites(); break;
    case 0: printf("EXIT!\n"); break;
    default: printf(COLOR_ERR "Invalid option!\n" COLOR_RESET); break;
    }
}

int main(void) {
    load_data();

    int option;
    do {
        system("clear");
        header();
        option = read_int_range("Enter option (0 to exit, 1 or 2): ", 0, 2);
        system("clear");
        menu(option);
    } while (option > 0 && option <= 2);

    return 0;
}