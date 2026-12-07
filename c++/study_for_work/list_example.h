#pragma once

namespace bit
{
	template<class T>
	struct list_node
	{
		T _data;
		list_node<T>* _next;
		list_node<T>* _prev;

		list_node(const T& x = T())
			:_data(x)
			,_next(nullptr)
			,_prev(nullptr)
		{}
	};

	template<class T,class Ref,class Ptr>
	struct __list_iterator
	{
		typedef list_node<T> Node;
		typedef __list_iterator<T,Ref,Ptr> Self;
		Node* _node;

		__list_iterator(Node* node)
			:_node(node)
		{}

		Ref operator*()
		{
			return _node->_data;
		}

		Self& operator++()
		{
			_node = _node->_next;
			return *this;
		}

		bool operator!=(const Self& it)
		{
			return _node != it._node;
		}

		bool operator==(const Self& it){
			return _node == it._node;
		}

		Self operator++(int){
			Self tmp(*this);
			_node = _node->_next;
			return tmp;
		}

		Self& operator--(){
			_node = _node->_prev;
			return *this;
		}

		Self operator--(int){
			Self tmp(*this);
			_node = _node->_prev;
			return tmp;
		}

		Ptr operator->(){
			return &_node->_data;
		}
	};

	template<class T>
	class list
	{
		typedef list_node<T> Node;
	public:
		typedef __list_iterator<T,T&,T*> iterator;
		typedef __list_iterator<T,const T&,const T*> const_iterator;

		const_iterator begin() const{
			return const_iterator(_head->_next);
		}

		const_iterator end() const{
			return const_iterator(_head);
		}

		iterator begin()
		{
			return iterator(_head->_next);
		}

		iterator end()
		{
			return iterator(_head);
		}

		void empty_init(){
			_head = new Node;
			_head->_next = _head;
			_head->_prev = _head;
			_size = 0;
		}

		list()
		{
			empty_init();
		}

		list(const list& lt){
			empty_init();

			for(auto& e:lt){
				push_back(e);
			}
		}

		list(initializer_list<T> li){
			empty_init();

			for(auto& e:li){
				push_back(e);
			}
		}

		~list(){
			clear();

			delete _head;
			_head = nullptr;
		}

		void swap(list& li){
			std::swap(this->_head,li._head);
			std::swap(_size,li._size);
		}

		list& operator=(list li){
			swap(li);
			return *this;
		}

#ifdef old_version_pushback
		void push_back(const T& x)
		{
			Node* newnode = new Node(x);
			Node* tail = _head->_prev;

			tail->_next = newnode;
			newnode->_prev = tail;
			newnode->_next = _head;
			_head->_prev = newnode;
 		}
#endif
		void push_back(const T& x){
			insert(end(),x);
		}

		void push_front(const T& x){
			insert(begin(),x);
		}

		void pop_front(){
			eraser(begin());
		}

		void pop_back(){
			eraser(--end());
		}

		void clear(){
			iterator it = begin();
			while (it != end())
			{
				it = eraser(it);
			}
		}

		void insert(iterator pos,const T& val){
			++_size;
			Node* cur = pos._node;
			Node* newnode = new Node(val);
			Node* prev = cur->_prev;

			newnode->_next = cur;
			newnode->_prev = prev;
			prev->_next = newnode;
			cur->_prev = newnode;
		}

		iterator eraser(iterator pos){
			--_size;
			Node* cur = pos._node;
			Node* next = cur->_next;
			Node* prev = cur->_prev;

			prev->_next = next;
			next->_prev = prev;

			delete cur;

			return next;
		}

		size_t size(){
			return _size;
		}

	private:
		Node* _head;
		size_t _size=0;
	};
}
