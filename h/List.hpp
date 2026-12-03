#ifndef LIST_HPP
#define LIST_HPP

#include "MemoryAllocator.hpp"
#include "PrintUtils.hpp"
using PrintUtils::print;

using size_t = decltype(sizeof(0));

template<typename T>

class List {
public:
    struct Iterator {
        Iterator *next = nullptr;
        T *data;

        Iterator(T *data, Iterator *next = nullptr) {
            this->data = data;
            this->next = next;
        }

        void *operator new(size_t size);

        void *operator new[](size_t size);

        void operator delete(void *chunk);

        void operator delete[](void *chunk);
    };

    void *operator new(size_t size);

    void operator delete(void *chunk);

    Iterator *head = nullptr;
    Iterator *tail = nullptr;

    List() = default;

    List(const List &) = delete; // delete copy constructor
    List &operator=(const List &) = delete; // delete copy assignment operator

    void push_front(T *element);

    void push_back(T *element);

    T *pop_front();

    T *pop_back();

    T *front() const;

    T *back() const;

    void print() const;
    bool empty() const;
    T *peek() const;
};

template<typename T>
T *List<T>::peek() const {
    if (this->head == nullptr) {
        return nullptr;
    }
    return this->head->data;
}
template<typename T>
void List<T>::print() const {
    ::print("[");
    for (Iterator *curr = head; curr != nullptr; curr = curr->next) {
        ::print((uint64) curr->data, 16);

        if (curr->next) ::print(", ");
    }
    ::print("]\n");
}

// override operator new for Node
template<typename T>
void *List<T>::Iterator::operator new(size_t size) {
    return MemoryAllocator::get().alloc(size);
}

//override operator new for Node
template<typename T>
void *List<T>::Iterator::operator new[](size_t size) {
    return MemoryAllocator::get().alloc(size);
}

//override operator delete for Node
template<typename T>
void List<T>::Iterator::operator delete(void *chunk) {
    MemoryAllocator::get().free(chunk);
}

//override operator delete for Node
template<typename T>
void List<T>::Iterator::operator delete[](void *chunk) {
    MemoryAllocator::get().free(chunk);
}

template<typename T>
void List<T>::push_front(T *element) {
    Iterator *node = new Iterator(element, this->head);
    this->head = node;
    if (this->tail == nullptr)
        this->tail = this->head;
}

template<typename T>
void List<T>::push_back(T *element) {
    Iterator *node = new Iterator(element);
    if (this->tail != nullptr) {
        this->tail->next = node;
        this->tail = node;
    } else
        this->tail = this->head = node;
}

template<typename T>
T *List<T>::pop_front() {
    if (this->head == nullptr)
        return nullptr;
    Iterator *node = this->head;
    this->head = this->head->next;
    if (this->head == nullptr)
        this->tail = nullptr;
    T *data = node->data;
    delete node;
    return data;
}

template<typename T>
T *List<T>::pop_back() {
    if (this->head == nullptr)
        return nullptr;
    Iterator *prev = nullptr;
    for (Iterator *curr = this->head; curr && curr != this->tail; curr = curr->next)
        prev = curr;
    Iterator *node = this->tail;
    if (prev != nullptr)
        prev->next = nullptr;
    else
        this->head = nullptr;
    this->tail = prev;
    T *data = node->data;
    delete node;
    return data;
}

template<typename T>
T *List<T>::front() const {
    if (this->head == nullptr)
        return nullptr;
    else
        return this->head->data;
}

template<typename T>
T *List<T>::back() const {
    if (this->tail == nullptr)
        return nullptr;
    else
        return this->tail->data;
}

template<typename T>
void *List<T>::operator new(size_t size) {
    return MemoryAllocator::get().alloc(size);
}

template<typename T>
void List<T>::operator delete(void *chunk) {
    MemoryAllocator::get().free(chunk);
}

template<typename T>
bool List<T>::empty() const {
    return this->head == nullptr;
}

#endif //LIST_HPP
