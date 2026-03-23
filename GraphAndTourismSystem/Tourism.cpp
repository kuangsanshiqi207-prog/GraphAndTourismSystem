#include"Tourism.h"

Graph* graph = NULL;
char edgeFilename[100] = "E:\\homework\\shujujiegoushiyan\\documents\\Edge.txt.txt";
char vexFilename[100] = "E:\\homework\\shujujiegoushiyan\\documents\\Vex.txt.txt";




void creatorGraph()
{
	if (graph != NULL) {
		delete graph;
		graph = NULL;
	}
	cout << "正在创建景区景点图" << endl;
	int len = 0;
	int ind = 0;
	FILE* inVex = fopen(vexFilename, "r");
	if (inVex==NULL)
	{
		cout << "打开顶点文件失败" << endl;
		delete graph;
		graph = nullptr;
		return;
	}

	if (fscanf(inVex, "%d", &len)!=1)
	{
		cout <<"无法读取节点个数" << endl;
		delete graph;
		graph = nullptr;
		return;
	}
	graph = new Graph(len);

	Vex vex = {};
	while (fscanf(inVex, "%d %s %s", &vex.num, vex.name, vex.desc) != EOF)
	{
		graph->setVexElement(ind,vex);
		ind++;
	}
	fclose(inVex);
	inVex = NULL;

	FILE* inEdge= fopen(edgeFilename, "r");
	if (inEdge==NULL)
	{
		cout << "打开边文件失败" << endl;
		delete graph;
		graph = nullptr;
		return;
	}
	Edge edge = {};
	while (fscanf(inEdge,"%d %d %d\n",&edge.vex1,&edge.vex2,&edge.weight) == 3)
	{
		graph->setAdjElement(edge.vex1, edge.vex2, edge.weight);
		graph->setAdjElement(edge.vex2, edge.vex1, edge.weight);
	}
	fclose(inEdge);
	inEdge = NULL;
	cout << "创建景区景点图成功" << endl;
	graph->showGraph();
}

void queryGraph()
{
	if (!isInitGarph())
	{
		return;
	}
	cout << "2.查询景点信息" << endl;
	graph->showAllVexs();
	cout << "请输入你要查询的景点标号:";
	int ind = safeReadInt();
	Vex vex = graph->getVexElement(ind);
	if (vex.num == -1)
	{
		cout << "输入不合法" << endl;
		return;
	}
	cout << "-----景点-----" << endl;
	cout << vex.num << " " << vex.name << "" << vex.desc << endl;
	cout << "-----相邻景点-----" << endl;
	vector<Edge> closeEdges = graph->FindEdge(ind);
	graph->showEdge(closeEdges);
}

void findPathGraph()
{
	if (!isInitGarph())
	{
		return;
	}
	cout << "3.旅游景点导航" << endl;
	graph->showAllVexs();
	cout << "请输入起始景点标号:";
	int ind = safeReadInt();
	cout << "导游路线为:" << endl;
	PathList head = NULL;
	graph->DFSTraverse(ind,head);
	if (head == NULL)
	{
		cout << "输入不合法" << endl;
		return;
	}
	PathList p = head->next;
	PathList tmp;
	while (p)
	{
		for (char ch : p->vex )
		{
			cout << graph->getVexElement(ch - '0').name;
			if (ch != p->vex.back())
			{
				cout << "->";
			}
		}
		cout << endl;
		tmp = p;
		p = p->next;
		delete tmp;
	}
	delete head;
}

void findShortPathGraph()
{
	if (!isInitGarph())
	{
		return;
	}
	cout << "4.搜索最短路径" << endl;
	graph->showAllVexs();
	cout << "请输入起始景点标号:";
	int src = safeReadInt();
	cout << "请输入终点景点标号:";
	int dest = safeReadInt();
	if (src<0 || src>graph->getVexNum() || dest<0 || dest>graph->getVexNum())
	{
		cout << "输入不合法" << endl;
		return;
	}
	int len = 0;
	vector<int> path=graph->dijkstra(src, dest,len);
	if (path.empty())
	{
		cout << "不存在最短路线为" << endl;
		return;
	}
	cout << "最短路线为:" << endl;
	for (int vex : path)
	{
		cout << graph->getVexElement(vex).name;
		if (vex != path.back())
		{
			cout << "->";
		}
	}
	cout << len << "m";
	cout << endl;
}

void guideEletirGraph()
{
	if (!isInitGarph())
	{
		return;
	}
	cout << "5.铺设电路规划" << endl;
	vector<Edge> minTree;
	int len = 0;
	graph->prim(0,minTree,len);
	for (Edge edge : minTree)
	{
		cout << edge.vex1 << "->" << edge.vex2 << " " << edge.weight << "m" << endl;
	}
	cout << "铺设电路总长度:" << len << endl;

}

bool isInitGarph()
{
	if (graph == NULL)
	{
		cout << "请先初始化" << endl;
		return false;
	}
	return true;
}

int safeReadInt()
{
	string input = "";
	int choice = -1;
	cin >> input;
	if (input.empty())
	{
		return -1;
	}

	// 尝试将字符串转换为整数
	try
	{
		choice = stoi(input);   // stoi 会抛出异常如果转换失败
	}
	catch (const exception& e)
	{
		cout << "输入无效，请输入数字！" << endl;
		return -1;
	}
	return choice;
}