// Prashant Raj
// 2401CS04

#include <bits/stdc++.h>
using namespace std;

/* ---------------- GLOBAL DATA ---------------- */

vector<string> srcLines;
vector<string> opList;
vector<string> argList;
vector<string> labelList;
vector<string> originalLines;
vector<string> errorMessages;

map<string, pair<int, int>> instMap;
map<string, int> labelAddr;

int programCounter = 0;
int errorFlag = 0;
int haltSeen = 0;

/* ---------------- TRIM FUNCTIONS ---------------- */

string trimLeft(string s)
{
    while (!s.empty() && isspace(s.front()))
        s.erase(s.begin());
    return s;
}

string trimRight(string s)
{
    while (!s.empty() && isspace(s.back()))
        s.pop_back();
    return s;
}

string trim(string s)
{
    return trimRight(trimLeft(s));
}

/* ---------------- BINARY HELPERS ---------------- */

int binaryToDecimal(string b)
{
    int result = 0, mul = 1;

    for (int i = b.size() - 1; i >= 2; i--)
    {
        result += (b[i] - '0') * mul;
        mul *= 2;
    }

    return result;
}

string decToBinary8(int x)
{
    string r = "";

    for (int i = 0; i < 8; i++)
    {
        r = char('0' + (x & 1)) + r;
        x >>= 1;
    }

    return r;
}

string decToBinary24(int x)
{
    string r = "";

    for (int i = 0; i < 24; i++)
    {
        r = char('0' + (x & 1)) + r;
        x >>= 1;
    }

    return r;
}

/* ---------------- HEX HELPERS ---------------- */

string toHex6(int x)
{
    stringstream ss;
    ss << hex << setw(6) << setfill('0') << (x & 0xFFFFFF);
    return ss.str();
}

string toHex8(int x)
{
    stringstream ss;
    ss << hex << setw(8) << setfill('0') << x;
    return ss.str();
}

/* ---------------- NUMBER CHECK ---------------- */
bool isNumber(string s)
{
    if(s.empty()) return false;

    int i = 0;

    if(s[0]=='+' || s[0]=='-')
        i++;

    if(i >= s.size()) return false;

    if(i+1 < s.size())
    {
        if(s[i]=='0' && (s[i+1]=='x' || s[i+1]=='X')) return true;
        if(s[i]=='0' && (s[i+1]=='b' || s[i+1]=='B')) return true;
        if(s[i]=='0' && (s[i+1]=='o' || s[i+1]=='O')) return true;
    }

    for(; i<s.size(); i++)
        if(!isdigit(s[i]))
            return false;

    return true;
}

int parseNumber(string s)
{
    int sign = 1;

    if(s[0]=='+')
        s = s.substr(1);

    else if(s[0]=='-')
    {
        sign = -1;
        s = s.substr(1);
    }

    if(s.rfind("0x",0)==0 || s.rfind("0X",0)==0)
        return sign * stoi(s,nullptr,16);

    if(s.rfind("0b",0)==0 || s.rfind("0B",0)==0)
        return sign * binaryToDecimal(s);

    if(s.rfind("0o",0)==0 || s.rfind("0O",0)==0)
        return sign * stoi(s.substr(2),nullptr,8);

    return sign * stoi(s);
}

/* ---------------- REMOVE COMMENTS ---------------- */

string removeComment(string line)
{
    int pos = line.find(';');

    if (pos != string::npos)
        line = line.substr(0, pos);

    return trim(line);
}

/* ---------------- LOAD FILE ---------------- */
void loadFile(string fname)
{
    ifstream fin(fname);

    if (!fin)
    {
        cout << "Cannot open file\n";
        exit(1);
    }

    string line;

    while (getline(fin, line))
    {
        originalLines.push_back(line);

        string clean = removeComment(line);

        if (!clean.empty())
            srcLines.push_back(clean);
        else
            srcLines.push_back("");
    }
}

/* ---------------- INSTRUCTION TABLE ---------------- */

void initInstructions()
{
    instMap["data"] = {-1, 1};
    instMap["SET"] = {-2, 1};

    instMap["ldc"] = {0, 1};
    instMap["adc"] = {1, 1};
    instMap["ldl"] = {2, 2};
    instMap["stl"] = {3, 2};
    instMap["ldnl"] = {4, 2};
    instMap["stnl"] = {5, 2};

    instMap["add"] = {6, 0};
    instMap["sub"] = {7, 0};
    instMap["shl"] = {8, 0};
    instMap["shr"] = {9, 0};

    instMap["adj"] = {10, 1};
    instMap["a2sp"] = {11, 0};
    instMap["sp2a"] = {12, 0};

    instMap["call"] = {13, 2};
    instMap["return"] = {14, 0};

    instMap["brz"] = {15, 2};
    instMap["brlz"] = {16, 2};
    instMap["br"] = {17, 2};

    instMap["HALT"] = {18, 0};
}

/* ---------------- PASS 1 : PARSE ---------------- */

void parseLines()
{
    for (int i = 0; i < srcLines.size(); i++)
    {
        string line = srcLines[i];

        string label = "", opcode = "", operand = "";

        int pos = line.find(':');

        if (pos != string::npos)
        {
            label = line.substr(0, pos);
            label = trim(label);

            if (labelAddr.find(label) != labelAddr.end())
            {
                string err = "Error: Duplicate label '" + label + "' at line " + to_string(i + 1);
                cout << err << endl;
                errorMessages.push_back(err);
                errorFlag = 1;
            }

            labelAddr[label] = programCounter;

            line = line.substr(pos + 1);
        }

        stringstream ss(line);

        ss >> opcode;
        ss >> operand;

        labelList.push_back(label);
        opList.push_back(opcode);
        argList.push_back(operand);

        if (!opcode.empty())
            programCounter++;
    }
}

/* ---------------- PASS 2 : GENERATE FILES ---------------- */

void generateFiles(string base)
{
    ofstream lst(base + ".lst");
    ofstream obj(base + ".o", ios::binary);

    int pc = 0;

    for (int i = 0; i < opList.size(); i++)
    {
        string op = opList[i];
        string arg = argList[i];

        if (op.empty())
            continue;

        if (instMap.find(op) == instMap.end())
        {
            string err = "Error: Invalid instruction '" + op + "' at line " + to_string(i + 1);
            cout << err << endl;
            errorMessages.push_back(err);
            errorFlag = 1;
            continue;
        }

        int opcode = instMap[op].first;
        int type = instMap[op].second;

        int operand = 0;

        if (type == 0 && arg != "")
        {
            string err = "Error: Unexpected operand at line " + to_string(i + 1);
            cout << err << endl;
            errorMessages.push_back(err);
            continue;
        }

        if (type != 0 && arg == "")
        {
            string err = "Error: Missing operand at line " + to_string(i + 1);
            cout << err << endl;
            errorMessages.push_back(err);
            continue;
        }

        if (type != 0)
        {
            if (isNumber(arg))
                operand = parseNumber(arg);
            else
            {
                if (labelAddr.find(arg) == labelAddr.end())
                {
                    string err = "Error: Undefined label '" + arg + "' at line " + to_string(i + 1);
                    cout << err << endl;
                    errorMessages.push_back(err);
                    continue;
                }

                operand = labelAddr[arg] - pc - 1;
            }
        }

        if (op == "HALT")
            haltSeen = 1;

        int machine;

        if (op == "data")
            machine = operand;
        else
            machine = (operand << 8) | opcode;

        obj.write((char *)&machine, sizeof(int));

        lst << setw(8) << setfill('0') << hex << pc << " "
            << setw(8) << setfill('0') << machine << " "
            << originalLines[i] << "\n";

        pc++;
    }

    if (!haltSeen)
        cout << "Warning: HALT instruction missing\n";

    if (!errorFlag)
        cout << "Assembly successful\n";
    else
        cout << "Assembly finished with errors\n";
}
// error log
void writeErrorLog(string base)
{
    ofstream log(base + ".log");

    if (errorMessages.empty())
    {
        log << "No errors found\n";
        return;
    }

    for (string &e : errorMessages)
        log << e << endl;
}

/* ---------------- MAIN ---------------- */

int main()
{
    string file;

    cout << "Enter assembly file: ";
    cin >> file;

    string base = file.substr(0, file.find('.'));

    loadFile(file);

    initInstructions();

    parseLines();

    generateFiles(base);

    writeErrorLog(base);

    return 0;
}