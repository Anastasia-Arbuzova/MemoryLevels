// Example program
#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>


using namespace std;
using namespace chrono;


vector<vector<int>>CreateM(int n)
{
    vector<vector<int>> M;
    M.resize(n);
    for (vector<int>& row : M)
        row.resize(n, L % 100); // L задается по номеру группы, например, для АТ-XX-01  XX01 % 100 = 1
    return M;
}

void OutputM(const vector<vector<int>>& M)
{
    ofstream fout("matrix.txt");
    if (!fout)
    {
        cout << "File error" << endl;
        return;
    }
    for (auto row : M)
    {
        for (auto cell : row)
            fout << cell << " ";
        fout << endl;
    }
}

int SumWithCache(const vector<vector<int>>& M)
{
    int s = 0;
    for (int i = 0; i < M.size();++i)
    {
        for (int j = 0; j < M[i].size();++j)
            s += M[i][j];
    }
    return s;
}

int SumWithoutCache(const vector<vector<int>>& M)
{
    int s = 0;
    for (int i = 0; i < M.size();++i)
    {
        for (int j = 0; j < M[i].size();++j)
            s += M[j][i];
    }
    return s;
}
int main()
{

    cout << "N = " << 150 << endl;
    auto M = CreateM(150);

    {
        auto start = system_clock::now();
        OutputM(M); // Закоментировать при сравнении кэш и ОЗУ
        auto finish = system_clock::now();
        auto duration = duration_cast<microseconds>(finish - start).count();
        cout << "File: " << duration << " mcs" << endl;
    }
    {
        auto start = system_clock::now();
        SumWithoutCache(M);
        auto finish = system_clock::now();
        auto duration = duration_cast<microseconds>(finish - start).count();
        cout << "Cache-miss: " << duration << " mcs" << endl;
    }
    {
        auto start = system_clock::now();
        SumWithCache(M);
        auto finish = system_clock::now();
        auto duration = duration_cast<microseconds>(finish - start).count();
        cout << "Cache-hit: " << duration << " mcs" << endl;
    }
    cout << endl;

}