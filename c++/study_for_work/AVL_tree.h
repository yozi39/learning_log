#include<bits/stdc++.h>
using namespace std;

namespace bit{
    template<class K,class V>
    struct AVL_node{
        pair<K,V> _kv;
        AVL_node* _left;
        AVL_node* _right;
        AVL_node* _parent;
        int _bf;
        
        AVL_node(const pair<K,V>& kv)
            :_kv(kv)
            ,_left(nullptr)
            ,_right(nullptr)
            ,_parent(nullptr)
            ,_bf(0){}
    };

    template<class K,class V>
    class AVLTree{
        typedef AVL_node<K,V> Node;
    public:
        bool insert(const pair<K,V>& kv){
            K key=kv.first;

            if(!_root){
                _root=new Node(kv);
                return true;
            }

            Node* cur=_root;
            Node* parent=nullptr;

            while(cur){
                if(cur->_kv.first<key){
                    parent=cur;
                    cur=cur->_right;
                }
                else if(cur->_kv.first>key){
                    parent=cur;
                    cur=cur->_left;
                }
                else{
                    return false;
                }
            }

            cur = new Node(kv);
            cur->_bf = 0;

            if(parent->_kv.first<key)
            {
                parent->_right = cur;
            }
            else
            {
                parent->_left = cur;
            }

            cur->_parent = parent;

            while(parent){
                if(cur==parent->_left){
                    parent->_bf--;
                } else {
                    parent->_bf++;
                }

                if(parent->_bf == 0){
                    break;
                } else if (parent->_bf == 1 || parent->_bf == -1){
                    cur = parent;
                    parent = parent->_parent;
                } else if (parent->_bf == 2 || parent->_bf == -2){
                    //旋转
                } else {
                    assert(false);
                }
            }

            return true;
        }

    private:
        Node* _root = nullptr;
    };
}