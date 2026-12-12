#include <iostream>
#include <queue>
#include <string>
using namespace std;

struct Node {
    char data;
    int freq;

    Node* left;
    Node* right;

    Node(char d, int f) {
        data = d;
        freq = f;
        left = NULL;
        right = NULL;
    }
};

void printCodes(Node* root, string code) {

    if (root == NULL)
        return;

    if (root->left == NULL && root->right == NULL) {
        cout << root->data << " : " << code << endl;
        return;
    }

    printCodes(root->left, code + "0");
    printCodes(root->right, code + "1");
}

Node* Huffman(char chars[], int freq[], int n) {

    priority_queue<
        pair<int, Node*>,
        vector<pair<int, Node*>>,
        greater<pair<int, Node*>>
    > Q;

    // Insert
    for (int i = 0; i < n; i++) {
        Node* node = new Node(chars[i], freq[i]);

        Q.push({freq[i], node});
    }

    //Huffman tree
    for (int i = 1; i <= n - 1; i++) {

        Node* x = Q.top().second;
        Q.pop();

        Node* y = Q.top().second;
        Q.pop();

        // Create new node
        Node* z = new Node('@', x->freq + y->freq);

        z->left = x;
        z->right = y;

        // Insert new node
        Q.push({z->freq, z});
    }

    return Q.top().second;
}

int main() {

    char chars[] = {'A', 'B', 'C', 'D', 'E'};
    int freq[] = {81 , 10 , 1 , 90 , 1};

    int n = 5;

    Node* root = Huffman(chars, freq, n);

    cout << "Huffman Codes:\n";

    printCodes(root, "");

    return 0;
}

