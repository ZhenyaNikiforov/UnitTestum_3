#pragma once
#include <utility>
#include <initializer_list>
#include <vector>
#include <algorithm>
#include <iostream>

#include <typeinfo> //--Отсебятина;

template <typename T>
class ExtArray
{
private:
	std::vector<T> extended_array;
	size_t _size;

public:
	ExtArray(std::initializer_list<T> l) : extended_array(l)
	{
		_size = l.size();
	}

	ExtArray(int size) : _size(size)
	{
		extended_array.resize(_size);
	}

	T& operator[](size_t index)
	{
		return extended_array[index];
	}

	size_t size()
	{
		return _size;
	}

	double mean()
	{
		double sum = 0;
		for (size_t i = 0; i < _size; i++)
		{
			sum += extended_array[i];
		}
		return sum / _size;
	}

	double median()
	{
		std::vector<T> temp_array;
		std::copy(extended_array.begin(), extended_array.end(), back_inserter(temp_array));
		std::sort(temp_array.begin(), temp_array.end());
		if (_size % 2 == 1)
		{
			return temp_array[_size / 2];
		}
		else
		{
			return static_cast<double>(temp_array[(_size / 2) - 1] + temp_array[_size / 2]) / 2;
		}
	}

	std::pair<T, int> mode()
	{
		T max = extended_array[0], cmax = 0, rmax = 0;
		for (int i = 0; i < _size; i++)
		{
			if (cmax > rmax)
			{
				rmax = cmax;
				max = extended_array[i - 1];
			}
			cmax = 0;
			for (int j = i; j < _size; j++)
			{
				if (extended_array[j] == extended_array[i])
				{
					cmax++;
				}
			}
		}
		return std::pair<T, int>(max, rmax);
	}

	int checkSum() //--Велосипед;
	{
		bool integer = false;
		if (typeid(this->extended_array[0]) == typeid(int)) //-- Смотрим, если int;
		{
			integer = true;
		};

		bool boolean = false;
		for (int i = 0; i < this->_size; ++i)
		{
			if ((this->extended_array[i] != 1) && (this->extended_array[i] != 0)) //-- смотрим, если не 1 и не 0;
			{
				boolean = true;
			};
		};

		if ((!integer) && (boolean))
		{
			throw std::invalid_argument("ne int i ne bool"); //-- если не int, не 1 и не 0, бросаем;
		}

		int summary = 0;
		for (int i = 0; i < this->_size; ++i)
		{
			if (this->extended_array[i] == 1) //-- если 1...
			{
				summary += 1; //-- ...добавляем её к сумме;
			}
			else if (this->extended_array[i] == 0) //-- если 0...
			{
				; //-- ...пропускаем его;
			}
			else
			{
				throw std::logic_error("element ne 0 i ne 1"); //-- если не 0 и не 1, бросаем;
			};
		};

		return summary;
	}
};
