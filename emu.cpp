// Prashant Raj
// 2401CS04

#include <bits/stdc++.h>
using namespace std;

const int MEMSIZE = 1 << 20;

vector<int> memory(MEMSIZE, 0);

int A = 0;
int B = 0;
int PC = 0;
int SP = MEMSIZE - 1;

bool running = true;
bool traceMode = false;

long long instructionCount = 0;
const long long LIMIT = 10000000;

/* ---------- Load Program ---------- */

void loadProgram(string filename)
{
    ifstream file(filename, ios::binary);

    if (!file)
    {
        cout << "Cannot open object file\n";
        exit(1);
    }

    int value;
    int index = 0;

    while (file.read((char *)&value, sizeof(int)))
    {
        memory[index++] = value;
    }

    cout << "Program loaded (" << index << " words)\n";
}

/* ---------- Safe Memory Access ---------- */

int readMemory(int addr)
{
    if (addr < 0 || addr >= MEMSIZE)
    {
        cout << "Memory access violation at " << addr << "\n";
        running = false;
        return 0;
    }

    return memory[addr];
}

void writeMemory(int addr, int value)
{
    if (addr < 0 || addr >= MEMSIZE)
    {
        cout << "Memory access violation at " << addr << "\n";
        running = false;
        return;
    }

    memory[addr] = value;
}

/* ---------- Execute Instruction ---------- */

void executeStep()
{
    int instruction = readMemory(PC);

    int opcode = instruction & 0xFF;
    int operand = instruction >> 8;

    /* sign extension */
    if (operand & 0x800000)
        operand |= 0xFF000000;

    PC++;
    instructionCount++;

    if (traceMode)
    {
        cout << "PC=" << PC - 1
             << " OP=" << opcode
             << " OPERAND=" << operand
             << " A=" << A
             << " B=" << B
             << " SP=" << SP
             << "\n";
    }

    switch (opcode)
    {
    case 0: // ldc
        B = A;
        A = operand;
        break;

    case 1: // adc
        A = A + operand;
        break;

    case 2: // ldl
        B = A;
        A = readMemory(SP + operand);
        break;

    case 3: // stl
        writeMemory(SP + operand, A);
        A = B;
        break;

    case 4: // ldnl
        A = readMemory(A + operand);
        break;

    case 5: // stnl
        writeMemory(A + operand, B);
        break;

    case 6: // add
        A = B + A;
        break;

    case 7: // sub
        A = B - A;
        break;

    case 8: // shl
        A = B << A;
        break;

    case 9: // shr
        A = B >> A;
        break;

    case 10: // adj
        SP = SP + operand;
        break;

    case 11: // a2sp
        SP = A;
        A = B;
        break;

    case 12: // sp2a
        B = A;
        A = SP;
        break;

    case 13: // call
        B = A;
        A = PC;
        PC = PC + operand;
        break;

    case 14: // return
        PC = A;
        A = B;
        break;

    case 15: // brz
        if (A == 0)
            PC = PC + operand;
        break;

    case 16: // brlz
        if (A < 0)
            PC = PC + operand;
        break;

    case 17: // br
        PC = PC + operand;
        break;

    case 18: // HALT
        cout << "HALT encountered\n";
        running = false;
        break;

    default:
        cout << "Invalid opcode " << opcode << " at PC " << PC - 1 << "\n";
        running = false;
    }
}

/* ---------- Register Dump ---------- */

void dumpRegisters()
{
    cout << "\nRegisters\n";
    cout << "A  = " << A << "\n";
    cout << "B  = " << B << "\n";
    cout << "PC = " << PC << "\n";
    cout << "SP = " << SP << "\n";
}

/* ---------- Memory Dump ---------- */

void dumpMemory(int limit)
{
    cout << "\nMemory Dump\n";

    for (int i = 0; i < limit; i++)
    {
        cout << setw(6) << setfill('0') << i << " : "
             << hex << setw(8) << setfill('0') << memory[i]
             << dec << "\n";
    }
}

/* ---------- Interactive Debug ---------- */

void debugger()
{
    int choice;

    while (true)
    {
        cout << "\nDebugger Menu\n";
        cout << "1 Run program\n";
        cout << "2 Step execution\n";
        cout << "3 Toggle trace\n";
        cout << "4 Show registers\n";
        cout << "5 Memory dump\n";
        cout << "6 Exit\n";

        cin >> choice;

        if (choice == 1)
        {
            while (running)
            {
                executeStep();

                if (instructionCount > LIMIT)
                {
                    cout << "WARNING :Execution stopped (possible infinite loop)\n";
                    break;
                }
            }

            break;
        }

        if (choice == 2)
        {
            executeStep();
        }

        if (choice == 3)
        {
            traceMode = !traceMode;

            cout << "Trace mode "
                 << (traceMode ? "ON\n" : "OFF\n");
        }

        if (choice == 4)
        {
            dumpRegisters();
        }

        if (choice == 5)
        {
            int limit;
            cout << "Dump how many words? ";
            cin >> limit;
            dumpMemory(limit);
        }

        if (choice == 6)
        {
            break;
        }
    }
}

/* ---------- Main ---------- */

int main()
{
    string file;

    cout << "Enter object file (.o): ";
    cin >> file;

    loadProgram(file);

    debugger();

    dumpRegisters();

    cout << "\nTotal instructions executed: "
         << instructionCount << "\n";

    cout << "\nExecution finished\n";

    return 0;
}