#pragma once
#ifndef GRAPH_H
#define GRAPH_H

#include<iostream>
#include<string>
#include<vector>
#include <climits>
#include<unordered_set>
using namespace std;

struct Vex {
	int num;                // 景点编号
	char name[20];      // 景点名字
	char desc[1024];      // 景点介绍
};

struct Edge {
	int vex1;                // 边的第一个顶点
	int vex2;             // 边的第二个顶点
	int weight;          // 权值
};

typedef struct Path {
	vector<int> vex;   // 存储顶点序列
	Path* next;
}Path,*PathList;
class Graph {
	
private:
	int VexNum;
	Vex* Vexs;
	int** AdjMatrix;

private:
	void init(int len, const Graph* source = nullptr);

	void DFS(int vex, bool visited[], vector<int>& currentPath, Path*& tail);

public:
	Graph();
	Graph(int len);
	Graph(Graph& G);
	~Graph();
	Graph& operator=(const Graph& other);

	vector<Edge> FindEdge(int v);
	void DFSTraverse(int vex, PathList& head);
	vector<int> dijkstra(int src, int dest, int& length);

	void prim(int start,vector<Edge>& minTree,int& len);

	void showAllVexs();
	void showVexs(Vex* vex, int size);
	void showAllEdge();
	void showEdge(int** edges);
	void showEdge(vector<Edge>& edges);
	void showGraph();

	int getVexNum();

	const Vex* getVexData() const;
	Vex getVexElement(int index) ;
	void setVexElement(int index, Vex value);

	int* getAdjElement(int index) ;
	int getAdjElement(int row,int col) ;
	void setAdjElement(int index, int* value);
	void setAdjElement(int row, int col, int value);

};
#endif // !GRAPH_H
