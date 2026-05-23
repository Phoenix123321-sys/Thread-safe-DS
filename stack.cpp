#include <cstdint>
#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <optional>
template<typename T>
class ThreadSafeStack{
private:
    struct Node{
        T data;
        Node* next;
        Node(T const& v) : data(v), next(nullptr) {}
    };
    Node* head;
    mutable std::mutex m;
public:
    ThreadSafeStack() : head(nullptr) {}
    ~ThreadSafeStack(){
        while(head){
            Node* const old = head;
            head = head->next;
            delete old;
        }
    }
    ThreadSafeStack(const ThreadSafeStack&) = delete;
    ThreadSafeStack& operator=(const ThreadSafeStack&) = delete;
    void push(T const& val){
        std::lock_guard<std::mutex> lock(this->m);
        Node* const newNode = new Node(val);
        newNode->next = this->head;
        this->head = newNode;
    }
    std::optional<T> pop(){
        std::lock_guard<std::mutex> lock(this->m);
        if(this->head == nullptr) return std::nullopt;
        Node* const old = this->head;
        this->head = old->next;
        std::optional<T> res(old->data);
        delete old;
        return res;
    }
    bool empty() const{
        std::lock_guard<std::mutex> lock(this->m);
        return this->head == nullptr;
    }
};