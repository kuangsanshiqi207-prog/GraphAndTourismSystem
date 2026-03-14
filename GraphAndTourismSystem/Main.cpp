#include<iostream>
#include"Menu.h"
using namespace std;

int main()
{
	int exit = 1;
	int choice = 0;
	cout << "欢迎进入景区信息管理系统\n" << endl;
	while (exit)
	{
		shouMenu();
		cout << "请选择功能: " << endl;
		cin >> choice;
		switch (choice)
		{
		case 1:cout << "1.创建景区景点图" << endl; break;
		case 2:cout << "2.查询景点信息" << endl; break;
		case 3:cout << "3.旅游景点导航" << endl; break;
		case 4:cout << "4.搜索最短路径" << endl; break;
		case 5:cout << "5.铺设电路规划" << endl; break;
		case 0:exit = 0; break;
		}
		if (exit == 0)
		{
			cout << "欢迎下次光临" << endl;
			break;
		}
	}

}