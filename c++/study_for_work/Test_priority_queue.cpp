#define _CRT_SECURE_NO_WARNINGS 1

#include<iostream>
#include<queue>
#include<algorithm>
using namespace std;

// 函数指针

//int main()
//{
//	// 类+模板+仿函数
//	// 默认是大的优先级高
//	//priority_queue<int> pq;
//	// 控制小的优先级高
//	priority_queue<int, vector<int>, greater<int>> pq;
//	pq.push(4);
//	pq.push(1);
//	pq.push(6);
//	pq.push(9);
//	pq.push(4);
//
//	while (!pq.empty())
//	{
//		cout << pq.top() << " ";
//		pq.pop();
//	}
//	cout << endl;
//
//	vector<int> v = { 3,2,6,1,7 };
//	// < 升序
//	//sort(v.begin(), v.end());
//
//	// > 降序 
//	//sort(v.begin(), v.end(), greater<int>());
//	//sort(v.rbegin(), v.rend());
//
//	for (auto& e : v)
//	{
//		cout << e << " ";
//	}
//	cout << endl;
//
//	return 0;
//}
//

#include"priority_queue.h"

//int main()
//{
//	vector<int> v = { 3,2,6,1,7 };
//	//bit::priority_queue<int> pq(v.begin(), v.end());
//
//	//bit::priority_queue<int, deque<int>> pq;
//	bit::priority_queue<int> pq;
//	pq.push(4);
//	pq.push(1);
//	pq.push(6);
//	pq.push(9);
//	pq.push(4);
//
//	while (!pq.empty())
//	{
//		cout << pq.top() << " ";
//		pq.pop();
//	}
//	cout << endl;
//
//	return 0;
//}

//bool lessFunc(int x, int y)
//{
//	return x < y;
//}


// < 升序
// > 降序
template<class T, class Compare>
void BubbleSort(T* a, int n, Compare com)
{
	int exchange = 0;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n - i - 1; j++)
		{
			//if (a[j + 1] > a[j])
			if(com(a[j + 1], a[j]))
			{
				exchange = 1;
				swap(a[j], a[j + 1]);
			}
		}
		if (exchange == 0)
		{
			break;
		}
	}
}

//int main()
//{
//	Less<int> lessFunc;
//	cout << lessFunc(1, 2) << endl;
//	cout << lessFunc.operator()(1, 2) << endl;
//
//	int a[] = { 1,2,3,2,5,7,1 };
//	BubbleSort(a, 7, Less<int>());
//	for (auto& e : a)
//	{
//		cout << e << " ";
//	}
//	cout << endl;
//
//	BubbleSort(a, 7, Greater<int>());
//	for (auto& e : a)
//	{
//		cout << e << " ";
//	}
//	cout << endl;
//
//	return 0;
//}

//int main()
//{
//	//bit::priority_queue<int> pq;
//	bit::priority_queue<int, vector<int>, Greater<int>> pq;
//	pq.push(4);
//	pq.push(1);
//	pq.push(6);
//	pq.push(9);
//	pq.push(4);
//
//	while (!pq.empty())
//	{
//		cout << pq.top() << " ";
//		pq.pop();
//	}
//	cout << endl;
//
//	return 0;
//}

class Date
{
public:
	Date(int year = 1900, int month = 1, int day = 1)
		: _year(year)
		, _month(month)
		, _day(day)
	{}

	bool operator<(const Date& d)const
	{
		return (_year < d._year) ||
			(_year == d._year && _month < d._month) ||
			(_year == d._year && _month == d._month && _day < d._day);
	}

	bool operator>(const Date& d)const
	{
		return (_year > d._year) ||
			(_year == d._year && _month > d._month) ||
			(_year == d._year && _month == d._month && _day > d._day);
	}

	friend ostream& operator<<(ostream& _cout, const Date& d);
private:
	int _year;
	int _month;
	int _day;
};

ostream& operator<<(ostream& _cout, const Date& d)
{
	_cout << d._year << "-" << d._month << "-" << d._day;
	return _cout;
}

struct PDateLess
{
	bool operator()(const Date* p1, const Date* p2)
	{
		return *p1 < *p2;
	}
};

// int main()
// {
// 	bit::priority_queue<Date, vector<Date>> q1;
// 	q1.push(Date(2018, 10, 29));
// 	q1.push(Date(2018, 10, 28));
// 	q1.push(Date(2018, 10, 30));

// 	while (!q1.empty())
// 	{
// 		cout << q1.top() << " ";
// 		q1.pop();
// 	}
// 	cout << endl;

// 	return 0;
// }

// int main()
// {
// 	bit::priority_queue<Date*, vector<Date*>, PDateLess> q1;
// 	q1.push(new Date(2018, 10, 29));
// 	q1.push(new Date(2018, 10, 28));
// 	q1.push(new Date(2018, 10, 30));

// 	while (!q1.empty())
// 	{
// 		cout << *q1.top() << " ";
// 		q1.pop();
// 	}
// 	cout << endl;

// 	return 0;
// }

struct OP1
{
	bool operator()(int x)
	{
		return x % 2 == 0;
	}
};

struct OP2
{
	int operator()(int x)
	{
		if (x % 2 == 0)
			return x * 2;
		else
			return x;
	}
};

// int main()
// {
// 	int a[] = { 1,2,3,2,5,7,1 };

// 	// 查找第一个偶数
// 	auto it = find_if(a, a + 7, OP1());
// 	cout << *it << endl;

// 	vector<int> v = { 1,2,3,4,5,6,7 };
// 	// 偶数值*2
// 	transform(v.begin(), v.end(), v.begin(), OP2());
// 	for (auto& e : v)
// 	{
// 		cout << e << " ";
// 	}
// 	cout << endl;

// 	return 0;
// }