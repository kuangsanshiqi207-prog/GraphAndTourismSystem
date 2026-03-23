#include<iostream>
#include"Menu.h"
using namespace std;

int main()
{
	int running = 1;
	string input="";
	int choice = 0;
	cout << "欢迎进入景区信息管理系统\n" << endl;
	while (running)
	{
		shouMenu();
		cout << "请选择功能: ";
		if ((choice = safeReadInt()) == -1)
		{
			continue;
		}
		
		switch (choice)
		{
		case 1:creatorGraph(); break;
		case 2:queryGraph(); break;
		case 3:findPathGraph(); break;
		case 4:findShortPathGraph(); break;
		case 5:guideEletirGraph(); break;
		case 0:running = 0; break;
		default:cout << "无效的选择" << endl; break;
		}
		if (running == 0)
		{
			cout << "欢迎下次光临" << endl;
			break;
		}
	}

}