#ifndef TIME_HEAD_MINE_H_
#define TIME_HEAD_MINE_H_

#include <stdexcept>
#include <string>

namespace Time
{

struct Year
{
	int year;
	Year(int iy=1):year{iy} {}
	bool is_default()const{
		return year==1;
	}
};

struct Month
{
	class MonthIsNotCorrect:public std::invalid_argument
	{
	public:
		MonthIsNotCorrect(const char* msg="the mount exceed the right range!!")
			:std::invalid_argument(msg){}
	};

	int month;
	Month(int im=1):month{im} {
		if (month <= 0 || month > 12)
			throw MonthIsNotCorrect{};
	}
	bool is_default()const {
		return month == 1;
	}
};

struct Day
{
	class DayIsNotCorrect:public std::invalid_argument
	{
	public:
		DayIsNotCorrect(const char* msg="the day exceed the right range!!")
			:std::invalid_argument(msg){}
	};

	int day;
	Day(int id=1):day{id} {
		if (day <1 || day > 31)
			throw DayIsNotCorrect{};
	}
	bool is_default()const {
		return day == 1;
	}
};

class Date
{
public:
	class DateIsNotCorrect:public std::invalid_argument
	{
	public:
		DateIsNotCorrect(const char* msg="Date Format Is Not Right!!")
			:std::invalid_argument(msg){}
	};

	Date(Year y={}, Month m={}, Day d={});

	Year year()const;
	Month month()const;
	Day day()const;

	Date& add_year(int d);
	Date& add_month(int d);
	Date& add_day(int d);

	std::string string_rep()const;
private:
	Year year_;
	Month month_;
	Day day_;
	mutable std::string rep;
	mutable bool changed{true};

	static bool is_valid(Year y, Month m, Day d);
};

Date operator+(Date lhv,const Date& rhv);
Date operator+(Date lhv,int rhv);
Date operator-(Date lhv,int rhv);

Date& operator+=(Date& lhv,const Date& rhv);
Date& operator+=(Date& lhv, int rhv);
Date& operator-=(Date& lhv, int rhv);

Date& operator++(Date& lhv);
Date& operator--(Date& lhv);

//end of the namespace Time
}

#endif
