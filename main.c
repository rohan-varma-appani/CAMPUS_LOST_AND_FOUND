#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

typedef struct {
    char name[50];
    char category[30];
    char location[50];
    char date[20];
    char description[100];
    int status;
    char contact[31];
} Item;

Item lostItems[MAX], foundItems[MAX];
int lostCount = 0, foundCount = 0;

// ---------- INPUT FUNCTIONS ----------

void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int readNumber(void) {
    char buffer[100];
    readLine(buffer, sizeof(buffer));
    return atoi(buffer);
}

int equalIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

// ---------- FILE HANDLING ----------

void saveLostItems(void) {
    FILE *fp = fopen("lost.dat", "wb");

    if (fp == NULL) {
        printf("Error saving lost items.\n");
        return;
    }

    fwrite(&lostCount, sizeof(int), 1, fp);
    fwrite(lostItems, sizeof(Item), lostCount, fp);
    fclose(fp);
}

void saveFoundItems(void) {
    FILE *fp = fopen("found.dat", "wb");

    if (fp == NULL) {
        printf("Error saving found items.\n");
        return;
    }

    fwrite(&foundCount, sizeof(int), 1, fp);
    fwrite(foundItems, sizeof(Item), foundCount, fp);
    fclose(fp);
}

/* Layout used by the original program's data files. */
typedef struct {
    char name[50], category[30], location[50], date[20], description[100];
    int status;
} LegacyItem;

static int loadItems(const char *filename, Item items[]) {
    FILE *fp = fopen(filename, "rb");
    int count = 0;
    if (!fp) return 0;
    if (fread(&count, sizeof(count), 1, fp) != 1 || count < 0 || count > MAX) {
        fclose(fp);
        return 0;
    }
    long start = ftell(fp);
    if (start < 0 || fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return 0;
    }
    long size = ftell(fp) - start;
    if (fseek(fp, start, SEEK_SET) != 0) {
        fclose(fp);
        return 0;
    }
    int loaded = 0;
    if (size == (long)(count * sizeof(Item))) {
        loaded = (int)fread(items, sizeof(Item), count, fp);
    } else if (size == (long)(count * sizeof(LegacyItem))) {
        for (int i = 0; i < count; i++) {
            LegacyItem old;
            if (fread(&old, sizeof(old), 1, fp) != 1) break;
            memcpy(items[i].name, old.name, sizeof(old.name));
            memcpy(items[i].category, old.category, sizeof(old.category));
            memcpy(items[i].location, old.location, sizeof(old.location));
            memcpy(items[i].date, old.date, sizeof(old.date));
            memcpy(items[i].description, old.description, sizeof(old.description));
            items[i].status = old.status;
            items[i].contact[0] = '\0';
            loaded++;
        }
    }
    fclose(fp);
    return loaded;
}

void loadLostItems(void) {
    lostCount = loadItems("lost.dat", lostItems);
}

void loadFoundItems(void) {
    foundCount = loadItems("found.dat", foundItems);
}

// ---------- ITEM DETAILS ----------

void enterDetails(Item *item) {
    printf("Enter item name: ");
    readLine(item->name, sizeof(item->name));

    printf("Enter category: ");
    readLine(item->category, sizeof(item->category));

    printf("Enter location: ");
    readLine(item->location, sizeof(item->location));

    printf("Enter date: ");
    readLine(item->date, sizeof(item->date));

    printf("Enter description: ");
    readLine(item->description, sizeof(item->description));

    printf("Enter your contact number (optional, admin only): ");
    readLine(item->contact, sizeof(item->contact));

    item->status = 0;
}

void displayItem(Item item, int number, int isFound) {
    printf("\nItem Number: %d\n", number);
    printf("Name: %s\n", item.name);
    printf("Category: %s\n", item.category);
    printf("Location: %s\n", item.location);
    printf("Date: %s\n", item.date);
    printf("Description: %s\n", item.description);

    if (isFound) {
        if (item.status == 0)
            printf("Status: Pending Verification\n");
        else if (item.status == 1)
            printf("Status: Verified\n");
        else if (item.status == 2)
            printf("Status: Returned\n");
        else
            printf("Status: Unknown\n");
    }

    printf("------------------------------\n");
}

// ---------- REPORT LOST ITEM ----------

void reportLost(void) {
    if (lostCount >= MAX) {
        printf("Lost item storage is full.\n");
        return;
    }

    printf("\n--- REPORT LOST ITEM ---\n");
    enterDetails(&lostItems[lostCount]);

    lostCount++;
    saveLostItems();

    printf("Lost item reported successfully.\n");
}

// ---------- REPORT FOUND ITEM ----------

void reportFound(void) {
    if (foundCount >= MAX) {
        printf("Found item storage is full.\n");
        return;
    }

    printf("\n--- REPORT FOUND ITEM ---\n");
    enterDetails(&foundItems[foundCount]);

    foundCount++;
    saveFoundItems();

    printf("Found item reported successfully.\n");
}

// ---------- VIEW RECORDS ----------

void viewLost(void) {
    printf("\n--- LOST ITEMS ---\n");

    if (lostCount == 0) {
        printf("No lost items available.\n");
        return;
    }

    for (int i = 0; i < lostCount; i++) {
        displayItem(lostItems[i], i + 1, 0);
    }
}

void viewFound(void) {
    printf("\n--- FOUND ITEMS ---\n");

    if (foundCount == 0) {
        printf("No found items available.\n");
        return;
    }

    for (int i = 0; i < foundCount; i++) {
        displayItem(foundItems[i], i + 1, 1);
    }
}

// ---------- SEARCH ----------

void searchItems(void) {
    char search[50];
    int matches = 0;

    printf("\nEnter item name to search: ");
    readLine(search, sizeof(search));

    printf("\n--- SEARCH RESULTS ---\n");

    for (int i = 0; i < lostCount; i++) {
        if (equalIgnoreCase(lostItems[i].name, search)) {
            printf("\nLost Item:\n");
            displayItem(lostItems[i], i + 1, 0);
            matches++;
        }
    }

    for (int i = 0; i < foundCount; i++) {
        if (equalIgnoreCase(foundItems[i].name, search)) {
            printf("\nFound Item:\n");
            displayItem(foundItems[i], i + 1, 1);
            matches++;
        }
    }

    if (matches == 0)
        printf("No matching items found.\n");
    else
        printf("Total matches: %d\n", matches);
}

// ---------- ADMIN DASHBOARD ----------

void adminDashboard(void) {
    int pending = 0;
    int verified = 0;
    int returned = 0;

    for (int i = 0; i < foundCount; i++) {
        switch (foundItems[i].status) {
            case 0:
                pending++;
                break;

            case 1:
                verified++;
                break;

            case 2:
                returned++;
                break;
        }
    }

    printf("\n================================\n");
    printf("        ADMIN DASHBOARD\n");
    printf("================================\n");
    printf("Total Lost Items     : %d\n", lostCount);
    printf("Total Found Items    : %d\n", foundCount);
    printf("Pending Verification : %d\n", pending);
    printf("Verified Items       : %d\n", verified);
    printf("Returned Items       : %d\n", returned);
    printf("================================\n");
}

// ---------- VERIFY FOUND ITEM ----------

void verifyItem(void) {
    if (foundCount == 0) {
        printf("No found items available.\n");
        return;
    }

    viewFound();

    printf("Enter found item number to verify: ");
    int number = readNumber();

    if (number < 1 || number > foundCount) {
        printf("Invalid item number.\n");
        return;
    }

    int index = number - 1;

    if (foundItems[index].status == 0) {
        foundItems[index].status = 1;
        saveFoundItems();

        printf("Item verified successfully.\n");
    } else if (foundItems[index].status == 1) {
        printf("Item is already verified.\n");
    } else {
        printf("Item has already been returned.\n");
    }
}

// ---------- MARK ITEM AS RETURNED ----------

void markReturned(void) {
    if (foundCount == 0) {
        printf("No found items available.\n");
        return;
    }

    viewFound();

    printf("Enter found item number to mark returned: ");
    int number = readNumber();

    if (number < 1 || number > foundCount) {
        printf("Invalid item number.\n");
        return;
    }

    int index = number - 1;

    if (foundItems[index].status == 0) {
        printf("Verify the item first.\n");
        return;
    }

    if (foundItems[index].status == 2) {
        printf("Item is already returned.\n");
        return;
    }

    if (foundItems[index].status != 1) {
        printf("Invalid item status.\n");
        return;
    }

    foundItems[index].status = 2;
    saveFoundItems();

    printf("\nItem returned successfully.\n");

    // Display updated dashboard immediately
    adminDashboard();
}

// ---------- DELETE RECORDS ----------

void deleteRecord(void) {
    printf("\n--- DELETE RECORD ---\n");
    printf("1. Delete Lost Item\n");
    printf("2. Delete Found Item\n");
    printf("3. Cancel\n");
    printf("Enter choice: ");

    int choice = readNumber();
    int number;
    char confirmation[10];

    if (choice == 1) {
        viewLost();

        if (lostCount == 0)
            return;

        printf("Enter lost item number: ");
        number = readNumber();

        if (number < 1 || number > lostCount) {
            printf("Invalid item number.\n");
            return;
        }

        int lostIndex = number - 1;
        int foundIndex = -1;

        printf("\nIf this lost item has a corresponding "
               "returned found item, select it below.\n");
        viewFound();

        printf("Enter corresponding found item number "
               "(0 for none): ");

        int foundNumber = readNumber();

        if (foundNumber < 0 || foundNumber > foundCount) {
            printf("Invalid found item number.\n");
            return;
        }

        if (foundNumber > 0) {
            foundIndex = foundNumber - 1;

            if (foundItems[foundIndex].status != 2) {
                printf("Found item must be returned "
                       "before deleting both records.\n");
                return;
            }
        }

        printf("Type YES to confirm deletion: ");
        readLine(confirmation, sizeof(confirmation));

        if (!equalIgnoreCase(confirmation, "YES")) {
            printf("Deletion cancelled.\n");
            return;
        }

        if (foundIndex >= 0) {
            for (int i = foundIndex; i < foundCount - 1; i++) {
                foundItems[i] = foundItems[i + 1];
            }

            foundCount--;
            saveFoundItems();
        }

        for (int i = lostIndex; i < lostCount - 1; i++) {
            lostItems[i] = lostItems[i + 1];
        }

        lostCount--;
        saveLostItems();

        printf("Selected records deleted successfully.\n");
    }

    else if (choice == 2) {
        viewFound();

        if (foundCount == 0)
            return;

        printf("Enter found item number: ");
        number = readNumber();

        if (number < 1 || number > foundCount) {
            printf("Invalid item number.\n");
            return;
        }

        int index = number - 1;

        printf("Type YES to confirm deletion: ");
        readLine(confirmation, sizeof(confirmation));

        if (!equalIgnoreCase(confirmation, "YES")) {
            printf("Deletion cancelled.\n");
            return;
        }

        for (int i = index; i < foundCount - 1; i++) {
            foundItems[i] = foundItems[i + 1];
        }

        foundCount--;
        saveFoundItems();

        printf("Found item deleted successfully.\n");
    }

    else if (choice == 3) {
        printf("Deletion cancelled.\n");
        return;
    }

    else {
        printf("Invalid choice.\n");
        return;
    }

    adminDashboard();
}

// ---------- ADMIN CONTACT LIST ----------
void viewContacts(void) {
    printf("\n--- REPORTER CONTACTS ---\n");
    for (int i = 0; i < lostCount; i++) {
        printf("Lost #%d | %s | %s\n", i + 1, lostItems[i].name,
               lostItems[i].contact[0] ? lostItems[i].contact : "Not provided");
    }
    for (int i = 0; i < foundCount; i++) {
        printf("Found #%d | %s | %s\n", i + 1, foundItems[i].name,
               foundItems[i].contact[0] ? foundItems[i].contact : "Not provided");
    }
    if (lostCount == 0 && foundCount == 0) printf("No reports available.\n");
}

// ---------- ADMIN PANEL ----------

void adminPanel(void) {
    char password[50];
    int choice;

    printf("\nEnter admin password: ");
    readLine(password, sizeof(password));

    if (strcmp(password, "admin123") != 0) {
        printf("Incorrect password.\n");
        return;
    }

    printf("Admin login successful.\n");

    do {
        printf("\n================================\n");
        printf("          ADMIN PANEL\n");
        printf("================================\n");
        printf("1. Admin Dashboard\n");
        printf("2. View Lost Items\n");
        printf("3. View Found Items\n");
        printf("4. Verify Found Item\n");
        printf("5. Mark Item as Returned\n");
        printf("6. Delete Record\n");
        printf("7. Search Items\n");
        printf("8. View Reporter Contacts\n");
        printf("0. Logout\n");
        printf("Enter choice: ");

        choice = readNumber();

        switch (choice) {
            case 1:
                adminDashboard();
                break;

            case 2:
                viewLost();
                break;

            case 3:
                viewFound();
                break;

            case 4:
                verifyItem();
                break;

            case 5:
                markReturned();
                break;

            case 6:
                deleteRecord();
                break;

            case 7:
                searchItems();
                break;

            case 8:
                viewContacts();
                break;

            case 0:
                printf("Admin logged out.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);
}

// ---------- MAIN FUNCTION ----------

int main(void) {
    int choice;

    loadLostItems();
    loadFoundItems();

    do {
        printf("\n================================\n");
        printf("  CAMPUS LOST AND FOUND SYSTEM\n");
        printf("================================\n");
        printf("1. Report Lost Item\n");
        printf("2. Report Found Item\n");
        printf("3. View Lost Items\n");
        printf("4. View Found Items\n");
        printf("5. Search Items\n");
        printf("6. Admin Panel\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        choice = readNumber();

        switch (choice) {
            case 1:
                reportLost();
                break;

            case 2:
                reportFound();
                break;

            case 3:
                viewLost();
                break;

            case 4:
                viewFound();
                break;

            case 5:
                searchItems();
                break;

            case 6:
                adminPanel();
                break;

            case 0:
                saveLostItems();
                saveFoundItems();
                printf("Thank you for using the system.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);

    return 0;
}