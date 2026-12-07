#ifdef _WIN32
#include<windows.h>
#endif
#include<cstddef>
#include<iostream>
#include<stdexcept>
#include<new>

template<class T>
class MiniVector {
private:
    T* a;
    std::size_t len;
    std::size_t cap;
    void expand()
    {
        std::size_t cur=0;
        std::size_t newCap = cap * 2;
        T* newA = static_cast<T*>(::operator new(sizeof(T)*newCap));
        try{
            for(std::size_t i=0;i<len;i++){
                new(newA+i) T(a[i]);
                cur++;
            }
        } catch (...){
            for(std::size_t i=0;i<cur;i++){
                newA[i].~T();
            }
            ::operator delete(newA);
            throw;
        }
        clear();
        ::operator delete(a);

        a=newA;
        len=cur;
        cap=newCap;
    }
public:
    MiniVector()
        : a(nullptr), len(0), cap(4)
    {
        a=static_cast<T*>(::operator new(sizeof(T)*cap));
    }

    MiniVector(const MiniVector& other)
        : a(nullptr), len(0), cap(other.cap)
    {
        a=static_cast<T*>(::operator new(sizeof(T)*cap));

        try{
            for(std::size_t i=0;i<other.len;i++){
                new(a+i) T(other.a[i]);
                len++;
            }
        }
        catch(...){
            while(len>0){
                len--;
                a[len].~T();
            }

            ::operator delete(a);
            throw;
        }
    }

    ~MiniVector()
    {
        clear();

        ::operator delete(a);
    }

    void clear(){
        for(std::size_t i=0;i<len;i++){
            a[i].~T();
        }
        len=0;
    }

    std::size_t size() const
    {
        return len;
    }

    std::size_t capacity() const
    {
        return cap;
    }

    bool empty() const
    {
        return len == 0;
    }

    void push_back(const T& x)
    {
        if(len==cap){
            expand();
        }

        new(a+len) T(x);
        len++;
    }

    void pop(){
        if(len==0){
            throw std::out_of_range("pop on empty vector");
        }

        a[len-1].~T();
        len--;
    }

    T& operator[](std::size_t pos)
    {
        return a[pos];
    }

    MiniVector& operator=(const MiniVector& other)
    {
        if(this == &other){
            return *this;
        }

        std::size_t cur=0;
        T* NewA = static_cast<T*>(::operator new(sizeof(T)*other.cap));

        try{
            for(std::size_t i=0;i<other.len;i++){
                new(NewA+i) T(other.a[i]);
                cur++;
            }
        }
        catch(...){
            for(std::size_t i=0;i<cur;i++){
                NewA[i].~T();
            }
            ::operator delete(NewA);
            throw;
        }

        clear();
        ::operator delete(a);

        a=NewA;
        len=other.len;
        cap=other.cap;

        return *this;
    }

    const T& operator[](std::size_t pos) const
    {
        return a[pos];
    }

    void insert(std::size_t pos, const T& x)
    {
        if(pos > len){
            throw std::out_of_range("insert position out of range");
        }

        if(len == cap){
            expand();
        }

        if(pos==len){
            new(a+len) T(x);
            len++;
            return;
        }

        new(a+len) T(a[len-1]);
        
        for(std::size_t i=len-1;i>pos;i--){
            a[i]=a[i-1];
        }

        a[pos]=x;

        len++;
    }

    void erase(std::size_t pos)
    {
        if(pos >= len){
            throw std::out_of_range("eraser position out of range");
        }
        
        for(std::size_t i=pos;i+1<len;i++){
            a[i]=a[i+1];
        }

        len--;
        a[len].~T();
    }

};

struct Trace {
    Trace()
    {
        std::cout << "构造\n";
    }

    Trace(const Trace&)
    {
        std::cout << "复制\n";
    }

    Trace& operator=(const Trace&)
    {
        std::cout << "=复制\n";
        return *this;
    }

    ~Trace()
    {
        std::cout << "析构\n";
    }
};

namespace text
{
    void printFirst(const MiniVector<int>& v)
    {
        std::cout << v[0] << '\n';
    }

    void showAll(const MiniVector<int>& v){
        for(std::size_t i=0;i<v.size();i++){
            std::cout<<v[i]<<' ';
        }
        std::cout<<'\n';
    }
} // namespace text

int main()
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    auto check=[](bool ok,const char* name){
        std::cout<<(ok ? "[PASS] " : "[FAIL] ")<<name<<'\n';
    };

    std::cout<<"========== 基础操作 ==========\n";

    MiniVector<int> v;

    for(int i=1;i<=5;i++){
        v.push_back(i);
    }

    std::cout<<"push 1~5：";
    text::showAll(v);

    check(v.size()==5,"push_back 后 size == 5");
    check(v.capacity()==8,"第五次 push 触发 4 -> 8 扩容");
    check(v[0]==1 && v[4]==5,"扩容后数据没有丢失");

    std::cout<<"\n========== insert ==========\n";

    v.insert(0,0);
    std::cout<<"头部插入 0：";
    text::showAll(v);

    v.insert(3,99);
    std::cout<<"中间插入 99：";
    text::showAll(v);

    v.insert(v.size(),6);
    std::cout<<"尾部插入 6：";
    text::showAll(v);

    // 此时 size == cap == 8，再插入一次应触发扩容
    v.insert(v.size(),7);
    std::cout<<"满容量后插入 7：";
    text::showAll(v);

    check(v.size()==9,"insert 后 size 正确");
    check(v.capacity()==16,"insert 满容量时触发扩容");
    check(v[0]==0 && v[3]==99 && v[8]==7,
          "头部、中间、尾部插入结果正确");

    std::cout<<"\n========== erase ==========\n";

    v.erase(0);
    std::cout<<"删除头部 0：";
    text::showAll(v);

    v.erase(2);
    std::cout<<"删除中间 99：";
    text::showAll(v);

    v.erase(v.size()-1);
    std::cout<<"删除尾部 7：";
    text::showAll(v);

    check(v.size()==6,"erase 后 size 正确");
    check(v[0]==1 && v[5]==6,"erase 后顺序正确");

    std::cout<<"\n========== pop ==========\n";

    v.pop();
    std::cout<<"pop 后：";
    text::showAll(v);

    check(v.size()==5,"pop 后 size == 5");
    check(v[4]==5,"pop 删除最后一个元素");

    std::cout<<"\n========== 拷贝构造 ==========\n";

    MiniVector<int> v2(v);
    v2[0]=100;

    std::cout<<"原 v ：";
    text::showAll(v);

    std::cout<<"修改后的 v2：";
    text::showAll(v2);

    check(v[0]==1,"修改副本不会影响原对象");
    check(v2[0]==100,"拷贝构造副本可以独立修改");

    std::cout<<"\n========== 拷贝赋值 ==========\n";

    MiniVector<int> v3;
    v3.push_back(-1);
    v3.push_back(-2);

    v3=v;
    v3[1]=200;

    std::cout<<"原 v ：";
    text::showAll(v);

    std::cout<<"赋值后的 v3：";
    text::showAll(v3);

    check(v[1]==2,"赋值副本不影响原对象");
    check(v3[1]==200,"拷贝赋值结果可独立修改");

    v3=v3;
    check(v3.size()==5 && v3[1]==200,"自赋值保持数据不变");

    std::cout<<"\n========== clear 与复用 ==========\n";

    std::size_t oldCap=v.capacity();
    v.clear();

    check(v.size()==0,"clear 后 size == 0");
    check(v.empty(),"clear 后 empty == true");
    check(v.capacity()==oldCap,"clear 不改变 capacity");

    v.push_back(42);

    std::cout<<"clear 后重新 push：";
    text::showAll(v);

    check(v.size()==1 && v[0]==42,
          "clear 后原内存仍能继续使用");
    check(v.capacity()==oldCap,
          "重新 push 不需要重新分配");

    std::cout<<"\n========== 越界异常 ==========\n";

    MiniVector<int> empty;

    try{
        empty.pop();
        check(false,"空容器 pop 应抛异常");
    }
    catch(const std::out_of_range&){
        check(true,"空容器 pop 正确抛异常");
    }

    try{
        empty.erase(0);
        check(false,"空容器 erase 应抛异常");
    }
    catch(const std::out_of_range&){
        check(true,"空容器 erase 正确抛异常");
    }

    try{
        empty.insert(1,10);
        check(false,"非法位置 insert 应抛异常");
    }
    catch(const std::out_of_range&){
        check(true,"非法位置 insert 正确抛异常");
    }

    std::cout<<"\n========== Trace 生命周期 ==========\n";

    Trace x;

    {
        MiniVector<Trace> t;

        for(int i=0;i<5;i++){
            t.push_back(x);
        }

        std::cout<<"--- insert Trace ---\n";
        t.insert(2,x);

        std::cout<<"--- erase Trace ---\n";
        t.erase(1);

        std::cout<<"--- pop Trace ---\n";
        t.pop();

        std::cout<<"--- clear Trace ---\n";
        t.clear();

        check(t.size()==0,"Trace clear 后 size == 0");

        std::cout<<"--- clear 后重新 push Trace ---\n";
        t.push_back(x);

        check(t.size()==1,"Trace clear 后能够重新构造元素");

        std::cout<<"--- Trace 容器准备析构 ---\n";
    }

    std::cout<<"\n========== 测试完成 ==========\n";
}