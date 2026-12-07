#pragma once
#include<vector>
#include<list>
#include<deque>
#include<deque>

namespace bit
{
	// 适配器/配接器
	// 容器适配器
	template<class T, class Container = std::deque<T>>
	class stack
	{
	public:
		void push(const T& x)
		{
            _con.push_back(x);
		}

		void pop()
		{
            _con.pop_back();
		}

		size_t size() const
		{
            return _con.size();
		}

		bool empty() const
		{
            return _con.empty();
		}

		const T& top() const
		{
            return _con.back();
		}   

		T& top()
		{
            return _con.front();
		}

	private:
        Container _con;
    };
}

//template<class T>
//class stack
//{
//public:
//	void push(const T& x)
//	{
//		_v.push_back(x);
//	}
//
//	void pop()
//	{
//		_v.pop_back();
//	}
//
//private:
//	vector<T> _v;
//};
