#include"Tourism.h"

Graph* graph = NULL;
char edgeFilename[20] = "";
char vexFilename[20] = "";


void creatorGraph()
{
	int len = 0;
	FILE* inVex = fopen(vexFilename, "rb");
	if (inVex)
	{
		cout << "打开顶点文件失败" << endl;
		return;
	}
	Vex vex = {};
	while (fscanf(inVex, "%c %s %s\n", vex.num, vex.name, vex.desc) != EOF)
	{
		len++;
	}
	fclose(inVex);
	inVex = NULL;

	graph = new Graph(len);

	int ind = 0;
	FILE* inVex = fopen(vexFilename,"rb");
	if (inVex)
	{
		cout << "打开顶点文件失败" << endl;
		return;
	}
	Vex vex = {};
	while (fscanf(inVex,"%c %s %s\n",vex.num,vex.name,vex.desc) != EOF)
	{
		graph->setVexElement(ind, vex);
		ind++;
	}
	fclose(inVex);
	inVex = NULL;

	FILE* inEdge= fopen(edgeFilename, "rb");
	if (inEdge)
	{
		cout << "打开边文件失败" << endl;
		return;
	}
	Edge edge = {};
	while (fscanf(inEdge,"%d %d %d\n",edge.vex1,edge.vex2,edge.weight) != EOF)
	{
		graph->setAdjElement(edge.vex1, edge.vex2, edge.weight);
		graph->setAdjElement(edge.vex2, edge.vex1, edge.weight);
	}
	fclose(inEdge);
	inEdge = NULL;
}