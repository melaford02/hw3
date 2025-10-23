//pasted from vscode to run tests

#ifndef STACK_H
#define STACK_H

#include <vector>
#include <stdexcept>

using namespace std;

// Use inheritance from std::vector (choose public/private) as appropriate
template <typename T>
class Stack : private vector<T>
{
public:
    Stack() {}
    ~Stack() {}

    bool empty() const{
        return vector<T>::empty();
    }

    size_t size() const{
        return vector<T>::size();
    }

    void push(const T& item){
        vector<T>::push_back(item);
    }

    void pop(){
        if(empty()){
            throw underflow_error("stack is empty");
        } // throws std::underflow_error if empty
        vector<T>::pop_back();
    }

    const T& top() const{
        if(empty()){
            throw underflow_error("stack is empty");
        }
        return vector<T>::back();
    } // throws std::underflow_error if empty
    // Add other members only if necessary
};

#endif