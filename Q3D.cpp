#include<iostream>
#include<queue>
#include<vector>
using namespace std;

void display(int** mat, int size)
{
    cout << "   ";
    for (int i = 0; i < size; i++)
    {
        cout << " " << i + 1;
    }
    cout << endl << "  +";
    for (int i = 0; i < size; i++)
    {
        cout << "--";
    }
    cout << endl;

    for (int i = 0; i < size; i++)
    {
        cout << i + 1 << " |";
        for (int j = 0; j < size; j++)
        {
            if (mat[i][j] == 1)
                cout << " X";
            else
                cout << " .";
        }
        cout << endl;
    }
}

bool isBipartite(int** mat, int size, vector<pair<int, int>>& conflicts)
{
    int* color = new int[size];
    for (int i = 0; i < size; i++)
    {
        color[i] = -1;
    }

    for (int startVertex = 0; startVertex < size; startVertex++)
    {
        if (color[startVertex] == -1)
        {
            color[startVertex] = 1;

            queue<int> q;
            q.push(startVertex);

            while (!q.empty())
            {
                int currentVertex = q.front();
                q.pop();

                for (int j = 0; j < size; j++)
                {
                    if (mat[currentVertex][j] == 1)
                    {
                        if (color[j] == -1)
                        {
                            color[j] = 1 - color[currentVertex];
                            q.push(j);
                        }
                        else if (color[j] == color[currentVertex])
                        {
                            // Found conflict - store the conflicting vertices
                            conflicts.push_back(make_pair(currentVertex + 1, j + 1));
                        }
                    }
                }
            }
        }
    }

    bool result = conflicts.empty();
    delete[] color;
    return result;
}

void add_edge(int** mat, int size, int x, int y)
{
    mat[x - 1][y - 1] = 1;  // Adjust indices to start from 0
    mat[y - 1][x - 1] = 1;  // Assuming an undirected graph
}

int main()
{
    int size;
    cout << "Enter the number of vertices: ";
    cin >> size;

    int** mat = new int* [size];
    for (int i = 0; i < size; i++)
    {
        mat[i] = new int[size];
    }

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            mat[i][j] = 0;
        }
    }

    int numEdges;
    cout << "Enter the number of edges: ";
    cin >> numEdges;

    cout << "Enter edges (format: vertex1 vertex2):" << endl;
    for (int i = 0; i < numEdges; i++)
    {
        int x, y;
        cin >> x >> y;
        add_edge(mat, size, x, y);
        cout << "Edge added " << endl;
        cout << endl << endl;;

    }

    cout << "Adjacency Matrix:" << endl;
    display(mat, size);

    vector<pair<int, int>> conflicts;
    bool bipartite = isBipartite(mat, size, conflicts);
    
    if (bipartite) {
        cout << "Bipartite Graph: Yes" << endl;
    } else {
        cout << "Bipartite Graph: No" << endl;
        cout << "\nVertices causing conflict:" << endl;
        for (const auto& conflict : conflicts) {
            cout << "Vertices " << conflict.first << " and " << conflict.second 
                 << " have the same color (connected with same color)" << endl;
        }
    }

    // Free allocated memory
    for (int i = 0; i < size; i++)
    {
        delete[] mat[i];
    }
    delete[] mat;
    system("pause");
    return 0;
}