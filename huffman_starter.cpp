// ============================================================================
//  THE HUFFMAN TREASURE HUNT - starter file (C++17)
//  Pair: ______________________  &  ______________________
//  Pair Lightness  &  Jayden
//
//  Rule: decode every clue with YOUR OWN program. No AI, no online tools,
//        no other pair's code. The final message is opened live.
//
//  Build:  g++ -std=c++17 huffman_starter.cpp -o huff
//  Run:    ./huff 1 
//
//  Log who was DRIVER (typing) for each function, e.g.  // driver: Aline
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------- given ----
// Stage key: run this on your answer and show the number to your teacher.
const ll MOD = 1000000007LL;
ll checksum(const string& s) {
ll h = 0;
for (unsigned char b : s) h = (h * 131 + b) % MOD;
return h;
}

// Reads a whole file (text or binary) into a string of bytes.
string readFile(const string& path) {
ifstream in(path, ios::binary);
if (!in) { cerr << "Cannot open " << path << "\n"; exit(1); }
return string((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
}

// Splits a clue .txt file into its parts. A line starting with "# Part" starts
// a new part; other "#" lines are skipped. parts[0] = Part A, parts[1] = Part B ...
vector<string> partsOf(const string& path) {
istringstream in(readFile(path)); string line; vector<string> parts;
while (getline(in, line)) {
if (!line.empty() && line[0] == '#') {
if (line.find("Part") != string::npos) parts.push_back("");
continue;
}
if (parts.empty()) parts.push_back("");
parts.back() += line + "\n";
}
return parts;
}

// Keeps only the '0' and '1' characters (removes line breaks).
string onlyBits(const string& s) { string b; for (char c : s) if (c == '0' || c == '1') b += c; return b; }

// ------------------------------------------------------------ your code ----
// Design is YOUR decision. For each step, decide which data structures and
// helper functions you need, write them above, and return the step's answer
// (see "Your answer" in the handout). Reuse your earlier helpers - later steps
// are built from earlier ones. Be ready to explain WHY you chose each structure.

//our functions
bool cmp(pair<int, int> a, pair<int, int> b) {
    if (a.second == b.second)
        return a.first < b.first;
    return a.second > b.second;
}

string solveStep1() {
    string text = readFile("s1_text.txt");
    unordered_map<char, int> freq;

    for (char c : text) {
        freq[c]++;
    }
    vector<pair<int, int>> v;
    for (auto x : freq) {
        v.push_back({int(x.first), x.second});
    }
    sort(v.begin(), v.end(), cmp);
    string ans = "";
    for (auto x : v) {
        ans += char(x.first);
    }
    return ans;
}

string decode(string filename)  { 
    
   vector<string> parts = partsOf(filename);

    map<string, char> codes;

    istringstream ss(parts[0]);

    int ascii;
    string code;

    while (ss >> ascii >> code) {
        codes[code] = char(ascii);
    }

    string bits = onlyBits(parts[1]);

    string current = "";
    string answer = "";

    for (char bit : bits) {
        current += bit;

        if (codes.count(current)) {
            answer += codes[current];
            current = "";
        }
    }

    return answer;
} 

string solveStep2(){
    
return decode("s2_table.txt");
    
}
    
    
string solveStep3()  {
    return decode("clue1_codebook.txt");

    
}

string solveStep4() {
    string text = readFile("s4_queue.txt");
    istringstream ss(text);

    string line;
    getline(ss, line);

    priority_queue<pair<int, char>,vector<pair<int, char>>,greater<pair<int, char>>> pq;

    int num;
    char letter;

    while (ss >> num >> letter) {
        pq.push({num, letter});
    }

    string answer = "";

    while (!pq.empty()) {
        answer += pq.top().second;
        pq.pop();
    }

    return answer;
}


struct Node {
    int ascii;
    int freq;
    int id;
    Node* left;
    Node* right;
};

struct Compare {
    bool operator()(Node* a, Node* b) {
        if (a->freq == b->freq)
            return a->id > b->id;

        return a->freq > b->freq;
    }
};

Node* buildTree(map<int, int>& freq) {
    priority_queue<Node*, vector<Node*>, Compare> pq;

    int id = 0;

    for (auto x : freq) {
        Node* leaf = new Node{
            x.first, x.second, id++, nullptr, nullptr
        };

        pq.push(leaf);
    }

    while (pq.size() > 1) {
        Node* a = pq.top();
        pq.pop();

        Node* b = pq.top();
        pq.pop();

        Node* parent = new Node{
            -1, a->freq + b->freq, id++, a, b
        };

        pq.push(parent);
    }

    return pq.top();
}

void generateCodes(Node* root, string code,
                   map<int, string>& codes) {

    if (root->left == nullptr && root->right == nullptr) {
        codes[root->ascii] = code;
        return;
    }

    generateCodes(root->left, code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}

string solveStep5() {
    string text = readFile("s5_freq.txt");
    istringstream ss(text);

    string line;
    getline(ss, line);

    map<int, int> freq;

    int ascii, frequency;

    while (ss >> ascii >> frequency) {
        freq[ascii] = frequency;
    }

    Node* root = buildTree(freq);

    map<int, string> codes;

    generateCodes(root, "", codes);

    string answer = "";

    for (auto x : codes) {
        answer += x.second;
    }

    return answer;
}
string solveStep6() {
    vector<string> parts = partsOf("clue2_frequency_scroll.txt");

    map<int, int> freq;
    istringstream ss(parts[0]);

    int ascii, frequency;

    while (ss >> ascii >> frequency) {
        freq[ascii] = frequency;
    }

    Node* root = buildTree(freq);

    map<int, string> codes;
    generateCodes(root, "", codes);

    map<string, char> reversed;

    for (auto x : codes) {
        reversed[x.second] = char(x.first);
    }

    string bits = onlyBits(parts[1]);

    string current = "";
    string answer = "";

    for (char bit : bits) {
        current += bit;

        if (reversed.count(current)) {
            answer += reversed[current];
            current = "";
        }
    }

    return answer;
}

string serializeTree(Node* root) {
    if (root == nullptr) {
        return "";
    }

    if (root->left == nullptr && root->right == nullptr) {
        return "1" + bitset<8>(root->ascii).to_string();
    }

    return "0"
        + serializeTree(root->left)
        + serializeTree(root->right);
}

string solveStep7() {
    string text = readFile("s7_freq.txt");
    istringstream ss(text);

    map<int, int> freq;
    string line;
    int ascii, frequency;

    while (getline(ss, line)) {
        istringstream row(line);

        if (row >> ascii >> frequency) {
            freq[ascii] = frequency;
        }
    }

    if (freq.empty()) {
        return "";
    }

    Node* root = buildTree(freq);

    return serializeTree(root);
}

Node* deserializeTree(const string& bits, int& pos) {
    if (pos >= bits.size()) {
        throw runtime_error("Incomplete tree");
    }

    char marker = bits[pos];
    pos++;

    if (marker == '1') {
        if (pos + 8 > bits.size()) {
            throw runtime_error("Incomplete leaf");
        }

        string binary = bits.substr(pos, 8);

        int ascii = stoi(binary, nullptr, 2);

        pos += 8;

        return new Node{
            ascii, 0, -1, nullptr, nullptr
        };
    }

    Node* left = deserializeTree(bits, pos);
    Node* right = deserializeTree(bits, pos);

    return new Node{
        -1, 0, -1, left, right
    };
}

string decodeTree(Node* root, string bits, int total) {
    string answer = "";

    if (root == nullptr || total == 0) {
        return answer;
    }

    if (root->left == nullptr && root->right == nullptr) {
        return string(total, char(root->ascii));
    }

    Node* current = root;

    for (char bit : bits) {
        if (bit == '0') {
            current = current->left;
        } else {
            current = current->right;
        }

        if (current->left == nullptr &&
            current->right == nullptr) {

            answer += char(current->ascii);
            current = root;

            if (answer.size() == total) {
                break;
            }
        }
    }

    return answer;
}

string solveStep8() {
    vector<string> parts = partsOf("clue3_tree_map.txt");

    string treeBits = onlyBits(parts[0]);

    int total = stoi(parts[1]);

    string messageBits = onlyBits(parts[2]);

    int pos = 0;

    Node* root = deserializeTree(treeBits, pos);

    return decodeTree(root, messageBits, total);
}


string solveStep9()  { /* s9_bits.txt            */ return ""; }
string solveStep10() { /* clue4_sealed_box.huff  (in clue4.zip) */ return ""; }
string solveStep11() { /* clue5_last_lock.huff   (in clue5.zip) */ return ""; }
string solveStep12() { /* s12_input.txt -> also save your file as s12.huff */ return ""; }

// ----------------------------------------------------------------- main ----
// Run:  ./huff 3     -> prints step 3's answer and its stage key
int main(int argc, char** argv) {
if (argc < 2) { cout << "Usage: ./huff <step 1-12>\n"; return 0; }
int step = atoi(argv[1]);
string answer;
switch (step) {
case 1: answer = solveStep1(); break;   case 2: answer = solveStep2(); break;
case 3: answer = solveStep3(); break;   case 4: answer = solveStep4(); break;
case 5: answer = solveStep5(); break;   case 6: answer = solveStep6(); break;
case 7: answer = solveStep7(); break;   case 8: answer = solveStep8(); break;
case 9: answer = solveStep9(); break;   case 10: answer = solveStep10(); break;
case 11: answer = solveStep11(); break; case 12: answer = solveStep12(); break;
default: cout << "Steps are 1-12\n"; return 0;
}
cout << "Step " << step << " answer:\n" << answer << "\n";
cout << "Stage key: " << checksum(answer) << "  (last two digits: " << checksum(answer) % 100 << ")\n";
return 0;
}
