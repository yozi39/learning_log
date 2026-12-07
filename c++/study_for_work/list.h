#pragma once

namespace bit
{
    template<class T>
    struct list_node{
        T _data;
        list_node<T>* _next;
        list_node<T>* _prev;

        list_node(const T& x=T()):
            _data(x),
            _next(nullptr),
            _prev(nullptr)
        {}
    };

    template<class T>
    struct __list_iterator{
        typedef list_node<T> Node;
        Node* _node;

        __list_iterator(Node* node):
        _node(node)
        {}

        T& operator*(){
            return _node->_data;
        }

        __list_iterator<T>& operator++(){
            _node = _node->_next;
            return *this;
        }

        bool operator!=(const __list_iterator& other){
            return _node != other._node;
        }
    };

    template<class T>
    class list{
        typedef list_node<T> Node;
        // typedef __list_iterator<T> iterator;
    private:
        Node* _head;

    public:
        typedef __list_iterator<T> iterator;

        list(){
            _head = new Node;
            _head->_next = _head;
            _head->_prev = _head;
        }

        void push_back(const T& x){
            Node* newcode = new Node(x);
            Node* tail = _head->_prev;

            tail->_next = newcode;
            newcode->_prev = tail;
            newcode->_next = _head;
            _head->_prev = newcode;
        }

        iterator begin(){
            return iterator(_head->_next);
        }

        iterator end(){
            return iterator(_head);
        }
    };
}