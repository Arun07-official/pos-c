#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// structure declaration for items
struct item {
  int id;
  char name[50];
  int quantity;
  float price;
};

// structure declarations for selling / generating receipts
struct receipt_item {
  char name[50];
  float price;
  int quantity;
  float line_total;
};

#define MAX_LIMITS 100

// Function declarations
void add_items();
void display_items();
void search_item();
void edit_item();
void delete_item();
int get_next_id();
void sell_items();

// =================== MAIN MENU ===================
int main() {
  int choice;

  while (1) {
    printf("\n=== Inventory Menu ===\n");
    printf("1. Add Items\n");
    printf("2. Display Items\n");
    printf("3. Search Item\n");
    printf("4. Edit Item\n");
    printf("5. Delete Item\n");
    printf("6. Sell Items\n");
    printf("7. Exit\n");
    printf("Enter your choice (1-7): ");
    scanf("%d", &choice);

    // switch cases for the user to select different choices

    switch (choice) {
    case 1:
      add_items();
      break;
    case 2:
      display_items();
      break;
    case 3:
      search_item();
      break;
    case 4:
      edit_item();
      break;
    case 5:
      delete_item();
      break;
    case 6:
      sell_items();
      break;
    case 7:
      printf("Exited the program successfully.\n");
      return 0;
    default:
      printf("Invalid choice! Try again.\n");
    }
  }
  return 0;
}

// =================== GET NEXT ID ===================
int get_next_id() {
  FILE *fptr = fopen("items.txt", "r");
  if (fptr == NULL)
    return 1;

  int maxId = 0;

  struct item it;

  //   scanning the file and generating new id for the items
  while (fscanf(fptr, "%d %s %d %f", &it.id, it.name, &it.quantity,
                &it.price) == 4) {
    if (it.id > maxId)
      maxId = it.id;
  }

  fclose(fptr);
  return maxId + 1;
}

// =================== ADD ITEMS ===================
void add_items() {
  FILE *fptr = fopen("items.txt", "a");
  if (fptr == NULL) {
    printf("Error opening file!\n");
    return;
  }

  int n;
  printf("Enter the number of items you want to add: ");
  scanf("%d", &n);

  struct item it;
  int next_id = get_next_id();

  for (int i = 0; i < n; i++) {
    printf("\nEnter details for Item %d:\n", i + 1);
    it.id = next_id++;
    printf("Item Name: ");
    scanf("%s", it.name);
    printf("Item Quantity: ");
    scanf("%d", &it.quantity);
    printf("Item Price: ");
    scanf("%f", &it.price);

    fprintf(fptr, "%d %s %d %.2f\n", it.id, it.name, it.quantity, it.price);
  }

  fclose(fptr);
  printf("\n%d item(s) added successfully!\n", n);
}

// =================== DISPLAY ITEMS ===================
void display_items() {
  FILE *fptr = fopen("items.txt", "r");
  if (fptr == NULL) {
    printf("No items found!\n");
    return;
  }

  struct item it;
  printf("\n=== Inventory Items ===\n");
  while (fscanf(fptr, "%d %s %d %f", &it.id, it.name, &it.quantity,
                &it.price) == 4) {
    printf("ID: %d | Name: %s | Quantity: %d | Price: %.2f\n", it.id, it.name,
           it.quantity, it.price);
  }

  fclose(fptr);
}

// =================== SEARCH ITEM ===================
void search_item() {
  int id;
  printf("Enter the product ID to search: ");
  scanf("%d", &id);

  FILE *fptr = fopen("items.txt", "r");
  if (fptr == NULL) {
    printf("No items found!\n");
    return;
  }

  struct item it;
  int found = 0;
  while (fscanf(fptr, "%d %s %d %f", &it.id, it.name, &it.quantity,
                &it.price) == 4) {
    if (it.id == id) {
      printf("\nItem Found:\n");
      printf("ID: %d | Name: %s | Quantity: %d | Price: %.2f\n", it.id, it.name,
             it.quantity, it.price);
      found = 1;
      break;
    }
  }

  if (!found)
    printf("Item with ID %d not found.\n", id);

  fclose(fptr);
}

// =================== EDIT ITEM ===================
void edit_item() {
  int id;
  printf("Enter the Item ID you want to edit: ");
  scanf("%d", &id);

  FILE *fptr = fopen("items.txt", "r");
  FILE *temp = fopen("temp.txt", "w");
  if (fptr == NULL || temp == NULL) {
    printf("Error opening file!\n");
    return;
  }

  struct item it;
  int found = 0;

  while (fscanf(fptr, "%d %s %d %f", &it.id, it.name, &it.quantity,
                &it.price) == 4) {
    if (it.id == id) {
      found = 1;
      printf("\nEditing Item ID %d\n", id);
      printf("New Item Name: ");
      scanf("%s", it.name);
      printf("New Item Quantity: ");
      scanf("%d", &it.quantity);
      printf("New Item Price: ");
      scanf("%f", &it.price);
    }
    fprintf(temp, "%d %s %d %.2f\n", it.id, it.name, it.quantity, it.price);
  }

  fclose(fptr);
  fclose(temp);

  if (found) {
    remove("items.txt");
    rename("temp.txt", "items.txt");
    printf("\nItem edited successfully!\n");
  } else {
    remove("temp.txt");
    printf("Item with ID %d not found.\n", id);
  }
}

// =================== DELETE ITEM ===================
void delete_item() {
  int id, found = 0;
  FILE *fptr = fopen("items.txt", "r");
  if (fptr == NULL) {
    printf("Cannot open file.\n");
    return;
  }

  FILE *temp = fopen("temp.txt", "w");
  struct item it;

  printf("Enter the Item ID: ");
  scanf("%d", &id);

  while (fscanf(fptr, "%d %s %d %f", &it.id, it.name, &it.quantity,
                &it.price) == 4) {
    if (it.id == id) {
      found = 1;
    } else {
      fprintf(temp, "%d %s %d %.2f\n", it.id, it.name, it.quantity, it.price);
    }
  }

  fclose(fptr);
  fclose(temp);
  if (found) {
    remove("items.txt");
    rename("temp.txt", "items.txt");
    printf("\nItem with ID %d deleted successfully!\n", id);
  } else {
    remove("temp.txt");
    printf("Item with ID %d not found.\n", id);
  }
}

// =================== SELL ITEMS ===================
void sell_items() {
  struct receipt_item rti[MAX_LIMITS];
  int sales_count = 0;
  float total = 0.0, discount = 0.0, cash = 0.0, change = 0.0;
  char more = 'y';

  do {
    int id;
    printf("Enter Item ID to sell: ");
    scanf("%d", &id);

    FILE *fptr = fopen("items.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if (fptr == NULL || temp == NULL) {
      printf("Error opening file!\n");
      return;
    }

    struct item it;
    int found = 0, quantity = 0;

    while (fscanf(fptr, "%d %s %d %f", &it.id, it.name, &it.quantity,
                  &it.price) == 4) {
      if (it.id == id) {
        found = 1;
        printf("Product found: %s - Price: %.2f | In stock: %d\n", it.name,
               it.price, it.quantity);
        printf("Enter quantity to sell: ");
        scanf("%d", &quantity);

        if (quantity > it.quantity) {
          printf("Insufficient stock! Only %d available.\n", it.quantity);
          quantity = 0;
        } else if (quantity > 0) {
          it.quantity -= quantity;
          float line_total = it.price * quantity;
          total += line_total;

          if (sales_count < MAX_LIMITS) {
            strcpy(rti[sales_count].name, it.name);
            rti[sales_count].price = it.price;
            rti[sales_count].quantity = quantity;
            rti[sales_count].line_total = line_total;
            sales_count++;
          }
        }
      }
      fprintf(temp, "%d %s %d %.2f\n", it.id, it.name, it.quantity, it.price);
    }

    fclose(fptr);
    fclose(temp);
    remove("items.txt");
    rename("temp.txt", "items.txt");

    if (!found)
      printf("Item with ID %d not found.\n", id);

    printf("Do you want to add more products (y/n)? ");
    scanf(" %c", &more);

  } while (more == 'y' || more == 'Y');

  printf("\nTotal amount before discount: %.2f\n", total);

  printf("Apply discount (percentage, 0 if none): ");
  scanf("%f", &discount);
  if (discount > 0)
    total -= total * (discount / 100);

  printf("Total amount to pay: %.2f\n", total);

  do {
    printf("Enter cash tendered: ");
    scanf("%f", &cash);
    if (cash < total)
      printf("Insufficient cash! Need at least %.2f\n", total);
  } while (cash < total);

  change = cash - total;

  FILE *rcpt = fopen("receipts.txt", "a");
  if (rcpt == NULL) {
    printf("Cannot open receipts file.\n");
    return;
  }

  fprintf(rcpt, "\n==== Receipt ====\n");
  fprintf(rcpt, "Item\tQTY\tPRICE\tTOTAL\n");
  printf("ITEM\tQTY\tPRICE\tTOTAL\n");
  for (int i = 0; i < sales_count; i++) {
    fprintf(rcpt, "%s\t%d\t%.2f\t%.2f\n", rti[i].name, rti[i].quantity,
            rti[i].price, rti[i].line_total);
    printf("%s\t%d\t%.2f\t%.2f\n", rti[i].name, rti[i].quantity, rti[i].price,
           rti[i].line_total);
  }
  fprintf(rcpt, "---------------------------\n");
  if (discount > 0)
    fprintf(rcpt, "Discount: %.2f%%\n", discount);
  fprintf(rcpt, "Total   : %.2f\n", total);
  fprintf(rcpt, "Cash    : %.2f\n", cash);
  fprintf(rcpt, "Change  : %.2f\n", change);
  fprintf(rcpt, "===========================\n");
  fclose(rcpt);

  printf("---------------------------\n");
  if (discount > 0)
    printf("Discount: %.2f%%\n", discount);
  printf("Total   : %.2f\n", total);
  printf("Cash    : %.2f\n", cash);
  printf("Change  : %.2f\n", change);
}