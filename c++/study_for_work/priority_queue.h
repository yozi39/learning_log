#pragma once

#include <vector>

namespace bit
{
    template<class T>
    class Less{
    public:
        bool operator()(const T& a,const T& b) const {
            return a<b;
        }
    };

    template<class T>
    class Greater{
    public:
        bool operator()(const T& a,const T& b) const {
            return a>b;
        }
    };

    template<class T,class Container = std::vector<T>,class Comp = Less<T>>
    class priority_queue{
    private:
        Container _con;

        void adjust_up(std::size_t p){
            size_t fa = (p-1)/2;
            Comp com;
            while (p>0)
            {
                if(com(_con[fa] , _con[p])){
                    std::swap(_con[p],_con[fa]);

                    p = fa;
                    fa = (p-1)/2;
                } else {
                    break;
                }
            }
        }

    void adjust_down(std::size_t parent){
        Comp com;

        std::size_t child=parent*2+1;

        while(child<_con.size()){
            if(child+1<_con.size() &&
            com(_con[child],_con[child+1])){
                child++;
            }

            if(com(_con[parent],_con[child])){
                std::swap(_con[parent],_con[child]);

                parent=child;
                child=parent*2+1;
            }
            else{
                break;
            }
        }
    }
    public:
        priority_queue() = default;

		template <class InputIterator>
		priority_queue(InputIterator first, InputIterator last)
			:_con(first, last)//走初始化列表来初始化内部的容器,这里默认是复制了一份vector用迭代器构造
		{
			// 向下调整建堆
			for (int i = (_con.size()-1-1)/2; i >= 0; i--)
			{
				adjust_down(i);
			}
		}

        void push(const T& x){
            _con.push_back(x);

            adjust_up(_con.size()-1);
        }

        void pop(){
            swap(_con[0], _con[_con.size() - 1]);//不要忘记swap之后最后再向下调整

            _con.pop_back();

            adjust_down(0);
        }

        const T& top(){
            return _con[0];
        }

        bool empty() const {
            return _con.empty();    
        }

        const std::size_t size() const {
            return _con.size();
        }
    };



}

