#include <iostream>
#include <fstream>

using namespace std;

void Create(char* fname)
{
    ofstream fout(fname, ios::binary);

    if (!fout.is_open())
    {
        cout << "File error" << endl;
        return;
    }

    int n;
    double x;

    cout << "Enter number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "x[" << i << "] = ";
        cin >> x;

        fout.write((char*)&x, sizeof(double));
    }

    fout.close();
}

void Print(char* fname)
{
    ifstream fin(fname, ios::binary);

    if (!fin.is_open())
    {
        cout << "File not found" << endl;
        return;
    }

    double x;

    while (fin.read((char*)&x, sizeof(double)))
    {
        cout << x << " ";
    }

    cout << endl;

    fin.close();
}

void Process(char* fname, char* gname)
{
    ifstream fin(fname, ios::binary);
    ofstream fout(gname, ios::binary);

    if (!fin.is_open() || !fout.is_open())
    {
        cout << "File error" << endl;
        return;
    }

    double x;

    while (fin.read((char*)&x, sizeof(double)))
    {
        if (x > 0)
        {
            fout.write((char*)&x, sizeof(double));
        }
    }

    fin.close();
    fout.close();
}

int main()
{
    char fname[100];
    char gname[100];

    cout << "Enter source file name: ";
    cin >> fname;

    Create(fname);

    cout << "Source file content:" << endl;
    Print(fname);

    cout << "Enter destination file name: ";
    cin >> gname;

    Process(fname, gname);

    cout << "Resulting file:" << endl;
    Print(gname);

    return 0;
}