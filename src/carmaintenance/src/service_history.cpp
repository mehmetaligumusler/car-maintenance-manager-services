/**
 * @file service_history.cpp
 * @brief Service history logging and management functions.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "carmaintenance.h"

// B+ Tree parameters
#define MAX_ENTRIES 4  /**< Maximum number of entries per node */
#define MIN_ENTRIES (MAX_ENTRIES / 2)
#define FILENAME "service_history.bin"

/**
 * @brief Structure for a service entry.
 */
typedef struct {
  int id;           /**< Unique identifier */
  char date[15];    /**< Date of the service */
  char type[20];    /**< Type of service */
  char provider[20];/**< Service provider */
  double cost;      /**< Cost of the service */
} ServiceEntry;

/**
 * @brief Structure for a B+ Tree node.
 */
typedef struct BPlusNode {
  bool isLeaf;                 /**< True if the node is a leaf node */
  int count;                   /**< Number of entries in the node */
  ServiceEntry entries[MAX_ENTRIES]; /**< Array of service entries */
  struct BPlusNode *children[MAX_ENTRIES + 1]; /**< Array of child pointers */
  struct BPlusNode *next;       /**< Pointer to the next leaf node */
} BPlusNode;

BPlusNode *root = NULL;          /**< Root node of the B+ Tree */
int currentID = 1;               /**< Starting unique ID for service entries */

// Helper functions
BPlusNode *createNode(bool isLeaf);
void splitChild(BPlusNode *parent, int index, BPlusNode *child);
void insertNonFull(BPlusNode *node, ServiceEntry entry);
void traverse(BPlusNode *node);
void edit_service_entry();
void delete_service_entry();
void save_service_history();
void load_service_history();

/**
 * @brief Creates a new B+ Tree node.
 * @param isLeaf True if the new node is a leaf node.
 * @return Pointer to the newly created node.
 */
BPlusNode *createNode(bool isLeaf) {
  BPlusNode *newNode = (BPlusNode *)malloc(sizeof(BPlusNode));
  newNode->isLeaf = isLeaf;
  newNode->count = 0;
  newNode->next = NULL;

  for (int i = 0; i < MAX_ENTRIES + 1; i++) {
    newNode->children[i] = NULL;
  }

  return newNode;
}

/**
 * @brief Logs a new service entry and inserts it into the B+ Tree.
 */
void log_service() {
  ServiceEntry newEntry;
  newEntry.id = currentID++;  // Assign unique ID
  printf("Enter service date: ");
  scanf("%s", newEntry.date);
  printf("Enter service type: ");
  scanf("%s", newEntry.type);
  printf("Enter service provider: ");
  scanf("%s", newEntry.provider);
  printf("Enter service cost: ");
  scanf("%lf", &newEntry.cost);

  if (root == NULL) {
    root = createNode(true);
    root->entries[0] = newEntry;
    root->count = 1;
  } else {
    if (root->count == MAX_ENTRIES) {
      BPlusNode *newRoot = createNode(false);
      newRoot->children[0] = root;
      splitChild(newRoot, 0, root);
      root = newRoot;
    }

    insertNonFull(root, newEntry);
  }

  printf("Service logged successfully.\n");
  save_service_history();  // Save entry to file
}

/**
 * @brief Splits a full child node.
 * @param parent The parent node of the child being split.
 * @param index The index of the child in the parent node.
 * @param child The child node that is full and needs to be split.
 */
void splitChild(BPlusNode *parent, int index, BPlusNode *child) {
  BPlusNode *newChild = createNode(child->isLeaf);
  newChild->count = MIN_ENTRIES;

  for (int i = 0; i < MIN_ENTRIES; i++) {
    newChild->entries[i] = child->entries[i + MIN_ENTRIES + 1];
  }

  if (!child->isLeaf) {
    for (int i = 0; i <= MIN_ENTRIES; i++) {
      newChild->children[i] = child->children[i + MIN_ENTRIES + 1];
    }
  }

  child->count = MIN_ENTRIES;

  for (int i = parent->count; i > index; i--) {
    parent->children[i + 1] = parent->children[i];
    parent->entries[i] = parent->entries[i - 1];
  }

  parent->children[index + 1] = newChild;
  parent->entries[index] = child->entries[MIN_ENTRIES];
  parent->count++;
}

/**
 * @brief Inserts a service entry into a non-full node.
 * @param node The node to insert the entry into.
 * @param entry The service entry to be inserted.
 */
void insertNonFull(BPlusNode *node, ServiceEntry entry) {
  int i = node->count - 1;

  if (node->isLeaf) {
    while (i >= 0 && strcmp(entry.date, node->entries[i].date) < 0) {
      node->entries[i + 1] = node->entries[i];
      i--;
    }

    node->entries[i + 1] = entry;
    node->count++;
  } else {
    while (i >= 0 && strcmp(entry.date, node->entries[i].date) < 0) {
      i--;
    }

    i++;

    if (node->children[i]->count == MAX_ENTRIES) {
      splitChild(node, i, node->children[i]);

      if (strcmp(entry.date, node->entries[i].date) > 0) {
        i++;
      }
    }

    insertNonFull(node->children[i], entry);
  }
}

/**
 * @brief Edits a service entry by ID.
 */
void edit_service_entry() {
  int id;
  printf("Enter the ID of the service to edit: ");
  scanf("%d", &id);
  BPlusNode *node = root;

  while (node != NULL) {
    int i;

    for (i = 0; i < node->count; i++) {
      if (node->entries[i].id == id) {
        printf("Enter new service type: ");
        scanf("%s", node->entries[i].type);
        printf("Enter new service provider: ");
        scanf("%s", node->entries[i].provider);
        printf("Enter new service cost: ");
        scanf("%lf", &node->entries[i].cost);
        printf("Service entry updated successfully.\n");
        save_service_history();  // Save changes to file
        return;
      }
    }

    node = node->isLeaf ? NULL : node->children[i];
  }

  printf("Service entry not found.\n");
}

/**
 * @brief Deletes a service entry by ID.
 */
void delete_service_entry() {
  int id;
  printf("Enter the ID of the service to delete: ");
  scanf("%d", &id);
  BPlusNode *node = root;

  while (node != NULL) {
    int i;

    for (i = 0; i < node->count; i++) {
      if (node->entries[i].id == id) {
        for (int j = i; j < node->count - 1; j++) {
          node->entries[j] = node->entries[j + 1];
        }

        node->count--;
        printf("Service entry deleted successfully.\n");
        save_service_history();  // Save changes to file
        return;
      }
    }

    node = node->isLeaf ? NULL : node->children[i];
  }

  printf("Service entry not found.\n");
}

/**
 * @brief Displays the entire service history.
 */
void view_service_history() {
  if (root == NULL) {
    printf("No service history available.\n");
    return;
  }

  BPlusNode *node = root;

  while (!node->isLeaf) {
    node = node->children[0];
  }

  printf("\n--- Service History ---\n");

  while (node != NULL) {
    for (int i = 0; i < node->count; i++) {
      printf("ID: %d, Date: %s, Type: %s, Provider: %s, Cost: %.2f\n",
             node->entries[i].id, node->entries[i].date, node->entries[i].type, node->entries[i].provider, node->entries[i].cost);
    }

    node = node->next;
  }
}

/**
 * @brief Saves the service history to a binary file.
 */
void save_service_history() {
  FILE *file = fopen(FILENAME, "wb");

  if (!file) {
    perror("Error opening file for writing");
    return;
  }

  BPlusNode *node = root;

  while (node != NULL) {
    fwrite(node->entries, sizeof(ServiceEntry), node->count, file);
    node = node->next;
  }

  fclose(file);
}

/**
 * @brief Loads the service history from a binary file.
 */
void load_service_history() {
  FILE *file = fopen(FILENAME, "rb");

  if (!file) {
    perror("Error opening file for reading");
    return;
  }

  ServiceEntry entry;

  while (fread(&entry, sizeof(ServiceEntry), 1, file)) {
    if (entry.id >= currentID) {
      currentID = entry.id + 1;
    }

    if (root == NULL) {
      root = createNode(true);
      root->entries[0] = entry;
      root->count = 1;
    } else {
      if (root->count == MAX_ENTRIES) {
        BPlusNode *newRoot = createNode(false);
        newRoot->children[0] = root;
        splitChild(newRoot, 0, root);
        root = newRoot;
      }

      insertNonFull(root, entry);
    }
  }

  fclose(file);
}

/**
 * @brief Main menu for the service history management system.
 */
void traverse(BPlusNode* node) {
    if (node != NULL) {
        int i;
        for (i = 0; i < node->count; i++) {
            if (!node->isLeaf) {
                traverse(node->children[i]);
            }
            printf("%s ", node->entries[i].date);
        }
        if (!node->isLeaf) {
            traverse(node->children[i]);
        }
    }
}


