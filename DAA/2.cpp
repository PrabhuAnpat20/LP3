#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
using namespace std;

// Huffman Node class
class Node
{
public:
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f)
    {
        ch = c;
        freq = f;
        left = right = nullptr;
    }
};

// Comparator for min-heap
class Compare
{
public:
    bool operator()(Node *a, Node *b)
    {
        return a->freq > b->freq;
    }
};

// Function to print Huffman codes
void printCodes(Node *root, string code)
{
    if (!root)
        return;

    // If leaf node, print the code
    if (!root->left && !root->right)
        cout << root->ch << " : " << code << endl;

    printCodes(root->left, code + "0");
    printCodes(root->right, code + "1");
}

// Function to perform Huffman Encoding
void huffmanEncoding(string text)
{
    unordered_map<char, int> freq;

    // Step 1: Count frequency of each character
    for (char ch : text)
        freq[ch]++;

    // Step 2: Create min-heap (priority queue)
    priority_queue<Node *, vector<Node *>, Compare> pq;

    for (auto pair : freq)
        pq.push(new Node(pair.first, pair.second));

    // Step 3: Build Huffman Tree
    while (pq.size() > 1)
    {
        Node *left = pq.top();
        pq.pop();
        Node *right = pq.top();
        pq.pop();

        Node *newNode = new Node('\0', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        pq.push(newNode);
    }

    // Step 4: Print Huffman codes
    Node *root = pq.top();
    cout << "\nHuffman Codes:\n";
    printCodes(root, "");
}

int main()
{
    string text;
    cout << "Enter text: ";
    getline(cin, text);

    huffmanEncoding(text);
    return 0;
}
