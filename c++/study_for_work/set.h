#include<bits/stdc++.h>
using namespace std;

namespace bit{
    template<class K>
    struct BSTNode
    {
        K _key;
        BSTNode<K>* _left;
        BSTNode<K>* _right;

        BSTNode(const K& key)
            :_key(key)
            ,_left(nullptr)
            ,_right(nullptr)
        {}
    };

    template<class T>
    class set{
        typedef BSTNode<T> Node;
        Node* _root;

    public:
        set()
            :_root(nullptr)
        {}

        bool Insert(const T& key)
        {
            if(_root==nullptr)
            {
                _root=new Node(key);
                return true;
            }

            Node* parent=nullptr;
            Node* cur=_root;

            while(cur)
            {
                if(cur->_key<key)
                {
                    parent=cur;
                    cur=cur->_right;
                }
                else if(cur->_key>key)
                {
                    parent=cur;
                    cur=cur->_left;
                }
                else
                {
                    return false;
                }
            }

            cur=new Node(key);

            if(parent->_key<key)
                parent->_right=cur;
            else
                parent->_left=cur;

            return true;
        }

        bool InsertR(const T& key)
        {
            return _Insert(_root,key);
        }

        bool find(const T& key)
        {
            Node* cur=_root;

            while(cur)
            {
                if(cur->_key<key)
                    cur=cur->_right;
                else if(cur->_key>key)
                    cur=cur->_left;
                else
                    return true;
            }

            return false;
        }

        bool eraser(const T& key)
        {
            Node* cur=_root;
            Node* parent=nullptr;

            while(cur)
            {
                if(cur->_key<key)
                {
                    parent=cur;
                    cur=cur->_right;
                }
                else if(cur->_key>key)
                {
                    parent=cur;
                    cur=cur->_left;
                }
                else
                {
                    if(!cur->_left)
                    {
                        if(cur!=_root)
                        {
                            if(cur==parent->_left)
                                parent->_left=cur->_right;
                            else
                                parent->_right=cur->_right;
                        }
                        else
                        {
                            _root=cur->_right;
                        }

                        delete cur;
                    }
                    else if(!cur->_right)
                    {
                        if(cur!=_root)
                        {
                            if(cur==parent->_left)
                                parent->_left=cur->_left;
                            else
                                parent->_right=cur->_left;
                        }
                        else
                        {
                            _root=cur->_left;
                        }

                        delete cur;
                    }
                    else
                    {
                        // 左右都不为空
                        Node* minRightParent=cur;
                        Node* minRight=cur->_right;

                        while(minRight->_left)
                        {
                            minRightParent=minRight;
                            minRight=minRight->_left;
                        }

                        swap(minRight->_key,cur->_key);
                        
                        if(minRightParent->_left==minRight)
                            minRightParent->_left=minRight->_right;
                        else
                            minRightParent->_right=minRight->_right;

                        delete minRight;
                    }

                    return true;
                }
            }

            return false;
        }

        void InOrder()
        {
            _InOrder(_root);
            cout<<'\n';
        }

    private:
        bool _Insert(Node*& root,const T& x)
        {
            if(root==nullptr)
            {
                root=new Node(x);
                return true;
            }

            if(root->_key<x)
                return _Insert(root->_right,x);
            else if(root->_key>x)
                return _Insert(root->_left,x);
            else
                return false;
        }

        void _InOrder(Node* root)
        {
            if(root==nullptr)
                return;

            _InOrder(root->_left);
            cout<<root->_key<<" ";
            _InOrder(root->_right);
        }
    };
}