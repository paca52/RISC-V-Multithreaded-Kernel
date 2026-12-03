//
// Created by os on 6/21/26.
//

#ifndef PROJECT_BASE_V1_1_SORTEDLIST_H
#define PROJECT_BASE_V1_1_SORTEDLIST_H



#include "List.hpp"

template<typename T>
struct LessThan {
    bool operator()(const T* a, const T* b) const {
        return *a < *b;
    }
};

template<typename T, typename Compare = LessThan<T>>
class SortedList : public List<T> {
public:
    SortedList() = default;

    SortedList(const SortedList &) = delete;
    SortedList &operator=(const SortedList &) = delete;

    void insert(T *element);

    // Preusmeravamo obične push metode na insert kako bismo očuvali sortiranost
    void push_front(T *element) { insert(element); }
    void push_back(T *element)  { insert(element); }
};

template<typename T, typename Compare>
void SortedList<T, Compare>::insert(T *element) {
    Compare comp; // Instanciramo komparator

    // 1. Slučaj: Lista je prazna ili element ide na sam početak
    // comp(element, data) vraća true ako element treba da ide PRE trenutnog head-a
    if (this->head == nullptr || comp(element, this->head->data)) {
        typename List<T>::Iterator *node = new typename List<T>::Iterator(element, this->head);
        this->head = node;
        if (this->tail == nullptr) {
            this->tail = this->head;
        }
        return;
    }

    // 2. Prolazak kroz listu: traženje odgovarajućeg mesta
    typename List<T>::Iterator *prev = this->head;
    typename List<T>::Iterator *curr = this->head->next;

    // Petlja ide sve dok ne nađemo mesto gde naš element treba da stane ispred 'curr'
    while (curr != nullptr && !comp(element, curr->data)) {
        prev = curr;
        curr = curr->next;
    }

    // 3. Ubacivanje novog čvora između 'prev' i 'curr'
    typename List<T>::Iterator *node = new typename List<T>::Iterator(element, curr);
    prev->next = node;

    // 4. Slučaj: Ako smo ubacili na sam kraj, ažuriramo tail
    if (curr == nullptr) {
        this->tail = node;
    }
}

#endif //PROJECT_BASE_V1_1_SORTEDLIST_H
