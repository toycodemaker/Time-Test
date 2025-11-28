#include <tuple>

#include <gtest/gtest.h>

#define private public
#include "../time.h"

TEST(data_structure,year_month_day)
{
	ASSERT_THROW(Time::Month{0},Time::Month::MonthIsNotCorrect);
	ASSERT_THROW(Time::Month{13},Time::Month::MonthIsNotCorrect);
	ASSERT_THROW(Time::Day{0},Time::Day::DayIsNotCorrect);
	ASSERT_THROW(Time::Day{32},Time::Day::DayIsNotCorrect);
}

TEST(inital,normal_init_no_except)
{
	Time::Date d{1,2,3};
	EXPECT_EQ(d.year().year,1);
	EXPECT_EQ(d.month().month,2);
	EXPECT_EQ(d.day().day,3);
	Time::Date d2{2016,2,29};
}

TEST(inital,init_with_except)
{
	std::tuple<int,int,int> test_data[]{
		{2016,2,30},
		{2015,2,29},
		{1900,2,29},
		{1,4,31},
	};
	for (const auto& i:test_data){
		auto [y,m,d] = i;
		EXPECT_THROW((Time::Date{y,m,d}), Time::Date::DateIsNotCorrect)
			<< y << " " << m << " " << d << std::endl;
	}
}

TEST(operation,add)
{
	Time::Date d{1,2,3};
	EXPECT_EQ(d.add_year(1).year().year,2);
	EXPECT_EQ(d.add_month(1).month().month,3);
	Time::Date d2{1,12,3};
	d2.add_month(1);
	EXPECT_EQ(d2.year().year,2);
	EXPECT_EQ(d2.month().month,1);

	//test days
	{
		Time::Date d3{1,1,15};
		EXPECT_EQ(d3.add_day(16).day().day,31);
		EXPECT_EQ(d3.month().month,1);
	}
	{
		Time::Date d4{1,3,15};
		d4.add_day(47);
		EXPECT_EQ(d4.month().month,5);
		EXPECT_EQ(d4.day().day,1);
	}
	{
		Time::Date dd{2025,2,1};
		dd.add_day(89);
		EXPECT_EQ(dd.month().month,5);
		EXPECT_EQ(dd.day().day,1);
	}
	{
		Time::Date dd{2024,2,1};
		dd.add_day(90);
		EXPECT_EQ(dd.month().month,5);
		EXPECT_EQ(dd.day().day,1);
	}
}

int main(int argc,char** argv)
{
	testing::InitGoogleTest(&argc,argv);
	return RUN_ALL_TESTS();
}
