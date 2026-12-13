#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Trie structure for efficient maximum XOR queries
struct TrieNode {
    TrieNode* children[2];
    TrieNode() {
        children[0] = children[1] = nullptr;
    }
};

void insert(TrieNode* root, long long val) {
    TrieNode* curr = root;
    for (int i = 40; i >= 0; --i) {
        int bit = (val >> i) & 1;
        if (!curr->children[bit]) {
            curr->children[bit] = new TrieNode();
        }
        curr = curr->children[bit];
    }
}

long long query(TrieNode* root, long long val) {
    TrieNode* curr = root;
    long long max_xor = 0;
    for (int i = 40; i >= 0; --i) {
        int bit = (val >> i) & 1;
        int target_bit = 1 - bit; // We want the opposite bit to maximize XOR
        if (curr->children[target_bit]) {
            max_xor |= (1LL << i);
            curr = curr->children[target_bit];
        } else {
            curr = curr->children[bit];
        }
    }
    return max_xor;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // Prefix XORs (prefix_xor[i] stores XOR sum of first i elements)
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        pref[i + 1] = pref[i] ^ a[i];
    }

    TrieNode* root = new TrieNode();
    
    // Insert all prefix XORs into the Trie (including the empty prefix 0)
    for (int i = 0; i <= n; ++i) {
        insert(root, pref[i]);
    }

    long long max_total_xor = 0;
    long long suff_xor = 0;

    // Try all possible suffixes (from taking 0 elements from suffix up to all n)
    for (int i = n; i >= 0; --i) {
        // Query the Trie with the current suffix XOR to find the best prefix XOR
        max_total_xor = max(max_total_xor, query(root, suff_xor));
        
        if (i > 0) {
            suff_xor ^= a[i - 1];
        }
    }

    cout << max_total_xor << "\n";

    return 0;
}