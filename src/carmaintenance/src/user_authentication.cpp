/**
 * @file user_authentication.cpp
 * @brief User authentication functionality for the Car Maintenance Application
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "carmaintenance.h"

#define USER_DATA_FILENAME "user_data.bin" /**< File name for uncompressed user data */
#define USER_DATA_COMPRESSED_FILENAME "user_data.huf" /**< File name for compressed user data */

// Global user table
User userTable[TABLE_SIZE];

/**
 * @brief First hash function for generating index in the hash table.
 * @param key The key (username) to hash.
 * @return Hash index.
 */
int hashFunction1(const char *key) {
  int hash = 0;

  for (int i = 0; key[i] != '\0'; i++) {
    hash = (hash * 31 + key[i]) % TABLE_SIZE;
  }

  return hash;
}

/**
 * @brief Second hash function for resolving collisions.
 * @param key The key (username) to hash.
 * @return Secondary hash index.
 */
int hashFunction2(const char *key) {
  int hash = 0;

  for (int i = 0; key[i] != '\0'; i++) {
    hash = (hash * 17 + key[i]) % (TABLE_SIZE - 1) + 1;
  }

  return hash;
}

/**
 * @brief Generates a unique user ID based on the username.
 * @param username The username to generate ID for.
 * @return Generated user ID.
 */
int generateUserID(const char *username) {
  int id = 0;

  for (int i = 0; username[i] != '\0'; i++) {
    id = (id * 31 + username[i]) % 100000;  // Keep ID within 0-99999
  }

  return id;
}

/**
 * @brief Adds a new user to the hash table.
 * @param username The username of the new user.
 * @param password The password of the new user.
 * @return True if the user was added successfully, false if the username already exists.
 */
bool addUser(const char *username, const char *password) {
  int index = hashFunction1(username);
  int step = hashFunction2(username);

  // Check if the username already exists
  for (int i = 0; i < TABLE_SIZE; i++) {
    int checkIndex = (index + i * step) % TABLE_SIZE;

    if (userTable[checkIndex].isOccupied && strcmp(userTable[checkIndex].username, username) == 0) {
      return false; // Deny if username already exists
    }
  }

  // Add the new user if username does not exist
  for (int i = 0; i < TABLE_SIZE; i++) {
    int newIndex = (index + i * step) % TABLE_SIZE;

    if (!userTable[newIndex].isOccupied) {
      strcpy(userTable[newIndex].username, username);
      strcpy(userTable[newIndex].password, password);
      userTable[newIndex].isOccupied = true;
      save_users_to_file();  // Save to .huf file
      return true;
    }
  }

  return false; // Table is full
}

/**
 * @brief Authenticates a user by username and password.
 * @param username The username of the user.
 * @param password The password of the user.
 * @return True if authentication succeeds, false otherwise.
 */
bool authenticateUser(const char *username, const char *password) {
  load_users_from_file(); // Load latest data from .huf file
  int index = hashFunction1(username);
  int step = hashFunction2(username);

  for (int i = 0; i < TABLE_SIZE; i++) {
    int newIndex = (index + i * step) % TABLE_SIZE;

    if (userTable[newIndex].isOccupied && strcmp(userTable[newIndex].username, username) == 0) {
      return strcmp(userTable[newIndex].password, password) == 0;
    }
  }

  return false; // User not found
}

/**
 * @brief Prompts for login credentials and attempts to authenticate the user.
 */
void login() {
  char username[30], password[30];
  printf("Username: ");
  scanf("%29s", username);
  printf("Password: ");
  scanf("%29s", password);

  if (authenticateUser(username, password)) {
    printf("Login successful.\n");
  } else {
    printf("Invalid credentials.\n");
  }
}

/**
 * @brief Prompts for new user credentials and registers the user.
 */
void register_user() {
  char username[30], password[30];
  printf("Username: ");
  scanf("%29s", username);
  printf("Password: ");
  scanf("%29s", password);

  if (addUser(username, password)) {
    printf("User registered successfully.\n");
  } else {
    printf("User registration failed.\n");
  }
}

/**
 * @brief Activates guest mode.
 */
void guest_mode() {
  printf("Guest mode Activated.\n");
}

/**
 * @brief Counts the frequency of each byte in the input buffer.
 * @param input The input buffer.
 * @param inputSize The size of the input buffer.
 * @param frequencies The frequency array to populate.
 */
void countFrequencies(const unsigned char *input, size_t inputSize, int *frequencies) {
  for (int i = 0; i < 256; i++) {
    frequencies[i] = 0;
  }

  for (size_t i = 0; i < inputSize; i++) {
    frequencies[input[i]]++;
  }
}

/**
 * @brief Builds the Huffman tree based on byte frequencies.
 * @param frequencies The frequency array.
 * @return Pointer to the root of the Huffman tree.
 */
HuffmanNode *buildHuffmanTree(int *frequencies) {
  HuffmanNode **nodes = (HuffmanNode **)malloc(256 * sizeof(HuffmanNode *));
  int nodeCount = 0;

  for (int i = 0; i < 256; i++) {
    if (frequencies[i] > 0) {
      HuffmanNode *node = (HuffmanNode *)malloc(sizeof(HuffmanNode));
      node->symbol = (unsigned char)i;
      node->frequency = frequencies[i];
      node->left = NULL;
      node->right = NULL;
      nodes[nodeCount++] = node;
    }
  }

  if (nodeCount == 0) {
    free(nodes);
    return NULL;
  }

  while (nodeCount > 1) {
    for (int i = 0; i < nodeCount - 1; i++) {
      for (int j = i + 1; j < nodeCount; j++) {
        if (nodes[i]->frequency > nodes[j]->frequency) {
          HuffmanNode *temp = nodes[i];
          nodes[i] = nodes[j];
          nodes[j] = temp;
        }
      }
    }

    HuffmanNode *left = nodes[0];
    HuffmanNode *right = nodes[1];
    HuffmanNode *parent = (HuffmanNode *)malloc(sizeof(HuffmanNode));
    parent->symbol = '\0';
    parent->frequency = left->frequency + right->frequency;
    parent->left = left;
    parent->right = right;

    for (int i = 2; i < nodeCount; i++) {
      nodes[i - 2] = nodes[i];
    }

    nodeCount -= 2;
    nodes[nodeCount++] = parent;
  }

  HuffmanNode *root = nodes[0];
  free(nodes);
  return root;
}

/**
 * @brief Generates Huffman codes for each symbol based on the Huffman tree.
 * @param node The current node in the Huffman tree.
 * @param codes The array to store generated codes.
 * @param code Temporary array to hold current code path.
 * @param codeLength Length of the current code path.
 */
void generateCodes(HuffmanNode *node, Code *codes, int *code, int codeLength) {
  if (node == NULL)
    return;

  if (node->left == NULL && node->right == NULL) {
    codes[node->symbol].length = codeLength;

    for (int i = 0; i < codeLength; i++) {
      codes[node->symbol].bits[i] = code[i];
    }
  } else {
    if (node->left != NULL) {
      code[codeLength] = 0;
      generateCodes(node->left, codes, code, codeLength + 1);
    }

    if (node->right != NULL) {
      code[codeLength] = 1;
      generateCodes(node->right, codes, code, codeLength + 1);
    }
  }
}

/**
 * @brief Frees memory allocated for the Huffman tree.
 * @param node Pointer to the root of the Huffman tree.
 */
void freeHuffmanTree(HuffmanNode *node) {
  if (node == NULL)
    return;

  freeHuffmanTree(node->left);
  freeHuffmanTree(node->right);
  free(node);
}

/**
 * @brief Compresses data using Huffman encoding.
 * @param input The input data buffer.
 * @param inputSize The size of the input data.
 * @param output The compressed output buffer.
 * @param outputSize The size of the compressed output buffer.
 */
void compress_buffer(const unsigned char *input, size_t inputSize, unsigned char **output, size_t *outputSize) {
  int frequencies[256];
  countFrequencies(input, inputSize, frequencies);
  HuffmanNode *root = buildHuffmanTree(frequencies);

  if (root == NULL) {
    printf("No data to compress.\n");
    *output = NULL;
    *outputSize = 0;
    return;
  }

  Code codes[256];

  for (int i = 0; i < 256; i++) {
    codes[i].length = 0;
  }

  int code[256];
  generateCodes(root, codes, code, 0);
  int totalBits = 0;

  for (size_t i = 0; i < inputSize; i++) {
    totalBits += codes[input[i]].length;
  }

  int byteCount = (totalBits + 7) / 8;
  unsigned char *encodedBytes = (unsigned char *)malloc(byteCount);
  memset(encodedBytes, 0, byteCount);
  int bitIndex = 0;

  for (size_t i = 0; i < inputSize; i++) {
    Code *codePtr = &codes[input[i]];

    for (int j = 0; j < codePtr->length; j++) {
      if (codePtr->bits[j]) {
        encodedBytes[bitIndex / 8] |= (1 << (7 - (bitIndex % 8)));
      }

      bitIndex++;
    }
  }

  int uniqueSymbols = 0;

  for (int i = 0; i < 256; i++) {
    if (frequencies[i] > 0) {
      uniqueSymbols++;
    }
  }

  size_t headerSize = sizeof(int) +
                      uniqueSymbols * (sizeof(unsigned char) + sizeof(int)) +
                      sizeof(int);
  size_t totalOutputSize = headerSize + byteCount * sizeof(unsigned char);
  unsigned char *outBuffer = (unsigned char *)malloc(totalOutputSize);
  unsigned char *p = outBuffer;
  memcpy(p, &uniqueSymbols, sizeof(int));
  p += sizeof(int);

  for (int i = 0; i < 256; i++) {
    if (frequencies[i] > 0) {
      unsigned char symbol = (unsigned char)i;
      memcpy(p, &symbol, sizeof(unsigned char));
      p += sizeof(unsigned char);
      memcpy(p, &frequencies[i], sizeof(int));
      p += sizeof(int);
    }
  }

  memcpy(p, &totalBits, sizeof(int));
  p += sizeof(int);
  memcpy(p, encodedBytes, byteCount);
  *output = outBuffer;
  *outputSize = totalOutputSize;
  free(encodedBytes);
  freeHuffmanTree(root);
}

/**
 * @brief Decompresses Huffman-encoded data.
 * @param input The compressed data buffer.
 * @param inputSize The size of the compressed data.
 * @param output The decompressed output buffer.
 * @param outputSize The size of the decompressed output buffer.
 */
void decompress_buffer(const unsigned char *input, size_t inputSize, unsigned char **output, size_t *outputSize) {
  const unsigned char *p = input;
  int uniqueSymbols;
  memcpy(&uniqueSymbols, p, sizeof(int));
  p += sizeof(int);
  int frequencies[256] = { 0 };

  for (int i = 0; i < uniqueSymbols; i++) {
    unsigned char symbol;
    int freq;
    memcpy(&symbol, p, sizeof(unsigned char));
    p += sizeof(unsigned char);
    memcpy(&freq, p, sizeof(int));
    p += sizeof(int);
    frequencies[symbol] = freq;
  }

  HuffmanNode *root = buildHuffmanTree(frequencies);

  if (root == NULL) {
    printf("No data to decompress.\n");
    *output = NULL;
    *outputSize = 0;
    return;
  }

  int totalBits;
  memcpy(&totalBits, p, sizeof(int));
  p += sizeof(int);
  int byteCount = (totalBits + 7) / 8;
  unsigned char *encodedBytes = (unsigned char *)malloc(byteCount);
  memcpy(encodedBytes, p, byteCount);
  HuffmanNode *current = root;
  int bitIndex = 0;
  size_t maxOutputSize = totalBits;
  unsigned char *outBuffer = (unsigned char *)malloc(maxOutputSize);
  size_t outputLen = 0;

  for (int i = 0; i < totalBits; i++) {
    unsigned char byte = encodedBytes[bitIndex / 8];
    int bit = (byte >> (7 - (bitIndex % 8))) & 1;
    bitIndex++;

    if (bit == 0) {
      current = current->left;
    } else {
      current = current->right;
    }

    if (current == NULL) {
      printf("Error: Invalid Huffman Code.\n");
      free(encodedBytes);
      free(outBuffer);
      freeHuffmanTree(root);
      *output = NULL;
      *outputSize = 0;
      return;
    }

    if (current->left == NULL && current->right == NULL) {
      if (outputLen >= maxOutputSize) {
        maxOutputSize *= 2;
        outBuffer = (unsigned char *)realloc(outBuffer, maxOutputSize);
      }

      outBuffer[outputLen++] = current->symbol;
      current = root;
    }
  }

  *output = outBuffer;
  *outputSize = outputLen;
  free(encodedBytes);
  freeHuffmanTree(root);
}

/**
 * @brief Saves users to a .huf file using Huffman compression.
 */
void save_users_to_file() {
  int numOccupied = 0;

  for (int i = 0; i < TABLE_SIZE; i++) {
    if (userTable[i].isOccupied) {
      numOccupied++;
    }
  }

  if (numOccupied == 0) {
    printf("No user to save.\n");
    return;
  }

  size_t bufferSize = numOccupied * sizeof(User);
  unsigned char *buffer = (unsigned char *)malloc(bufferSize);
  int index = 0;

  for (int i = 0; i < TABLE_SIZE; i++) {
    if (userTable[i].isOccupied) {
      memcpy(buffer + index * sizeof(User), &userTable[i], sizeof(User));
      index++;
    }
  }

  unsigned char *compressedData = NULL;
  size_t compressedSize = 0;
  compress_buffer(buffer, bufferSize, &compressedData, &compressedSize);
  FILE *file = fopen(USER_DATA_COMPRESSED_FILENAME, "wb");

  if (!file) {
    perror("Failed to open .huf file for writing");
    free(buffer);
    free(compressedData);
    return;
  }

  fwrite(&compressedSize, sizeof(size_t), 1, file);
  fwrite(compressedData, 1, compressedSize, file);
  fclose(file);
  remove(USER_DATA_FILENAME);
  free(buffer);
  free(compressedData);
}

/**
 * @brief Loads users from a .huf file using Huffman decompression.
 */
void load_users_from_file() {
  FILE *file = fopen(USER_DATA_COMPRESSED_FILENAME, "rb");

  if (!file) {
    perror("Failed to open .huf file for reading");
    return;
  }

  size_t compressedSize = 0;

  if (fread(&compressedSize, sizeof(size_t), 1, file) != 1) {
    printf("Error reading compressed data size from .huf file.\n");
    fclose(file);
    return;
  }

  unsigned char *compressedData = (unsigned char *)malloc(compressedSize);

  if (fread(compressedData, 1, compressedSize, file) != compressedSize) {
    printf("Error reading compressed data from .huf file.\n");
    fclose(file);
    free(compressedData);
    return;
  }

  fclose(file);
  unsigned char *decompressedData = NULL;
  size_t decompressedSize = 0;
  decompress_buffer(compressedData, compressedSize, &decompressedData, &decompressedSize);

  if (decompressedData == NULL) {
    printf("Error decompressing data from .huf file.\n");
    free(compressedData);
    return;
  }

  size_t numUsers = decompressedSize / sizeof(User);

  if (decompressedSize % sizeof(User) != 0) {
    printf("Error: Corrupted decompressed data.\n");
    free(compressedData);
    free(decompressedData);
    return;
  }

  memset(userTable, 0, sizeof(userTable));
  User *users = (User *)decompressedData;

  for (size_t i = 0; i < numUsers; i++) {
    User *user = &users[i];
    int index = hashFunction1(user->username);
    int step = hashFunction2(user->username);

    for (int j = 0; j < TABLE_SIZE; j++) {
      int newIndex = (index + j * step) % TABLE_SIZE;

      if (!userTable[newIndex].isOccupied) {
        userTable[newIndex] = *user;
        break;
      }
    }
  }

  free(compressedData);
  free(decompressedData);
}
