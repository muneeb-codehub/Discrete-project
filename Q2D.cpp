#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <cmath>

using namespace std;

// Function to compute Cartesian product of two sets
vector<pair<int, int>> cartesianProduct(const vector<int>& set1, const vector<int>& set2) {
    vector<pair<int, int>> product;
    for (int a : set1) {
        for (int b : set2) {
            product.push_back(make_pair(a, b));
        }
    }
    return product;
}

// Function to check if a relation is reflexive
bool isReflexive(const vector<pair<int, int>>& relation, const vector<int>& set1) {
    for (int a : set1) {
        bool found = false;
        for (const auto& pair : relation) {
            if (pair.first == a && pair.second == a) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

// Function to check if a relation is symmetric
bool isSymmetric(const vector<pair<int, int>>& relation) {
    for (const auto& pair : relation) {
        bool found = false;
        for (const auto& p : relation) {
            if (p.first == pair.second && p.second == pair.first) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

// Function to check if a relation is antisymmetric
bool isAntisymmetric(const vector<pair<int, int>>& relation) {
    for (const auto& pair : relation) {
        if (pair.first != pair.second) {
            for (const auto& p : relation) {
                if (p.first == pair.second && p.second == pair.first) {
                    return false;
                }
            }
        }
    }
    return true;
}

int main() {
    int n1, n2;
    
    cout << "Enter the number of elements in Set 1 (at least 3): ";
    cin >> n1;
    
    if (n1 < 3) {
        cout << "Set 1 must have at least 3 elements!" << endl;
        return 1;
    }
    
    vector<int> set1(n1);
    cout << "Enter " << n1 << " elements for Set 1: ";
    for (int i = 0; i < n1; i++) {
        cin >> set1[i];
    }
    
    cout << "Enter the number of elements in Set 2 (at least 3): ";
    cin >> n2;
    
    if (n2 < 3) {
        cout << "Set 2 must have at least 3 elements!" << endl;
        return 1;
    }
    
    vector<int> set2(n2);
    cout << "Enter " << n2 << " elements for Set 2: ";
    for (int i = 0; i < n2; i++) {
        cin >> set2[i];
    }
    
    // Compute Cartesian product
    vector<pair<int, int>> cartesian = cartesianProduct(set1, set2);
    
    cout << "\nCartesian Product (Set1 x Set2):" << endl;
    for (const auto& pair : cartesian) {
        cout << "(" << pair.first << ", " << pair.second << ") ";
    }
    cout << endl;
    
    // Total number of possible relations on cartesian product
    long long totalRelations = pow(2, cartesian.size());
    cout << "\n1. Total number of relations: " << totalRelations << endl;
    
    // Count reflexive relations
    // A relation is reflexive if it contains all (a,a) pairs for all a in set1
    vector<pair<int, int>> reflexivePairs;
    for (int a : set1) {
        bool found = false;
        for (const auto& p : cartesian) {
            if (p.first == a && p.second == a) {
                reflexivePairs.push_back(p);
                found = true;
                break;
            }
        }
    }
    
    long long reflexiveCount = 0;
    if (reflexivePairs.size() == set1.size()) {
        // Reflexive relations must include all reflexive pairs
        // The remaining pairs can be chosen freely
        reflexiveCount = pow(2, cartesian.size() - reflexivePairs.size());
    }
    cout << "2. Reflexive Relations: " << reflexiveCount << endl;
    
    // Count symmetric relations
    // Count pairs and their symmetric counterparts
    int symmetricPairCount = 0;
    int selfPairs = 0;
    
    for (const auto& p : cartesian) {
        if (p.first == p.second) {
            selfPairs++;
        } else {
            // Check if symmetric pair exists
            bool hasSymmetric = false;
            for (const auto& q : cartesian) {
                if (q.first == p.second && q.second == p.first) {
                    hasSymmetric = true;
                    break;
                }
            }
            if (hasSymmetric && p.first < p.second) {
                symmetricPairCount++;
            }
        }
    }
    
    long long symmetricCount = pow(2, selfPairs) * pow(3, symmetricPairCount);
    cout << "3. Symmetric Relations: " << symmetricCount << endl;
    
    // Count antisymmetric relations
    long long antisymmetricCount = pow(2, selfPairs) * pow(2, symmetricPairCount);
    cout << "4. Anti-Symmetric Relations: " << antisymmetricCount << endl;
    
    // Both reflexive and symmetric
    long long reflexiveSymmetricCount = 0;
    if (reflexivePairs.size() == set1.size()) {
        reflexiveSymmetricCount = pow(3, symmetricPairCount);
    }
    cout << "5. Both Reflexive and Symmetric Relations: " << reflexiveSymmetricCount << endl;
    
    // Both symmetric and antisymmetric
    long long symmetricAntisymmetricCount = pow(2, selfPairs);
    cout << "6. Both Symmetric and Anti-symmetric Relations: " << symmetricAntisymmetricCount << endl;
    
    return 0;
}