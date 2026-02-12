#pragma once

#include <vector>

using namespace std;


class SparseVector {
    public:
        explicit SparseVector(const int size);

        void set(const int index, const int value);
        int get(const int index) const;
        vector<pair<int, int>> getAll() const;
        int size() const;
        void clean();
        void remove(int index);
        ~SparseVector();
        SparseVector(const SparseVector& other);
        SparseVector& operator=(const SparseVector& other);
        bool operator==(const SparseVector& other);
        bool operator!=(const SparseVector& other);
        SparseVector operator+(const SparseVector& other) const;
        SparseVector operator+=(const SparseVector& other);
        SparseVector operator-(const SparseVector& other) const;
        SparseVector operator-=(const SparseVector& other);
    private:
        struct Node{
            int index;
            int value;
            Node* next;
        };


        Node* head_;
        int size_;
};