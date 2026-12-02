#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <limits>
using namespace std;

// ---------------- AVL tree (posts sorted by time of creation) ----------------
struct node {
    long long time;     // creation timestamp (key)
    string post;
    node* left;
    node* right;
    int height;

    node(long long t, const string& content)
        : time(t), post(content), left(nullptr), right(nullptr), height(1) {}
};

struct tree {
    node* root = nullptr;

    tree() = default;
    tree(const tree&) = delete;            // owns raw pointers, so no copies
    tree& operator=(const tree&) = delete;
    ~tree() { destroy(root); }

    void destroy(node* r) {
        if (!r) return;
        destroy(r->left);
        destroy(r->right);
        delete r;
    }

    int height(node* r) { return r ? r->height : 0; }

    int balanceFactor(node* r) { return r ? height(r->left) - height(r->right) : 0; }

    void update(node* r) { r->height = max(height(r->left), height(r->right)) + 1; }

    node* rightRotate(node* y) {
        node* x = y->left;
        node* T2 = x->right;
        x->right = y;
        y->left = T2;
        update(y);
        update(x);
        return x;
    }

    node* leftRotate(node* x) {
        node* y = x->right;
        node* T2 = y->left;
        y->left = x;
        x->right = T2;
        update(x);
        update(y);
        return y;
    }

    // standard AVL insert keyed on timestamp: O(log N)
    node* insert(node* r, long long t, const string& content) {
        if (!r) return new node(t, content);
        if (t < r->time) r->left = insert(r->left, t, content);
        else             r->right = insert(r->right, t, content);

        update(r);
        int balance = balanceFactor(r);

        if (balance > 1 && t < r->left->time)  return rightRotate(r);           // LL
        if (balance < -1 && t >= r->right->time) return leftRotate(r);          // RR
        if (balance > 1) { r->left = leftRotate(r->left); return rightRotate(r); }    // LR
        if (balance < -1) { r->right = rightRotate(r->right); return leftRotate(r); } // RL
        return r;
    }

    void insert(long long t, const string& content) { root = insert(root, t, content); }

    // reverse inorder = newest first; stops after n posts (n = -1 means all)
    void reverseInorder(node* r, vector<string>& out, int n) {
        if (!r || (n != -1 && (int)out.size() >= n)) return;
        reverseInorder(r->right, out, n);
        if (n != -1 && (int)out.size() >= n) return;
        out.push_back(r->post);
        reverseInorder(r->left, out, n);
    }
};

// ---------------- User (graph vertex) ----------------
struct user {
    string username;
    vector<string> friends;   // adjacency list
    tree posts;

    explicit user(const string& name) : username(name) {}
};

unordered_map<string, user> users;
long long globalTime = 0;

// ---------------- Helpers ----------------
void lowercase(string& str) {
    transform(str.begin(), str.end(), str.begin(),
              [](unsigned char c) { return tolower(c); });
}

bool exists(const string& name) { return users.find(name) != users.end(); }

bool areFriends(const string& a, const string& b) {
    const vector<string>& f = users.at(a).friends;
    return find(f.begin(), f.end(), b) != f.end();
}

// ---------------- SocialNet ----------------
class SocialNet {
public:
    void ADD_USER(string name) {
        lowercase(name);
        if (exists(name)) {
            cout << "User already exists: " << name << "\n";
            return;
        }
        users.try_emplace(name, name);
    }

    void ADD_FRIEND(string a, string b) {
        lowercase(a);
        lowercase(b);
        if (!exists(a) || !exists(b)) { cout << "User not found\n"; return; }
        if (a == b)                   { cout << "Cannot befriend yourself\n"; return; }
        if (areFriends(a, b))         { cout << "Already friends\n"; return; }
        users.at(a).friends.push_back(b);
        users.at(b).friends.push_back(a);
    }

    void LIST_FRIENDS(string name) {
        lowercase(name);
        if (!exists(name)) { cout << "User not found\n"; return; }
        vector<string> list = users.at(name).friends;
        sort(list.begin(), list.end());
        printLine(list);
    }

    void SUGGEST_FRIENDS(string name, int n) {
        lowercase(name);
        if (!exists(name)) { cout << "User not found\n"; return; }
        if (n <= 0) return;   // N = 0: output nothing

        const vector<string>& dost = users.at(name).friends;
        unordered_set<string> isFriend(dost.begin(), dost.end());

        // count mutual friends of every friend-of-friend
        unordered_map<string, int> mutualCount;
        for (const string& f : dost)
            for (const string& ff : users.at(f).friends)
                if (ff != name && !isFriend.count(ff))
                    mutualCount[ff]++;

        vector<pair<int, string>> cand;
        for (auto& it : mutualCount) cand.push_back({it.second, it.first});

        sort(cand.begin(), cand.end(), [](const pair<int, string>& a, const pair<int, string>& b) {
            if (a.first != b.first) return a.first > b.first;  // more mutuals first
            return a.second < b.second;                         // then alphabetical
        });

        vector<string> result;
        for (int i = 0; i < (int)cand.size() && i < n; i++) result.push_back(cand[i].second);
        printLine(result);
    }

    void DEGREES_OF_SEPARATION(string a, string b) {
        lowercase(a);
        lowercase(b);
        if (!exists(a) || !exists(b)) { cout << "User not found\n"; return; }
        if (a == b) { cout << 0 << "\n"; return; }

        unordered_set<string> visited{a};
        queue<pair<string, int>> kyu;
        kyu.push({a, 0});

        while (!kyu.empty()) {
            auto [curr, len] = kyu.front();
            kyu.pop();
            for (const string& nb : users.at(curr).friends) {
                if (visited.count(nb)) continue;
                if (nb == b) { cout << len + 1 << "\n"; return; }
                visited.insert(nb);
                kyu.push({nb, len + 1});
            }
        }
        cout << -1 << "\n";
    }

    void ADD_POST(string name, string content) {
        lowercase(name);
        lowercase(content);
        if (!exists(name)) { cout << "User not found\n"; return; }
        users.at(name).posts.insert(++globalTime, content);
    }

    void OUTPUT_POSTS(string name, int n) {
        lowercase(name);
        if (!exists(name)) { cout << "User not found\n"; return; }
        if (n == 0 || n < -1) return;
        vector<string> out;
        tree& t = users.at(name).posts;
        t.reverseInorder(t.root, out, n);
        for (const string& p : out) cout << p << "\n";
    }

private:
    void printLine(const vector<string>& v) {
        for (size_t i = 0; i < v.size(); i++) cout << (i ? " " : "") << v[i];
        cout << "\n";
    }
};

// ---------------- Main ----------------
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    SocialNet network;
    string command;

    while (cin >> command) {
        if (command == "ADD_USER") {
            string u; cin >> u;
            network.ADD_USER(u);
        }
        else if (command == "ADD_FRIEND") {
            string u, v; cin >> u >> v;
            network.ADD_FRIEND(u, v);
        }
        else if (command == "LIST_FRIENDS") {
            string u; cin >> u;
            network.LIST_FRIENDS(u);
        }
        else if (command == "SUGGEST_FRIENDS") {
            string u; int n;
            cin >> u >> n;
            network.SUGGEST_FRIENDS(u, n);
        }
        else if (command == "DEGREES_OF_SEPARATION") {
            string u, v; cin >> u >> v;
            network.DEGREES_OF_SEPARATION(u, v);
        }
        else if (command == "ADD_POST") {
            string u, rest;
            cin >> u;
            getline(cin, rest);   // rest of the SAME line holds the post
            size_t first = rest.find('"'), last = rest.rfind('"');
            string content;
            if (first != string::npos && last > first)
                content = rest.substr(first + 1, last - first - 1);
            else {   // no quotes: take trimmed remainder
                size_t s = rest.find_first_not_of(" \t\r");
                size_t e = rest.find_last_not_of(" \t\r");
                content = (s == string::npos) ? "" : rest.substr(s, e - s + 1);
            }
            network.ADD_POST(u, content);
        }
        else if (command == "OUTPUT_POSTS") {
            string u; int n;
            cin >> u >> n;
            network.OUTPUT_POSTS(u, n);
        }
        else if (command == "EXIT") {
            break;
        }
        else {
            cout << "Invalid command\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (cin.fail() && !cin.eof()) {   // e.g. non-integer N
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input\n";
        }
    }
    return 0;
}
