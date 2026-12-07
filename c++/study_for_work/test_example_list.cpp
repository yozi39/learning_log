#define _CRT_SECURE_NO_WARNINGS 1

#include<iostream>
#include<algorithm>
#include<vector>
#include<list>
using namespace std;

void test_list1()
{
	list<int> lt1;
	list<int> lt2(10, 1);
	vector<int> v1 = { 1,2,3,4,5,6};
	list<int> lt3(v1.begin(), v1.end());
	list<int> lt4 = { 1,2,3,4,5,6,1,1,1,1};

	int a[] = { 1,20,3,40 };
	list<int> lt5(a, a+4);
	sort(a, a + 4);

	// 1、封装，通用的相似的遍历容器的方式，并且封装屏蔽容器结构的差异，和底层实现细节
	// 2、通用/复用，实现算法时用迭代器函数模板方式实现，跟底层容器结构解耦
	list<int>::iterator it4 = lt4.begin();
	while (it4 != lt4.end())
	{
		cout << *it4 << " ";
		++it4;
	}
	cout << endl;

	for (auto e : lt4)
	{
		cout << e << " ";
	}
	cout << endl;

	sort(a, a + 4);
	sort(v1.begin(), v1.end());
	// 不能用，要求是随时迭代器
	//sort(lt3.begin(), lt3.end());

	reverse(lt3.begin(), lt3.end());
	reverse(v1.begin(), v1.end());
}

void test_list2()
{
	list<int> lt2(10, 1);
	lt2.push_back(10);
	lt2.push_front(10);
	for (auto e : lt2)
	{
		cout << e << " ";
	}
	cout << endl;

	lt2.resize(20, 2);
	for (auto e : lt2)
	{
		cout << e << " ";
	}
	cout << endl;

	lt2.resize(5);
	for (auto e : lt2)
	{
		cout << e << " ";
	}
	cout << endl;
}

void test_list3()
{
	std::list<double> first, second;

	first.push_back(3.1);
	first.push_back(2.2);
	first.push_back(2.9);

	second.push_back(3.7);
	second.push_back(7.1);
	second.push_back(1.4);

	first.sort();
	second.sort();

	first.merge(second);

	std::list<double> lt1 = { 1,2,3,4,5,6,2,3,2 };
	lt1.remove(2);
	for (auto e : lt1)
	{
		cout << e << " ";
	}
	cout << endl;

	// 
	std::list<double> lt2 = { 1,2,3,4,5,6};
	for (auto e : lt2)
	{
		cout << e << " ";
	}
	cout << endl;
	// 把5转移到头部位置
	auto it = find(lt2.begin(), lt2.end(), 5);
	lt2.splice(lt2.begin(), lt2, it);
	for (auto e : lt2)
	{
		cout << e << " ";
	}
	cout << endl;
}

void test_op1()
{
	srand(time(0));
	const int N = 100000;

	list<int> lt1;
	vector<int> v;

	for (int i = 0; i < N; ++i)
	{
		auto e = rand() + i;
		lt1.push_back(e);
		v.push_back(e);
	}

	int begin1 = clock();
	// 排序
	sort(v.begin(), v.end());
	int end1 = clock();

	int begin2 = clock();
	lt1.sort();
	int end2 = clock();

	printf("vector sort:%d\n", end1 - begin1);
	printf("list sort:%d\n", end2 - begin2);
}

void test_op2()
{
	srand(time(0));
	const int N = 1000000;

	list<int> lt1;
	list<int> lt2;

	for (int i = 0; i < N; ++i)
	{
		auto e = rand() + i;
		lt1.push_back(e);
		lt2.push_back(e);
	}

	int begin1 = clock();
	// 拷贝vector
	vector<int> v(lt2.begin(), lt2.end());
	// 排序
	sort(v.begin(), v.end());

	// 拷贝回lt2
	lt2.assign(v.begin(), v.end());

	int end1 = clock();

	int begin2 = clock();
	lt1.sort();
	int end2 = clock();

	printf("list copy vector sort copy list sort:%d\n", end1 - begin1);
	printf("list sort:%d\n", end2 - begin2);
}

#include"list.h"

namespace bit
{
	void test_list1()
	{
		bit::list<int> lt;
		lt.push_back(1);
		lt.push_back(2);
		lt.push_back(3);
		lt.push_back(4);

		list<int>::iterator it = lt.begin();
		while (it != lt.end())
		{
			cout << *it << " ";
			++it;
		}
		cout << endl;
	}
}

int main()
{
	bit::test_list1();

	test_op2();

	return 0;
}