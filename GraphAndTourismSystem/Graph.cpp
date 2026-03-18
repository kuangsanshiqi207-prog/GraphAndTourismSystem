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
	if (VexNum < 0)
	{
		return;
	}
	this->VexNum = VexNum;
}

const Vex* Graph::getVexData() const
{
	return Vexs;
}

Vex Graph::getVexElement(int index) const
{
	if (index < 0 || index >VexNum)
	{
		return;
	}
	return Vexs[index];
}

void Graph::setVexElement(int index, Vex value)
{
	if (index < 0 || index >VexNum )
	{
		return;
	}
	Vexs[index]=value;
}

const int** Graph::getAdjData() const
{
	return AdjMatrix;
}

int* Graph::getAdjElement(int index) const
{
	if (index < 0 || index >VexNum)
	{
		return NULL;
	}
	return AdjMatrix[index];
}

int Graph::getAdjElement(int row, int col) const
{
	if (row < 0 || row>VexNum || col<0 || col>VexNum)
	{
		return -1;
	}
	return AdjMatrix[row][col];
}

void Graph::setAdjElement(int index, int* value)
{
	if (index < 0 || index >VexNum)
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
	if (row<0 || row>VexNum || col<0 || col>VexNum)
	{
		return;
	}
	AdjMatrix[row][col] = value;
}
