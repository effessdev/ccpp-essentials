#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

typedef struct Node {
  int key;
  int value;
  struct Node *next;
} Node;

#define TABLE_SIZE 10007

static int hash(int key) {
  int h = key % TABLE_SIZE;
  return h < 0 ? h + TABLE_SIZE : h;
}

static bool insert(Node **table, int key, int val) {
  int idx = hash(key);
  Node *node = (Node *)malloc(sizeof(Node));
  if (!node) {
    return false;
  }
  node->key = key;
  node->value = val;
  node->next = table[idx];
  table[idx] = node;
  return true;
}

static Node *find(Node **table, int key) {
  int idx = hash(key);
  Node *curr = table[idx];
  while (curr != NULL) {
    if (curr->key == key) {
      return curr;
    }
    curr = curr->next;
  }
  return NULL;
}

static void freeTable(Node **table) {
  for (int i = 0; i < TABLE_SIZE; i++) {
    Node *curr = table[i];
    while (curr != NULL) {
      Node *temp = curr;
      curr = curr->next;
      free(temp);
    }
  }
  free(table);
}

int *twoSum(int *nums, int numsSize, int target, int *returnSize) {
  Node **table = (Node **)calloc(TABLE_SIZE, sizeof(Node *));
  if (!table) {
    *returnSize = 0;
    return NULL;
  }

  for (int i = 0; i < numsSize; i++) {
    long long complement = (long long)target - nums[i];
    Node *found_node;
    if (complement >= INT_MIN && complement <= INT_MAX) {
      found_node = find(table, complement);
      if (found_node != NULL) {
        int *result = malloc(2 * sizeof(int));
        if (!result) {
          *returnSize = 0;
          freeTable(table);
          return NULL;
        }
        result[0] = i;
        result[1] = found_node->value;
        *returnSize = 2;
        freeTable(table);
        return result;
      }
    }

    if (!insert(table, nums[i], i)) {
      *returnSize = 0;
      freeTable(table);
      return NULL;
    }
  }

  *returnSize = 0;
  freeTable(table);
  return NULL;
}

// ==============================================
//  TEST
// ==============================================

int main() {
  int nums[5] = {1, 2, 3, 4, 5};
  int returnSize = 0;
  int *result = twoSum(&nums[0], 5, 3, &returnSize);
  if (result != NULL) {
    printf("%d, %d\n", result[0], result[1]);
    free(result);
  } else {
    printf("No two sum solution found\n");
  }
}
