#include"Graph.h"
Graph::Graph()
{
	this->VexNum = 0;
	this->AdjMatrix = NULL;
	this->Vexs = NULL;
}
Graph::Graph(int len)
{
	this->VexNum = len;
	this->AdjMatrix = new int* [len];
	for (int i = 0; i < len; i++)
	{
		int* tmp = new int[len];
		this->AdjMatrix[i] = tmp;
	}
	this->Vexs = new Vex[len];
}
Graph::Graph(Graph& other)
{
	this->VexNum = other.VexNum;
	for (int i = 0; i < other.VexNum; i++)
	{
		this->Vexs[i] = other.Vexs[i];
	}
	for (int i = 0; i < other.VexNum; i++)
	{
		for (int j = 0; j < other.VexNum; j++)
		{
			this->AdjMatrix[i][j] = other.AdjMatrix[i][j];
		}
	}
}
Graph::~Graph()
{
	if (this->Vexs==NULL||this->AdjMatrix==NULL)
	{
		return;
	}

	for (int i = 0; i < this->VexNum; ++i) 
	{
		if (AdjMatrix[i]!=NULL)
		{
			delete[] AdjMatrix[i];      // ÊÍ·ÅµÚ i ÐÐ
		}
	}
	delete[] AdjMatrix;
	delete[] Vexs;
}

int Graph::getVexNum()
{
	return this->VexNum;
}
void Graph::setVexNum(int VexNum)
{
	this->VexNum = VexNum;
}

const Vex* Graph::getVexData() const
{
	return Vexs;
}

Vex Graph::getVexElement(int index) const
{
	return Vexs[index];
}

void Graph::setVexElement(int index, Vex value)
{
	Vexs[index]=value;
}

const int** Graph::getAdjData() const
{
	return AdjMatrix;
}

int* Graph::getAdjElement(int index) const
{
	return AdjMatrix[index];
}

int Graph::getAdjElement(int row, int col) const
{
	return AdjMatrix[row][col];
}

void Graph::setAdjElement(int index, int* value)
{
	for (int i = 0; i < this->VexNum; i++)
	{
		AdjMatrix[index][i] = value[i];
	}
}

void Graph::setAdjElement(int row, int col, int value)
{
	AdjMatrix[row][col] = value;
}
