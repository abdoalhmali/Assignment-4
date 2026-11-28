#include <iostream>
#include <chrono>
using namespace std;

const int N = 4;

struct Stats {
    int nodes = 0;
    int backs = 0;
    int tries = 0;
};

class Domain {
public:
    char val[3] = {'A', 'B', 'C'};
    int size = 3;
};

class Variable {
public:
    Domain dom;
};

class Constraint {
public:
    bool check(char a[], int test) {
        if (a[0] != '-' && a[0] == a[1])
            return false;

        if (a[2] == 'C' && a[3] == 'C')
            return false;

        if (test == 0 && a[3] == 'C')
            return false;

        if (test > 0 && a[3] != '-' && a[3] != 'C')
            return false;

        if (test == 2 && a[2] != '-' && a[2] != 'C')
            return false;

        return true;
    }
};

class CSP {
public:
    Variable vm[N];
    Constraint rule;
    int test;

    CSP(int t) {
        test = t;
        if (test == 0)
            vm[3].dom.size = 2;
        else {
            vm[3].dom.val[0] = 'C';
            vm[3].dom.size = 1;
        }
        if (test == 2) {
            vm[2].dom.val[0] = 'C';
            vm[2].dom.size = 1;
        }
    }

    bool valid(char a[]) {
        return rule.check(a, test);
    }
};

class Solver {
public:
    Stats s;
    char a[N];
    bool fast;

    int select_var(Domain d[]) {
        int x = -1;
        for (int i = 0; i < N; i++) {
            if (a[i] != '-')
                continue;
            if (!fast)
                return i;
            if (x == -1 || d[i].size < d[x].size)
                x = i;
        }
        return x;
    }

    bool forward_check(CSP &p, Domain d[]) {
        for (int i = 0; i < N; i++) {
            if (a[i] != '-')
                continue;
            int k = 0;
            for (int j = 0; j < d[i].size; j++) {
                a[i] = d[i].val[j];
                if (p.valid(a)) {
                    d[i].val[k] = a[i];
                    k++;
                }
            }
            a[i] = '-';
            d[i].size = k;
            if (k == 0)
                return false;
        }
        return true;
    }

    bool search(CSP &p, Domain d[]) {
        s.nodes++;
        int x = select_var(d);
        if (x == -1)
            return p.valid(a);

        for (int i = 0; i < d[x].size; i++) {
            s.tries++;
            a[x] = d[x].val[i];
            if (p.valid(a)) {
                Domain next[N];
                for (int j = 0; j < N; j++)
                    next[j] = d[j];
                if (!fast || forward_check(p, next)) {
                    if (search(p, next))
                        return true;
                }
                s.backs++;
            }
            a[x] = '-';
        }
        return false;
    }

    bool solve(CSP &p, bool mode) {
        fast = mode;
        s = Stats();
        Domain d[N];
        for (int i = 0; i < N; i++) {
            a[i] = '-';
            d[i] = p.vm[i].dom;
        }
        return search(p, d);
    }
};

int main() {
    for (int test = 0; test < 3; test++) {
        CSP p(test);
        for (int mode = 0; mode < 2; mode++) {
            Solver sol;
            chrono::steady_clock::time_point start, end;
            start = chrono::steady_clock::now();
            bool ok = sol.solve(p, mode == 1);
            end = chrono::steady_clock::now();
            double time = chrono::duration<double, micro>(end - start).count();

            cout << "\nTest " << test << endl;
            if (mode == 0)
                cout << "Backtracking\n";
            else
                cout << "MRV + FC\n";
            if (ok) {
                for (int i = 0; i < N; i++)
                    cout << "VM" << i + 1 << " = " << sol.a[i] << endl;
            } else
                cout << "No solution\n";
            cout << "Nodes: " << sol.s.nodes << endl;
            cout << "Backtracks: " << sol.s.backs << endl;
            cout << "Tries: " << sol.s.tries << endl;
            cout << "Time (us): " << time << endl;
        }
    }
    return 0;
}
