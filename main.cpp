#include <exception>
#include <iostream>

#include "time.h"

int main()
try
{
	Time::Date d{1,2,3};

	bool flag {true};
	while (flag){
		int num;
		std::cin >> num;
		switch (num){
			case 0:
				flag = false;
				break;
			case 1:
				++d;
				break;
			case 2:
				--d;
				break;
			case 3:
				{
					int n;
					std::cout << "Please Enter The Number That will be added: ";
					std::cin >> n;
					d += n;
				}
				break;
			case 4:
				{
					int n;
					std::cout << "Please Enter The Number That will be subbed: ";
					std::cin >> n;
					d -= n;
				}
				break;
				
		}
		std::cout << d.string_rep() << std::endl;;
	}


	std::cout << "hello Bjarne~~~" << std::endl;
	return 0;
}catch(std::exception& e){
	std::cout << "Some Error occured!!! ";
	std::cout << "The error is Display Below:" << std::endl;
	std::cout << e.what() << std::endl;
}
