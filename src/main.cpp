#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <stack>

// обход графа в глубину 

using namespace std;

class Graph
{
public:
	Graph() = default;
	Graph(int n, double probability) { genAdjMatrix(n, probability); }

	void genAdjMatrix(int n, double probability) {
		vertexCount = n;
		matrix.assign(n, vector<int>(n, 0));
		random_device rd;
		mt19937 gen(rd());
		uniform_real_distribution<double> prob(0.0, 1.0);

		for (int i = 0; i < n; i++)
		{
			for (int j = i + 1; j < n; j++)
			{
				if (prob(gen) < probability)
					matrix[i][j] = matrix[j][i] = 1;
			}
		}

		countEdges();
		genAdjList();
	}

	void print() const {
		cout << "\n=== Матрица смежности ===\n   ";
		for (int j = 0; j < vertexCount; j++) cout << setw(2) << j << " ";
		cout << "\n";
		for (int i = 0; i < vertexCount; i++) {
			cout << setw(2) << i << " ";
			for (int j = 0; j < vertexCount; j++)
				cout << setw(2) << matrix[i][j] << " ";
			cout << "\n";
		}

		cout << "\n=== Список смежности ===\n";
		for (int i = 0; i < vertexCount; i++) {
			cout << setw(2) << i << ": ";
			if (adjList[i].empty()) cout << "пусто";
			else for (int j : adjList[i]) cout << j << "(" << matrix[i][j] << ") ";
			cout << "\n";
		}
		cout << "Вершин: " << vertexCount << ", Рёбер: " << edgeCount << "\n";
	}

	void fArray()
	{
		visited.assign(vertexCount, false);
	}

	// метод обхода графа в глубину
	void deepFirstSearch(int n) // передаем с какого элемента будем начинать
	{
		visited[n] = true;
		cout << n << " посетил\n";

		for (int i = 0; i < vertexCount; i++) 
		{	
			if (matrix[n][i] == 1 && !visited[i])
			{
				deepFirstSearch(i);
			}
		}
	}

	void DFS_Adj(int n)
	{
		
		visited[n] = true;
		cout << n << " посетил\n";

		for (auto i : adjList[n])
		{
			if(!visited[i])
				DFS_Adj(i);
		}
	}

	// без рекурсии
	void DFS(int start) // передаем с какого элемента будем начинать
	{
		
		fArray();
		stack<int> st;

		st.push(start);

		while (!st.empty())
		{
			int v = st.top();
			st.pop();

			if (!visited[v])
			{
				visited[v] = true;
				cout << v << " Посетил \n";
			}
			for (int i = vertexCount - 1; i >= 0; i--)
			{
				if (matrix[v][i] == 1 && !visited[i])
				{
					st.push(i);
				}
			}
		}
	}

private:
	vector<vector<int>> matrix;
	vector<vector<int>> adjList;
	vector<bool> visited;
	int vertexCount = 0;
	int edgeCount = 0;

	void genAdjList()
	{
		adjList.assign(vertexCount, {});
		for (int i = 0; i < vertexCount; i++)
		{
			for (int j = 0; j < vertexCount; j++)
			{
				if (matrix[i][j] != 0) adjList[i].push_back(j);
			}
		}
	}
	void countEdges()
	{
		edgeCount = 0;
		for (int i = 0; i < vertexCount; i++)
			for (int j = i + 1; j < vertexCount; j++)
				if (matrix[i][j]) edgeCount++;
	}


};

int main()
{
	setlocale(LC_ALL, "RUSSIAN");
	
	int n = 0;

	std::cout << "Введите количество вершин графа: \n> ";
	std:cin >> n;

	Graph gp;
	gp.genAdjMatrix(n, 0.5);
	gp.print();
	cout << "\n";
	gp.fArray();
	cout << "Рекурсивный обход графа в глубину по матрице смежности\n";
	gp.deepFirstSearch(0);
	cout << "\n";
	gp.fArray();
	cout << "Без рекурсии обход графа в глубину по матрице смежности\n";
	gp.DFS(0);
	cout << "\n";
	gp.fArray();
	cout << "Рекурсивный обход графа в глубину по списку смежности\n";
	gp.DFS_Adj(0);
	return 0;
}