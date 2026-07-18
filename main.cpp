#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>
using namespace std;

char M[100][4], IR[4];
int IC;
char R[4];
bool C = true;

ifstream fin;
ofstream fout;

void INIT()
{
    for (int i = 0; i < 100; i++)
        for (int j = 0; j < 4; j++)
            M[i][j] = '*';
    IC = 0;

    for (int i = 0; i < 4; i++)
        R[i] = '*';

    cout << "\nInitial Memory:\n";

    for (int i = 0; i < 100; i++)
    {
        cout << i << ": ";
        for (int j = 0; j < 4; j++)
            cout << M[i][j];
        cout << endl;
    }

    cout << "\n\n\n\n\n";
}

bool LOAD()
{

    char buffer[40];
    int m = 0;

    while (fin.getline(buffer, 40))
    {

        if (buffer[0] == '$' && buffer[1] == 'A')
        {
            INIT();
            m = 0;
        }

        else if (buffer[0] == '$' && buffer[1] == 'D')
        {
            return true;
        }

        else if (buffer[0] == '$' && buffer[1] == 'E')
        {
            continue;
        }

        else
        {
            int len = strlen(buffer);

            for (int k = 0; k < len; k += 4)
            {
                for (int j = 0; j < 4; j++)
                {
                    if (k + j < len)
                        M[m][j] = buffer[k + j];
                }
                m++;
            }
        }
    }

    return false;
}

void DISPLAY()
{
    cout << "\nFinal Memory:\n";
    for (int i = 0; i < 100; i++)
    {
        cout << i << ": ";
        for (int j = 0; j < 4; j++)
            cout << M[i][j];
        cout << endl;
    }
    cout << "\n\n\n\n\n";
}

void EXECUTE()
{
    while (true)
    {

        for (int i = 0; i < 4; i++)
            IR[i] = M[IC][i];
        IC++;

        string inst = "";
        inst += IR[0];
        inst += IR[1];

        int addr = (IR[2] - '0') * 10 + (IR[3] - '0');

        if (inst == "GD")
        {
            char buffer[40];

            while (true)
            {
                if (!fin.getline(buffer, 40))
                    return;
                if (buffer[0] == '$' || buffer[0] == '\0')
                    continue;
                break;
            }

            int k = 0;
            for (int i = 0; i < 10; i++)
            {
                for (int j = 0; j < 4; j++)
                {
                    if (buffer[k] != '\0')
                        M[addr][j] = buffer[k++];
                    else
                        M[addr][j] = ' ';;
                }
                addr++;
            }
        }

        else if (inst == "PD")
        {
            bool stop = false;
            for (int i = 0; i < 10 && !stop ; i++)
            {
                for (int j = 0; j < 4; j++)
                {
                    if (M[addr][j] == '*')
                    {
                        stop = true;
                        break;
                    }
                    fout << M[addr][j];
                }
                addr++;
            }
            fout << endl;
        }

        else if (inst == "LR")
        {
            for (int i = 0; i < 4; i++)
                R[i] = M[addr][i];
        }

        else if (inst == "SR")
        {
            for (int i = 0; i < 4; i++)
                M[addr][i] = R[i];
        }

        else if (inst == "CR")
        {
            C = true;
            for (int i = 0; i < 4; i++)
            {
                if (R[i] != M[addr][i])
                {
                    C = false;
                    break;
                }
            }
        }

        else if (inst == "BT")
        {
            if (C == true )
                IC = addr;
        }

        else if (IR[0] == 'H')
        {
            fout << "\nProgram Halted\n\n";
            break;
        }
    }
}

int main()
{
    fin.open("input.txt");
    fout.open("output.txt");

    while (true)
    {
        bool jobLoaded = LOAD();
        if (!jobLoaded)
            break;

        EXECUTE();
        DISPLAY();
    }

    fin.close();
    fout.close();

    return 0;
}
