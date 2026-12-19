#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool createFile(const string& fileName, int n)
{
    ofstream fout(fileName, ios::binary);
    if (!fout)
        return false;

    for (int i = 0; i < n; i++)
    {
        int x;
        cout << "f[" << i + 1 << "] = ";
        cin >> x;
        fout.write((char*)&x, sizeof(x));
    }
    return true;
}

bool writeOddPrefixSums(const string& fNameIn, const string& fNameOut)
{
    ifstream fin(fNameIn, ios::binary);
    if (!fin)
        return false;
    ofstream fout(fNameOut, ios::binary);
    if (!fout)
        return false;

    int x;
    int sum = 0;
    while (fin.read((char*)&x, sizeof(x)))
    {
        if (x % 2 != 0)          
        {
            sum += x;
            fout.write((char*)&sum, sizeof(sum));
        }
    }
    return true;
}

bool printFile(const string& fileName)
{
    ifstream fin(fileName, ios::binary);
    if (!fin)
        return false;

    int x;
    while (fin.read((char*)&x, sizeof(x)))
        cout << x << " ";
    cout << endl;
    return true;
}

int main()
{
    string fNameF, fNameG;
    int n;

    cout << "Original file name: ";
    cin >> fNameF;
    cout << "Name of the resulting file : ";
    cin >> fNameG;
    cout << "Number of numbers in the file: ";
    cin >> n;

    if (!createFile(fNameF, n))
    {
        cout << "Error creating file " << fNameF << endl;
        return 1;
    }

    if (!writeOddPrefixSums(fNameF, fNameG))
    {
        cout << "File processing error" << endl;
        return 1;
    }

    cout << "Contents of the resulting file::" << endl;
    if (!printFile(fNameG))
        cout << "Could not open " << fNameG << endl;

    return 0;
}