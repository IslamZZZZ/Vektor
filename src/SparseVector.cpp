#include "SparseVector.hpp"

#include <stdexcept>
#include <vector>

using namespace std;

SparseVector::SparseVector(const int size) : size_(size), head_(nullptr) {}


void SparseVector::set(const int index, const int value) {
    if(index <= 0 || index >= size_) throw out_of_range("index out of range");
    if(value == 0) { remove(index); return; }
    Node** cur = &head_;
    while(*cur && (*cur)->index < index) cur = &((*cur)->next);


    if(*cur && (*cur)->index == index) {
        (*cur)->value = value;
        return;
    }

    if(value == 0) return;

    Node* neu = new Node{index, value, *cur};
    *cur = neu;
}

int SparseVector::get(const int index) const {
    if(index <= 0 || index >= size_) throw out_of_range("index out of range");
    Node* cur = head_;
    while(cur && cur->index < index) cur = cur->next;
    if(cur && cur->index == index) return cur->value;
    return 0;
}

vector<pair<int, int>> SparseVector::getAll() const {
    Node* cur = head_;
    auto result = vector<pair<int, int>>();
    while(cur) {
        result.emplace_back(cur->index, cur->value);
        cur = cur->next;
    }
    return result;
}

int SparseVector::size() const {return size_;}

void SparseVector::clean() {
    while(head_) {
        Node* del = head_;
        head_ = head_->next;
        delete del;
    }
}

void SparseVector::remove(int index) {
    Node** cur = &head_;
    while(*cur && (*cur)->index < index) cur = &((*cur)->next);
    if(*cur && (*cur)->index == index) {
        Node* del = *cur;
        *cur = (*cur)->next;
        delete del;
    }
    return;
}

SparseVector::~SparseVector() { clean(); }

SparseVector::SparseVector(const SparseVector& other) : head_(nullptr), size_(other.size_) {
    Node* cur = other.head_;
    Node** neuCur = &(this->head_);
    while(cur) {
        *neuCur = new Node{cur->index, cur->value, nullptr};
        neuCur = &((*neuCur)->next);
        cur = cur->next;
    }
}

SparseVector& SparseVector::operator=(const SparseVector& other) {
    if(this == &other) return *this;

    clean();

    this->size_ = other.size_;
    Node* cur = other.head_;
    Node** neuCur = &(this->head_);
    while(cur) {
        *neuCur = new Node{cur->index, cur->value, nullptr};
        neuCur = &((*neuCur)->next);
        cur = cur->next;
    }
    return *this;
}

bool SparseVector::operator==(const SparseVector& other) {
    if(this->size_ != other.size_) return false;
    Node* curEin = this->head_;
    Node* curZwei = other.head_;
    while(curEin && curZwei) {
        if(curEin->index != curZwei->index || curEin->value != curZwei->value) return false;
        curEin = curEin->next;
        curZwei = curZwei->next;
    }
    return curEin == nullptr && curZwei == nullptr;
}

bool SparseVector::operator!=(const SparseVector& other) { return !(*this == other); }

SparseVector SparseVector::operator+(const SparseVector& other) const {
    if (size_ != other.size_) throw std::invalid_argument("different sizes");
    SparseVector Result = *this;
    Node* cur = other.head_;
    while(cur) {
        int sum = Result.get(cur->index) + cur->value;
        Result.set(cur->index, sum);
        cur = cur->next;
    }
    return Result;
}

SparseVector SparseVector::operator+=(const SparseVector& other) {
    *this = *this + other;
    return *this;
}

SparseVector SparseVector::operator-(const SparseVector& other) const {
    SparseVector Rev = other;
    Node** cur = &Rev.head_;
    while(*cur) {
        (*cur)->value = (*cur)->value * (-1);
        cur = &((*cur)->next);
    }
    return *this+Rev;
}

SparseVector SparseVector::operator-=(const SparseVector& other) {
    *this = *this - other;
    return *this;
}