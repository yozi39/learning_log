#include<bits/stdc++.h>
using namespace std;


//----------------非类型模板参数----------------

//模板参数不一定是类型,也可以是常量
template<class T,size_t N>
class Array{
    T a[N];
};

//Array<int,10> a;
//T是类型参数,N是非类型模板参数



//----------------模板特化----------------

//主模板
template<class T>
class first{};

template<class T,class TT>
class second{};


//偏特化
//进一步限制模板参数

//T必须是指针
template<class T>
class first<T*>{};

//第二个参数固定为int
template<class T>
class second<T,int>{};


//全特化
//模板参数全部确定

template<>
class first<int>{};

template<>
class second<int,int>{};

//ps:当在有全特化的时候优先调用全特化的版本而不是去展开一个模板

//----------------函数模板特化----------------

//普通函数模板
template<class T>
bool Less(T a,T b){
    return a<b;
}

//特殊类型单独处理
template<>
bool Less<int*>(int* a,int* b){
    return *a<*b;
}

//函数模板特殊情况也可以直接用函数重载



//----------------模板声明----------------

//类模板声明
template<class T>
class A;

template<class T,class TT>
class B;


//函数模板声明
template<class T>
T Add(const T& a,const T& b);



//----------------模板分离编译----------------

//普通函数一般可以:
//.h里面声明
//.cpp里面定义

//模板不太一样
//编译器实例化模板时需要看到模板的定义

//所以模板一般:
//声明 + 定义一起放在.h或者.hpp里面



//----------------总结----------------

/*
模板进阶:

1.非类型模板参数
template<class T,size_t N>

2.模板特化

全特化:
template<>
class A<int>{};

偏特化:
template<class T>
class A<T*>{};

3.模板声明
template<class T>
class A;

4.模板分离编译
模板一般声明和定义一起放.h/.hpp
*/