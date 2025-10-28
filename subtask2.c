// subtask 2. task 2b
// the number of pairs of phones that don’t fall under the network range

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {                           // Node structure for the binary tree
    int val;
    struct Node *left, *right;                  
} Node;

typedef struct {                                // Queue for building the tree
    Node **arr;                                 // The array arr holds multiple pointers, each pointing to a different node
    int front, rear;
} Queue;

Queue *createQueue(int n) {                     // Returns a pointer to the created queue 
    Queue *q = malloc(sizeof(Queue));           // Allocate memory for the queue
    q->arr = malloc(sizeof(Node *) * n);        // Allocate memory for the array of node pointers
    q->front = q->rear = 0;                     
    return q;
}

void enqueue(Queue *q, Node *x) { 
    q->arr[q->rear++] = x;                      // Adds a node pointer to the rear of the queue
}

Node *dequeue(Queue *q) { 
    return q->arr[q->front++];                  // Removes and returns the front node pointer from the queue
}

bool isEmpty(Queue *q) { 
    return q->front == q->rear;                 // Checks if queue is empty
}


Node *buildTree(int *arr, int n) {              // Builds a binary tree from the level-order array
    if (n == 0 || arr[0] == 0) return NULL;

    Queue *q = createQueue(n);
    Node *root = malloc(sizeof(Node));
    root->val = arr[0];
    root->left = root->right = NULL;
    enqueue(q, root);                           // Add root to queue

    int i = 1;                                  // Start reading children from i=1

    while (!isEmpty(q) && i < n) {              // Loop until queue is empty or array is exhausted

        Node *curr = dequeue(q);

        if (i < n && arr[i] == 1) {             // left child
            curr->left = malloc(sizeof(Node));
            curr->left->val = 1;
            curr->left->left = curr->left->right = NULL;
            enqueue(q, curr->left);
        }
        i++;

        if (i < n && arr[i] == 1) {             // right child
            curr->right = malloc(sizeof(Node));
            curr->right->val = 1;
            curr->right->left = curr->right->right = NULL;
            enqueue(q, curr->right);
        }
        i++;
    }

    free(q->arr);
    free(q);
    return root;
}

// DFS to count minimum phones

/* This function returns one of 3 states for each node:
0 → This node needs a phone.
1 → This node has a phone.
2 → This node is covered by a phone (in parent or child).*/

int phones = 0;

int dfs(Node *root) {
    if (!root) return 2;                        // NULL nodes are covered

    int left = dfs(root->left);                 // Recursively get the status of left and right children (post order)
    int right = dfs(root->right);

    if (left == 0 || right == 0) {
        phones++;
        return 1;                               // Place phone here
    }
    
    if (left == 1 || right == 1)
        return 2;                               // Covered

    return 0;                                   // Needs phone
}

int minPhones(Node *root) {
    phones = 0;
    if (dfs(root) == 0) phones++;               // If the root itself still needs a phone after DFS, add one more.
    return phones;
}

bool isPrime(int n) {
    if (n < 2) return false;                    // 0 and 1 are not prime
    for (int i = 2; i * i <= n; i++)            // Check divisibility up to sqrt(n)
        if (n % i == 0) return false;
    return true;
}

// Generate first 'm' prime numbers

int *generatePrimes(int m) {
    int *primes = malloc(sizeof(int) * m);      // Allocate array to hold m primes
    int count = 0, num = 2;                     // Start checking from 2 (first prime)

    while (count < m) {                         // Until we find m primes
        if (isPrime(num))
            primes[count++] = num;              // Store prime number
        num++;
    }
    return primes;
}

// Count number of prime pairs whose XOR lies outside the range [l, r]
   
int countOutOfRangePairs(int *primes, int m, int l, int r) {
    int count = 0;
    for (int i = 0; i < m; i++) {
        for (int j = i + 1; j < m; j++) {       // Check all unique pairs (i < j)
            int x = primes[i] ^ primes[j];      // XOR of the two primes
            if (x < l || x > r)                 // Check if outside [l, r]
                count++;                        // Count this pair
        }
    }
    return count;
}

void freeTree(Node *root) {                     // Free memory allocated for the tree (post-order)

    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}


int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int *arr = malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    int l, r;
    scanf("%d %d", &l, &r);

    Node *root = buildTree(arr, n);
    int m = minPhones(root);

    int *primes = generatePrimes(m);             // Get first m primes

    int outPairs = countOutOfRangePairs(primes, m, l, r);       // Count phone pairs whose XOR is outside [l, r] range

    printf("%d\n%d\n", m, outPairs);

    free(primes);                                // Free all allocated memory
    freeTree(root);
    free(arr);
    return 0;
}
