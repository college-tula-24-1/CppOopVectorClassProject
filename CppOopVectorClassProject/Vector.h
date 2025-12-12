#pragma once
#include <exception>

template <typename T>
class Vector
{
	T* items;
	size_t size{};

	size_t capacity{};

public:
	Vector();
	Vector(size_t size, const T& value = T());

	Vector(const Vector<T>& other);
	Vector(Vector<T>&& other);

	Vector<T>& operator=(const Vector<T>& other);
	Vector<T>& operator=(Vector<T>&& other);

	T& operator[](size_t index);
	T& At(size_t index);

	bool Empty();
	size_t Size() const;
	size_t Capacity() const;
	void Shrink();

	void PushBack(T value);
	void Insert(T value, size_t index);
	T PopBack();
	T Remove(size_t index);

	void Clear();

	~Vector();
};

template<typename T>
inline Vector<T>::Vector()
	: size{}, capacity{}, items{ nullptr } {}

template<typename T>
inline Vector<T>::Vector(size_t size, const T& value)
	: size{ size },
	capacity{ (size_t)(size * 1.5) }
{
	items = new T[capacity];

	for (int i{}; i < this->size; i++)
		items[i] = value;
}

template<typename T>
inline Vector<T>::Vector(const Vector<T>& other)
	: size{ other.size },
	capacity{ (size_t)(size * 1.5) }
{
	this->items = new T[this->capacity];

	for (int i{}; i < this->size; i++)
		this->items[i] = other.items[i];
}

template<typename T>
inline Vector<T>::Vector(Vector<T>&& other)
	: size{ other.size },
	capacity{ other.capacity },
	items{ other.items }
{
	other.size = other.capacity = 0;
	other.items = nullptr;
}

template<typename T>
inline Vector<T>& Vector<T>::operator=(const Vector<T>& other)
{
	if (this == &other) return *this;

	if (this->items) delete[] this->items;

	this->size = other.size;
	this->capacity = (size_t)(this->size * 1.5);
	this->items = new T[this->capacity];

	for (int i{}; i < this->size; i++)
		this->items[i] = other.items[i];

	return *this;
}

template<typename T>
inline Vector<T>& Vector<T>::operator=(Vector<T>&& other)
{
	if (this->items) delete[] this->items;

	this->size = other.size;
	this->capacity = other->capacity;
	this->items = other.items;

	other.size = other.capacity = 0;
	other.items = nullptr;

	return *this;
}

template<typename T>
inline T& Vector<T>::operator[](size_t index)
{
	return this->items[index];
}

template<typename T>
inline T& Vector<T>::At(size_t index)
{
	if (index < 0 || index >= this->size)
		throw std::out_of_range();

	return this->items[index];
}

template<typename T>
inline bool Vector<T>::Empty() { return !this->size; }

template<typename T>
inline size_t Vector<T>::Size() const { return this->size; }

template<typename T>
inline size_t Vector<T>::Capacity() const { return this->capacity; }

template<typename T>
inline void Vector<T>::Shrink()
{
	this->capacity = this->size;
	T* shrinkItems = new T[this->capacity];

	for (size_t i{}; i < this->size; i++)
		shrinkItems[i] = this->items[i];

	delete[] this->items;

	this->items = shrinkItems;
}

template<typename T>
inline void Vector<T>::PushBack(T value)
{
	if (this->size >= this->capacity)
	{
		this->capacity *= 1.5;
		T* newItems = new T[this->capacity];

		for (int i{}; i < this->size; i++)
			newItems[i] = this->items[i];

		delete[] this->items;

		this->items = newItems;
	}

	this->items[this->size++] = value;	
}

template<typename T>
inline void Vector<T>::Insert(T value, size_t index)
{
	if(this->size >= this->capacity)
	{
		this->capacity *= 1.5;
		T* newItems = new T[this->capacity];

		for(size_t i{}; i < index; i++)
			newItems[i] = this->items[i];
		newItems[index] = value;
		for (size_t i{ index }; i < this->size; i++)
			newItems[i + 1] = this->items[i];

		delete[] this->items;

		this->items = newItems;
	}
	else
	{
		for (size_t i{ this->size - 1 }; i >= index; i--)
			this->items[i + 1] = this->items[i];
		this->items[index] = value;
	}
	
	this->size++;
}

template<typename T>
inline T Vector<T>::PopBack()
{
	T value = this->items[this->size - 1];

	if (this->size * 1.5 < this->capacity)
	{
		this->capacity = this->size;

		T* newItems = new T[this->capacity];
		for (int i{}; i < this->size; i++)
			newItems[i] = this->items[i];

		delete[] this->items;
		this->items = newItems;
	}

	this->size--;

	return value;
}

template<typename T>
inline T Vector<T>::Remove(size_t index)
{
	T value{ this->items[index] };

	if (this->size * 1.5 < this->capacity)
	{
		this->capacity = this->size;

		T* newItems = new T[this->capacity];
		for (size_t i{}; i < index; i++)
			newItems[i] = this->items[i];
		for (size_t i{ index + 1 }; i < this->size; i++)
			newItems[i - 1] = this->items[i];

		delete[] this->items;
		this->items = newItems;
	}
	else
	{
		for (size_t i{ index + 1 }; i < this->size; i++)
			this->items[i - 1] = this->items[i];
	}

	this->size--;

	return value;
}

template<typename T>
inline Vector<T>::~Vector()
{
	if (items)
		delete[] items;
}
