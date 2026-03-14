#pragma once
#ifndef GRAPH_H
#define GRAPH_H

#include<iostream>
#include<string.h>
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

class Graph {
	
private:
	int VexNum;
	Vex* Vexs;
	int** AdjMatrix;

public:
	Graph();
	Graph(int len);
	Graph(Graph& G);
	~Graph();

	int getVexNum();
	void setVexNum(int VexNum);

	const Vex* getVexData() const;
	Vex getVexElement(int index) const;
	void setVexElement(int index, Vex value);

	const int** getAdjData() const;
	int* getAdjElement(int index) const;
	int getAdjElement(int row,int col) const;
	void setAdjElement(int index, int* value);
	void setAdjElement(int row, int col, int value);

};
#endif // !GRAPH_H
