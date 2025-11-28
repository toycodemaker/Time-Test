#include <sstream>
#include "time.h"

namespace Time
{

Date::Date(Year y, Month m, Day d)
{
	if (!is_valid(y,m,d))
		throw DateIsNotCorrect{};
	year_ = y;
	month_ = m;
	day_ = d;
}

Year Date::year()const
{
	return year_;
}

Month Date::month()const
{
	return month_;
}

Day Date::day()const
{
	return day_;
}

Date& Date::add_year(int y)
{
	changed = true;

	year_.year += y;
	return *this;
}

Date& Date::add_month(int m)
{
	changed = true;

	month_.month += m;
	if (month_.month > 12){
		year_.year += month_.month/12;
		month_.month %= 12;
	}
	return *this;
}

int get_days_of_month(Year y, Month m)
{
	bool is_leap = (y.year%4==0&&y.year%100)||y.year%400==0;
	switch (m.month){
		case 1:
			return 31;
		case 2:
			return is_leap?29:28;
		case 3:
			return 31;
		case 4:
			return 30;
		case 5:
			return 31;
		case 6:
			return 30;
		case 7:
			return 31;
		case 8:
			return 31;
		case 9:
			return 30;
		case 10:
			return 31;
		case 11:
			return 30;
		case 12:
			return 31;
		default:
			throw Date::DateIsNotCorrect{};
	};
}

Date& Date::add_day(int d)
{
	changed = true;

	while (d) {
		auto rest_day = 
			get_days_of_month(year_,month_)-day_.day;
		if (d-rest_day > 0){
			add_month(1);
			day_.day = 0;
			d -= rest_day;
		}else {
			day_.day += d;
			d = 0;
		}
	}
	return *this;
}

std::string Date::string_rep()const
{
	if (changed){
		std::stringstream sout;
		sout << "Year:" << year_.year
			<< ",Month:" << month_.month
			<< ",Day:" << day_.day;
		rep = sout.str();
		changed = false;
	}
	return rep;
}

bool Date::is_valid(Year y, Month m, Day d)
{
	auto year = y.year;
	auto month = m.month;
	auto day = d.day;
	if (day < 1 || day > get_days_of_month(year,month))
			return false;
	return true;
}

Date operator+(Date lhv,const Date& rhv)
{
	lhv.add_year(rhv.year().year).add_month(rhv.month().month)
		.add_day(rhv.day().day);
	return lhv;
}

Date operator+(Date lhv,int rhv)
{
	return lhv.add_day(rhv);
}

Date operator-(Date lhv,int rhv)
{
	return lhv.add_day(-rhv);
}

Date& operator+=(Date& lhv,const Date& rhv)
{
	lhv.add_year(rhv.year().year);
	lhv.add_month(rhv.month().month);
	lhv.add_day(lhv.month().month);
	return lhv;
}

Date& operator+=(Date& lhv, int rhv)
{
	return lhv.add_day(rhv);
}

Date& operator-=(Date& lhv, int rhv)
{
	return lhv.add_day(-rhv);
}

Date& operator++(Date& lhv)
{
	return lhv.add_day(1);
}

Date& operator--(Date& lhv)
{
	return lhv.add_day(-1);
}

//end of the namespace Time
};
