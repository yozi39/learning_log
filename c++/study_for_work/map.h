#include<bits/stdc++.h>
using namespace std;

namespace bit{

    // TODO【set→map 1】
    // Node 现在只有 K。
    // map 的一个节点需要同时保存 key 和 value，
    // 所以这里模板参数要多一个 V。
    template<class K,class V>
    struct BSTNode
    {
        K _key;
        V _value;
        // TODO【set→map 2】
        // 这里要增加一个 value 成员。

        // TODO【set→map 3】
        // Node 模板如果变成两个参数，
        // 左右孩子的类型也要跟着改。
        BSTNode<K,V>* _left;
        BSTNode<K,V>* _right;


        // TODO【set→map 4】
        // 构造函数除了 key，还需要接收 value，
        // 初始化列表也要初始化 value。
        BSTNode(const K& key,const V& value)
            :_key(key),
            _value(value)
            ,_left(nullptr)
            ,_right(nullptr)
        {}
    };


    // TODO【set→map 5】
    // 类模板也不能只有 T。
    // map<K,V> 需要两个模板参数。
    template<class T,class V>
    class map{ // TODO【set→map 6】类名 set -> map

        // TODO【set→map 7】
        // Node 类型也要使用 key + value 两个类型。
        typedef BSTNode<T,V> Node;

        Node* _root;

    public:
        map() // TODO【set→map 8】构造函数名字也要跟类名一起改
            :_root(nullptr)
        {}


        // TODO【set→map 9】
        // map 插入的不只是 key，
        // 应该同时传入 key 和 value。
        bool Insert(const T& key,const V& value)
        {
            if(_root==nullptr)
            {
                // TODO【set→map 10】
                // new Node 时也要把 value 传进去。
                _root=new Node(key,value);
                return true;
            }

            Node* parent=nullptr;
            Node* cur=_root;

            while(cur)
            {
                // 这一整段 BST 查找插入位置的逻辑不用变
                // 因为 map 仍然是按照 key 排序。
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

            // TODO【set→map 11】
            // 这里 new Node 同样要把 value 传进去。
            cur=new Node(key,value);

            if(parent->_key<key)
                parent->_right=cur;
            else
                parent->_left=cur;

            return true;
        }


        // TODO【set→map 12】
        // 递归插入也要增加 value 参数，
        // 并且把 value 一路传给 _Insert。
        bool InsertR(const T& key,const V& value)
        {
            return _Insert(_root,key,value);
        }


        // TODO【set→map 13】
        // 这里有两种选择：
        //
        // A. 继续返回 bool：只判断 key 在不在。
        //
        // B. 按你老师课件的 map 写法：
        //    返回 Node*，找到以后才能访问对应 value。
        //
        // 老师课件用的是 B。
        Node* find(const T& key)
        {
            Node* cur=_root;

            while(cur)
            {
                if(cur->_key<key)
                    cur=cur->_right;
                else if(cur->_key>key)
                    cur=cur->_left;
                else
                    return cur; // TODO【set→map 14】如果改 Node*，这里也要改
            }

            return nullptr; // TODO【set→map 15】如果改 Node*，这里也要改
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
                    // 单孩子/无孩子这些接线逻辑完全不用因为 map 改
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
                        Node* minRightParent=cur;
                        Node* minRight=cur->_right;

                        while(minRight->_left)
                        {
                            minRightParent=minRight;
                            minRight=minRight->_left;
                        }

                        swap(minRight->_key,cur->_key);

                        // TODO【set→map 16】【重点】
                        // set 只有 key，所以交换 key 就够了。
                        //
                        // map 的 key 和 value 是一对映射关系。
                        // 这里如果只交换 key，会导致 key-value 配错。
                        //
                        // 所以你还要处理 value。
                        swap(minRight->_value,cur->_value);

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

        // TODO【set→map 17】
        // _Insert 也要接收 value。
        bool _Insert(Node*& root,const T& x,const V& value)
        {
            if(root==nullptr)
            {
                // TODO【set→map 18】
                // 创建 Node 时要同时传 key 和 value。
                root=new Node(x,value);
                return true;
            }

            // TODO【set→map 19】
            // 递归调用的时候 value 也不能丢，
            // 要继续往下一层传。
            if(root->_key<x)
                return _Insert(root->_right,x,value);
            else if(root->_key>x)
                return _Insert(root->_left,x,value);
            else
                return false;
        }


        void _InOrder(Node* root)
        {
            if(root==nullptr)
                return;

            _InOrder(root->_left);

            cout<<root->_key<<":"<<root->_value;
            // TODO【set→map 20】
            // map 调试时最好把 value 也一起输出，
            // 例如 key:value，
            // 否则你很难发现映射关系有没有错。

            _InOrder(root->_right);
        }
    };
}