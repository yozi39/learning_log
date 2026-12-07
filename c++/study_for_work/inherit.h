// #include<bits/stdc++.h>
// using namespace std;

// ==================== 继承 ====================

// 继承:
// 把多个类重复的成员提取到父类
// 子类继承父类后可以复用父类成员

// 父类 = 基类
// 子类 = 派生类


// //----------------基本写法----------------

// class Person{
// public:
//     void func(){}
// protected:
//     int _age;
// };

// class Student : public Person{
// public:
//     void study(){}
// };


// //----------------三种继承方式----------------

// class A : public B{};
// class A : protected B{};
// class A : private B{};

// //实际基本都用public继承

// //基类private:
// //被继承了,但是子类不能直接访问

// //想让外面不能访问,但是子类可以访问:
// //用protected


// //继承以后权限:
// //public继承:
// //public -> public
// //protected -> protected

// //protected继承:
// //public -> protected
// //protected -> protected

// //private继承:
// //public -> private
// //protected -> private

// //private成员无论什么继承方式都不能在子类直接访问

// //class默认private继承
// //struct默认public继承



// //----------------继承模板类----------------

// template<class T>
// class Base{
// public:
//     void func(){}
// };

// template<class T>
// class Derive : public Base<T>{
// public:
//     void test(){
//         //模板继承时最好显式指定父类
//         Base<T>::func();

//         //也可以
//         //this->func();
//     }
// };


// //----------------父类和子类转换----------------

// //public继承下:

// Student s;

// //子类 -> 父类 可以
// Person* p = &s;
// Person& r = s;

// //子类对象 -> 父类对象
// //只留下父类那部分
// //叫切片/切割
// Person p2 = s;

// //父类 -> 子类 不能直接转
// //Person p;
// //Student s = p; //error



// //----------------继承中的作用域----------------

// //父类和子类有各自的作用域

// class Base{
// public:
//     void func(){}
//     int _a;
// };

// class Derive : public Base{
// public:
//     void func(int x){}
//     int _a;
// };

// //子类和父类同名成员会隐藏父类成员

// //注意:
// //函数只要名字一样就构成隐藏
// //参数不同也不是重载

// //想访问父类:
// Base::func();
// Base::_a;

// //实际继承体系尽量不要写同名成员



// //----------------子类默认成员函数----------------

// class Person{
// public:
//     Person(){}
//     Person(const Person& p){}
//     Person& operator=(const Person& p){
//         return *this;
//     }
//     ~Person(){}
// };

// class Student : public Person{
// public:

//     //构造:
//     //先构造父类,再构造子类
//     Student()
//         :Person()
//     {}

//     //拷贝构造:
//     //父类部分调用父类拷贝构造
//     Student(const Student& s)
//         :Person(s)
//     {}

//     //operator=
//     //父类部分也要赋值
//     Student& operator=(const Student& s){
//         if(this != &s){
//             Person::operator=(s);
//         }

//         return *this;
//     }

//     //析构:
//     //先析构子类,再自动析构父类
//     ~Student(){}
// };


// /*
// 构造顺序:
// 父类 -> 子类

// 析构顺序:
// 子类 -> 父类
// */


// //----------------不能被继承的类----------------

// //C++11:
// class A final{
// };

// //class B : public A{}; //error


// //以前也可以把父类构造函数设private
// //这样子类无法调用父类构造函数



// //----------------继承和友元----------------

// //友元关系不能继承

// //A的friend
// //不会自动变成A子类的friend



// //----------------继承和static----------------

// class Base{
// public:
//     static int _count;
// };

// class Derive : public Base{
// };

// //整个继承体系共用同一个static成员
// //不是父类一份,子类再一份



// //==================== 多继承 ====================

// //单继承:
// //一个子类只有一个直接父类

// class B : public A{};


// //多继承:
// //一个子类有多个直接父类

// class C : public A, public B{
// };


// //----------------菱形继承----------------

// class Person{};

// class Student : public Person{};
// class Teacher : public Person{};

// class Assistant
//     : public Student
//     , public Teacher
// {};

// /*
//         Person
//        /      \
//    Student   Teacher
//        \      /
//        Assistant

// 问题:
// Assistant中有两份Person

// 1.数据冗余
// 2.访问二义性
// */


// //可以指定作用域解决二义性
// //但是解决不了数据冗余

// //a.Student::_name
// //a.Teacher::_name



// //----------------虚继承----------------

// //解决菱形继承的数据冗余和二义性

// class Student : virtual public Person{
// };

// class Teacher : virtual public Person{
// };

// class Assistant
//     : public Student
//     , public Teacher
// {
// };

// //此时Assistant中只有一份Person


// //虚基类的构造:
// //由最终的派生类负责初始化

// /*
// Assistant(...)
//     :Person(...)
//     ,Student(...)
//     ,Teacher(...)
// {}
// */


// //虚继承底层比较复杂
// //实际尽量不要设计菱形继承



// //----------------多继承指针----------------

// //多继承时:

// Derived* pd;
// Base1* p1 = pd;
// Base2* p2 = pd;

// //转换到不同父类时
// //指针地址可能发生偏移

// //因为不同父类部分在对象中的位置不同



// //==================== 继承和组合 ====================

// //继承:
// //is-a

// //Student is a Person
// class Student : public Person{
// };


// //组合:
// //has-a

// //Car has a Tire
// class Car{
//     Tire _tire;
// };


// //继承:
// //父子类耦合更强
// //父类改变可能影响子类

// //组合:
// //耦合更低
// //封装更好

// //能用组合的时候一般优先组合
// //真正满足is-a关系时再使用继承
// //多态必须依赖继承



// /*
// ==================== 最后速记 ====================

// 1.继承 = 类层次的代码复用

// 2.public继承最常用

// 3.private父类成员:
//   子类对象里有
//   但是子类不能直接访问

// 4.protected:
//   外面不能访问
//   子类可以访问

// 5.子类 -> 父类 可以
//   父类 -> 子类 不可以直接转

// 6.子类对象赋给父类对象:
//   切片

// 7.父子类同名:
//   隐藏
//   函数名一样就隐藏

// 8.构造:
//   父 -> 子

// 9.析构:
//   子 -> 父

// 10.operator=:
//    子类要记得调用父类operator=

// 11.friend不继承

// 12.static整个继承体系只有一份

// 13.菱形继承:
//    数据冗余 + 二义性

// 14.virtual虚继承:
//    解决菱形继承问题

// 15.继承 = is-a
//    组合 = has-a

// 16.能组合优先组合
// */