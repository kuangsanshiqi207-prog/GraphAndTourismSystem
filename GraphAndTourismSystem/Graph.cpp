#include"Graph.h"

Graph::Graph():VexNum(0), Vexs(NULL), AdjMatrix(NULL)
{

}

Graph::Graph(int len):VexNum(0),Vexs(NULL),AdjMatrix(NULL)
{
	init(len);
}

Graph::Graph(Graph& other):VexNum(0), Vexs(NULL), AdjMatrix(NULL)
{
	init(other.VexNum, &other);   // 分配并直接复制数据
}

Graph::~Graph()
{
	if (this->AdjMatrix != NULL)
	{
		for (int i = 0; i < this->VexNum; ++i)
		{
			if (AdjMatrix[i] != NULL)
			{
				delete[] AdjMatrix[i];      // 释放第 i 行
			}
		}
		delete[] AdjMatrix;
	}
	delete[] Vexs;
}

Graph& Graph::operator=(const Graph& other)
{
	// 1. 自赋值检查
	if (this == &other) {
		return *this;
	}

	init(other.VexNum, &other);

	return *this;
}

void Graph::init(int len, const Graph* source)
{
	if (AdjMatrix) {
		for (int i = 0; i < VexNum; ++i) {
			if (AdjMatrix[i]) {
				delete[] AdjMatrix[i];
			}
		}
		delete[] AdjMatrix;
		AdjMatrix = nullptr;
	}
	// 释放顶点数组
	if (Vexs) {
		delete[] Vexs;
		Vexs = nullptr;
	}
	VexNum = len;
	if (len == 0) {
		Vexs = nullptr;
		AdjMatrix = nullptr;
		return;
	}
	// 分配顶点数组
	Vexs = new Vex[len]();
	// 分配邻接矩阵
	AdjMatrix = new int* [len]();
	for (int i = 0; i < len; ++i)
		AdjMatrix[i] = new int[len]();

	// 如果传入了源对象，则复制数据
	if (source) {
		for (int i = 0; i < len; ++i) {
			Vexs[i] = source->Vexs[i];
			for (int j = 0; j < len; ++j) {
				AdjMatrix[i][j] = source->AdjMatrix[i][j];
			}
		}
	}
}

vector<Edge> Graph::FindEdge(int v)
{
	vector<Edge> edges;
	if (v>=0 && v<VexNum)
	{
		for (int i = 0; i < VexNum; i++)
		{
			if (AdjMatrix[v][i])
			{
				edges.push_back({ v,i,AdjMatrix[v][i] });
			}
		}
	}
	return edges;
}

void Graph::DFS(int vex, bool visited[], vector<int>& currentPath, Path*& tail)
{
	visited[vex] = true;
	currentPath.push_back(vex);

	if (currentPath.size() == VexNum)
	{
		Path* newNode = new Path();
		newNode->vex = currentPath;
		tail->next = newNode;
		tail = newNode;
	}
	else
	{
		for (int i = 0; i < VexNum; i++)
		{
			if (AdjMatrix[vex][i] != 0 && !visited[i])
			{
				DFS(i, visited, currentPath, tail);
			}
		}
	}
	currentPath.pop_back();  // 回溯
	visited[vex] = false;
}

void Graph::DFSTraverse(int vex, PathList& head) 
{
	if (vex < 0 || vex >= VexNum)
	{
		return;
	}
	head = new Path();   // 哑头节点
	PathList tail = head; // tail 指向哑头
	bool* visited = new bool[VexNum]();
	vector<int> currentPath;
	DFS(vex, visited, currentPath, tail);  // tail 是 PathList 变量，传递引用
	delete[] visited;
}


vector<int> Graph::dijkstra(int src, int dest, int& length)
{
	vector<int> pathVec;
	// 边界检查
	if (src < 0 || src >= VexNum || dest < 0 || dest >= VexNum) 
	{
		length = -1;
		return pathVec;
	}

	const int INF = INT_MAX;
	vector<int> dist(VexNum, INF);
	vector<int> prev(VexNum, -1);
	vector<bool> visited(VexNum, false);

	dist[src] = 0;

	for (int i = 0; i < VexNum; ++i) 
	{
		int u = -1;
		int minDist = INF;
		for (int j = 0; j < VexNum; ++j) 
		{
			if (!visited[j] && dist[j] < minDist) 
			{
				minDist = dist[j];
				u = j;
			}
		}
		if (u == -1) break;           // 剩余顶点不可达
		if (u == dest) break;         // 已找到终点

		visited[u] = true;

		// 松弛：注意无边判断改为 != 0
		for (int v = 0; v < VexNum; ++v) 
		{
			if (!visited[v] && AdjMatrix[u][v] != 0) 
			{   // 0 表示无边
				int newDist = dist[u] + AdjMatrix[u][v];
				if (newDist < dist[v]) {
					dist[v] = newDist;
					prev[v] = u;
				}
			}
		}
	}

	if (dist[dest] == INF) 
	{
		length = -1;
		return pathVec;
	}

	// 重建路径（支持多位数顶点）
	
	length = dist[dest];
	for (int v = dest; v != -1; v = prev[v])
		pathVec.push_back(v);
	reverse(pathVec.begin(), pathVec.end());
	return pathVec;
}

void Graph::prim(int start, vector<Edge>& minTree, int& length) 
{
	unordered_set<int> V;
	unordered_set<int> E;
	for (int i = 0; i < VexNum; ++i) E.insert(i);
	V.insert(start);
	E.erase(start);
	length = 0;
	minTree.clear();

	// 重复 VexNum-1 次
	for (int count = 1; count < VexNum; ++count) 
	{
		int minWeight = INT_MAX;
		int minV = -1, minU = -1;
		// 遍历所有已选顶点和未选顶点，找最小边
		for (int v : V) 
		{
			for (int u : E) 
			{
				if (AdjMatrix[v][u] != 0 && AdjMatrix[v][u] < minWeight) 
				{
					minWeight = AdjMatrix[v][u];
					minV = v;
					minU = u;
				}
			}
		}
		if (minV == -1) break; // 不连通
		// 加入最小边
		minTree.push_back({ minV, minU, minWeight });
		length += minWeight;
		V.insert(minU);
		E.erase(minU);
	}
}

void Graph::showVexs(Vex* vex,int size)
{
	cout << "-----顶点-----" << endl;
	for (int i = 0; i < size; i++)
	{
		cout << vex[i].num << " " << vex[i].name << endl;
	}
}

void Graph::showAllVexs()
{
	cout << this->VexNum << endl;
	cout << "-----顶点-----" << endl;
	for (int i = 0; i < VexNum; i++)
	{
		cout << Vexs[i].num << " " << Vexs[i].name <<  endl;
	}
}

void Graph::showEdge(int** edges)
{
	for (int i = 0; i < VexNum; i++)
	{
		for (int j = i; j < VexNum; j++)
		{
			if (edges[i][j] != 0)
			{
				cout << i << "->" << j << " " << edges[i][j] << endl;
			}
		}
	}
}
void Graph::showEdge(vector<Edge>& edges)
{
	for (Edge edge : edges)
	{
		cout << Vexs[edge.vex1].name << "->" << Vexs[edge.vex2].name << " " << edge.weight << "m" << endl;
	}
}

void Graph::showAllEdge()
{
	cout << "------边------" << endl;
	for (int i = 0; i < VexNum; i++)
	{
		for (int j = i; j < VexNum; j++)
		{
			if (AdjMatrix[i][j] != 0)
			{
				cout << i << "->" << j << " " << AdjMatrix[i][j] << endl;
			}
		}
	}
}

void Graph::showGraph()
{
	cout << this->VexNum << endl;
	cout << "-----顶点-----" << endl;
	for (int i = 0; i < VexNum; i++)
	{
		cout << Vexs[i].num << " " << Vexs[i].name << "" << Vexs[i].desc << endl;
	}
	cout << "------边------" << endl;
	for (int i = 0; i < VexNum; i++)
	{
		for (int j = i; j < VexNum; j++)
		{
			if (AdjMatrix[i][j] != 0)
			{
				cout << i << "->" << j << " " << AdjMatrix[i][j] << endl;
			}
		}
	}
}

int Graph::getVexNum()
{
	return this->VexNum;
}

const Vex* Graph::getVexData() const
{
	return Vexs;
}

Vex Graph::getVexElement(int index)
{
	if (index < 0 || index >=VexNum)
	{
		return {-1,"",""};
	}
	return Vexs[index];
}

void Graph::setVexElement(int index, Vex value)
{
	if (index < 0 || index >=VexNum )
	{
		return;
	}
	Vexs[index]=value;
}


int* Graph::getAdjElement(int index) 
{
	if (index < 0 || index >=VexNum)
	{
		return NULL;
	}
	int* res = new int[VexNum]();
	for (int i = 0; i < VexNum; i++)
	{
		res[i] = AdjMatrix[index][i];
	}
	return res;
}

int Graph::getAdjElement(int row, int col) 
{
	if (row < 0 || row>=VexNum || col<0 || col>=VexNum)
	{
		return -1;
	}
	return AdjMatrix[row][col];
}

void Graph::setAdjElement(int index, int* value)
{
	if (index < 0 || index >=VexNum)
	{
		return;
	}
	for (int i = 0; i < this->VexNum; i++)
	{
		AdjMatrix[index][i] = value[i];
	}
}

void Graph::setAdjElement(int row, int col, int value)
{
	if (row<0 || row>=VexNum || col<0 || col>=VexNum)
	{
		return;
	}
	AdjMatrix[row][col] = value;
}
