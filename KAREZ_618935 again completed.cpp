#include <iostream>
#include <iomanip>
using namespace std;

const int MAXN = 30;
const int MAXR = 30;
const int MAXC = 30;
const int MAXE = 100;
const int MAXB = 900;
const long long SIGMOD = 1000000007LL;
const long long WALKMOD = 1000003LL;
const int MAXMAT = 10;
const char STUDENT_NAME[] = "Abdul Moiz Shah Bukhari";
const char CMS_TEXT[] = "618935";

// Prints the part heading together with the student's name and CMS ID.
void printPartHeader(int part, const char title[]) {
    cout << "PART " << part << ": " << title << "\n";
    cout << "STUDENT: " << STUDENT_NAME << " | CMS ID: " << CMS_TEXT << "\n";
}

// Adds one non-negative value to the rolling signature.
void addSig(long long &s, long long x) {
    s = (s * 31 + x) % SIGMOD;
}

// Calculates all personal parameters from the six-digit ID.
void getParams(int id, int &N, int &PCT, int &VAR, int &M, int &Q,
               int &R, int &C, int &SM, int &DIR, int &KW, int &KB,
               int &NR, int &K) {
    N = 12 + id % 7;
    PCT = 40 + id % 31;
    VAR = id % 2;
    M = 10 + id % 6;
    Q = 12000 + 500 * (id % 13);
    R = 12 + id % 5;
    C = 16 + (id / 10) % 7;
    SM = 5 + (id / 100) % 3;
    DIR = id % 8;
    KW = 2 + (id / 1000) % 3;
    KB = 3 + (id / 10000) % 4;
    NR = 6 + (id / 7) % 3;
    K = 20 + id % 11;
}

// Prints the personal parameters and their signature.
void paramsPart(int id, int show, long long &sig) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    getParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    sig = 0;
    addSig(sig, N); addSig(sig, PCT); addSig(sig, VAR); addSig(sig, M);
    addSig(sig, Q); addSig(sig, R); addSig(sig, C); addSig(sig, SM);
    addSig(sig, DIR); addSig(sig, KW); addSig(sig, KB); addSig(sig, NR); addSig(sig, K);
    if (show) {
        printPartHeader(0, "PERSONAL PARAMETERS");
        cout << "ID=" << id << " N=" << N << " PCT=" << PCT << " VAR=" << VAR
             << " M=" << M << " Q=" << Q << " R=" << R << " C=" << C
             << " SM=" << SM << " DIR=" << DIR << " KW=" << KW
             << " KB=" << KB << " NR=" << NR << " K=" << K << "\n";
        cout << "P0 SIGNATURE = " << sig << "\n\n";
    }
}

// Advances the deterministic random-number generator by one step.
long long nextRandom(long long &state) {
    state = (state * 48271LL) % 2147483647LL;
    return state;
}

// Returns a deterministic random integer in the inclusive range.
int rnd(long long &state, int lo, int hi) {
    return lo + (int)(nextRandom(state) % (hi - lo + 1));
}

// Starts a random stream for one assignment part and warms it up.
void startPart(long long &state, int id, int part) {
    state = (long long)id * 10 + part;
    for (int i = 0; i < 10; i++) nextRandom(state);
}

// Converts the internal type number to its printed letter.
char typeLetter(int t) {
    if (t == 1) return 'H';
    if (t == 2) return 'S';
    if (t == 3) return 'R';
    return 'F';
}

// Checks whether a generated mohalla code already exists.
int duplicateCode(char codes[][7], int count, char a, char b, int num) {
    char temp[7];
    temp[0] = a; temp[1] = b; temp[2] = '-';
    temp[3] = (char)('0' + num / 100);
    temp[4] = (char)('0' + (num / 10) % 10);
    temp[5] = (char)('0' + num % 10); temp[6] = '\0';
    for (int i = 0; i < count; i++) {
        int same = 1;
        for (int j = 0; j < 6; j++) if (codes[i][j] != temp[j]) same = 0;
        if (same) return 1;
    }
    return 0;
}

// Generates every mohalla and returns its demand, location and signature.
void makePeople(int id, int N, int type[], int size[], long long demand[],
                char codes[][7], int lr[], int lc[], long long &total,
                long long &sig) {
    long long state;
    startPart(state, id, 1);
    total = 0; sig = 0;
    for (int i = 0; i < N; i++) {
        int t = rnd(state, 1, 100);
        if (t <= 8) type[i] = 1;
        else if (t <= 20) type[i] = 2;
        else if (t <= 40) type[i] = 4;
        else type[i] = 3;
        int lo = 50, hi = 400, rate = 120;
        if (type[i] == 2) { lo = 200; hi = 1500; rate = 20; }
        if (type[i] == 3) { lo = 300; hi = 6000; rate = 75; }
        if (type[i] == 4) { lo = 5; hi = 60; rate = 3000; }
        size[i] = rnd(state, lo, hi);
        char a, b;
        int num;
        do {
            a = (char)('A' + rnd(state, 0, 25));
            b = (char)('A' + rnd(state, 0, 25));
            num = rnd(state, 100, 999);
        } while (duplicateCode(codes, i, a, b, num));
        codes[i][0] = a; codes[i][1] = b; codes[i][2] = '-';
        codes[i][3] = (char)('0' + num / 100);
        codes[i][4] = (char)('0' + (num / 10) % 10);
        codes[i][5] = (char)('0' + num % 10); codes[i][6] = '\0';
        lr[i] = rnd(state, 0, 99);
        lc[i] = rnd(state, 0, 99);
        demand[i] = (long long)size[i] * rate;
        total += demand[i];
        addSig(sig, type[i]); addSig(sig, size[i]);
        for (int j = 0; j < 6; j++) addSig(sig, (unsigned char)codes[i][j]);
        addSig(sig, lr[i]); addSig(sig, lc[i]); addSig(sig, demand[i]);
    }
    addSig(sig, total);
}

// Prints Part 1 and optionally returns all generated mohalla arrays.
void peoplePart(int id, int show, long long &sig, int &Nout,
                int type[], int size[], long long demand[], char codes[][7],
                int lr[], int lc[], long long &total) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    getParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    Nout = N;
    makePeople(id, N, type, size, demand, codes, lr, lc, total, sig);
    if (!show) return;
    printPartHeader(1, "PEOPLE OF THE VALLEY");
    cout << "No  Code   Type  Size  Demand  Location\n";
    for (int i = 0; i < N; i++)
        cout << setw(2) << i + 1 << "  " << codes[i] << "   " << typeLetter(type[i])
             << "   " << size[i] << "   " << demand[i] << "   (" << lr[i] << "," << lc[i] << ")\n";
    int count[5] = {0,0,0,0,0};
    long long sums[5] = {0,0,0,0,0};
    int order[4] = {1,2,3,4};
    for (int i = 0; i < N; i++) { count[type[i]]++; sums[type[i]] += demand[i]; }
    cout << "TYPE SUMMARY (H, S, R, F)\n";
    for (int j = 0; j < 4; j++) {
        int t = order[j];
        cout << typeLetter(t) << ": count=" << count[t] << " demand=" << sums[t] << "\n";
    }
    cout << "TOTAL DEMAND D = " << total << "\n";
    cout << "P1 SIGNATURE = " << sig << "\n\n";
}

// Decides whether mohalla a must appear before mohalla b in Policy A.
int priorityBefore(int a, int b, int type[], long long demand[], int VAR) {
    if (type[a] != type[b]) return type[a] < type[b];
    if (demand[a] != demand[b]) {
        if (VAR == 0) return demand[a] < demand[b];
        return demand[a] > demand[b];
    }
    return a < b;
}

// Sorts mohalla indexes according to Policy A without changing source arrays.
void sortPriority(int N, int order[], int type[], long long demand[], int VAR) {
    for (int i = 0; i < N; i++) order[i] = i;
    for (int i = 1; i < N; i++) {
        int key = order[i], j = i - 1;
        while (j >= 0 && priorityBefore(key, order[j], type, demand, VAR)) {
            order[j + 1] = order[j]; j--;
        }
        order[j + 1] = key;
    }
}

// Computes Policy B using proportional bases and largest remainders.
void policyB(int N, long long V, long long D, long long demand[], long long alloc[]) {
    long long rem[MAXN], baseSum = 0;
    int used[MAXN];
    for (int i = 0; i < N; i++) {
        alloc[i] = V * demand[i] / D;
        rem[i] = V * demand[i] % D;
        baseSum += alloc[i]; used[i] = 0;
    }
    int left = (int)(V - baseSum);
    for (int k = 0; k < left; k++) {
        int best = -1;
        for (int i = 0; i < N; i++) if (!used[i]) {
            if (best == -1 || rem[i] > rem[best] || (rem[i] == rem[best] && i < best)) best = i;
        }
        if (best >= 0) { alloc[best]++; used[best] = 1; }
    }
}

// Shares water by equal absolute litres, while never exceeding a demand.
void policyC(int N, long long V, long long demand[], long long alloc[]) {
    int active[MAXN], count = N;
    long long left = V;
    for (int i = 0; i < N; i++) { alloc[i] = 0; active[i] = 1; }
    while (count > 0 && left > 0) {
        long long quota = left / count;
        int capped = 0;
        for (int i = 0; i < N; i++) if (active[i] && demand[i] - alloc[i] <= quota) {
            long long give = demand[i] - alloc[i];
            alloc[i] += give; left -= give; active[i] = 0; count--; capped = 1;
        }
        if (!capped) {
            long long each = left / count;
            int extra = (int)(left % count);
            for (int i = 0; i < N; i++) if (active[i]) {
                alloc[i] += each;
                if (extra > 0) { alloc[i]++; extra--; }
            }
            left = 0;
        }
    }
}

// Calculates the four fairness measures for one allocation.
void measures(int N, long long demand[], long long alloc[], int &full,
              int &zero, int &minPct, int &avgPct) {
    full = 0; zero = 0; minPct = 101; int sumPct = 0;
    for (int i = 0; i < N; i++) {
        if (alloc[i] == demand[i]) full++;
        if (alloc[i] == 0) zero++;
        int pct = (int)(alloc[i] * 100 / demand[i]);
        if (pct < minPct) minPct = pct;
        sumPct += pct;
    }
    avgPct = sumPct / N;
}

// Sorts a copy of the demand values from smallest to largest.
void sortDemands(int N, long long demand[], long long sorted[]) {
    for (int i = 0; i < N; i++) sorted[i] = demand[i];
    for (int i = 1; i < N; i++) {
        long long key = sorted[i]; int j = i - 1;
        while (j >= 0 && sorted[j] > key) { sorted[j + 1] = sorted[j]; j--; }
        sorted[j + 1] = key;
    }
}

// Performs the specified lower-bound binary search and counts comparisons.
int binaryCount(int N, long long sorted[], long long X, int &comparisons) {
    int lo = 0, hi = N; comparisons = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2; comparisons++;
        if (sorted[mid] <= X) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// Performs the specified linear search and counts comparisons.
int linearCount(int N, long long sorted[], long long X, int &comparisons) {
    int pos = 0; comparisons = 0;
    while (pos < N) {
        comparisons++;
        if (sorted[pos] > X) break;
        pos++;
    }
    return pos;
}

// Prints the tables and measures produced by the three water-sharing policies.
void printShareOutput(int N, long long V, int order[], long long demand[],
                      long long A[], long long B[], long long Cc[],
                      int fa, int za, int ma, int aa, int fb, int zb, int mb,
                      int ab, int fc, int zc, int mc, int ac, long long X[],
                      int ba[], int bc[], int la[], int lcomp[]) {
    printPartHeader(2, "SHARING THE WATER FAIRLY");
    cout << "AVAILABLE WATER V = " << V << "\nPolicy A serving order: ";
    for (int i = 0; i < N; i++) cout << order[i] + 1 << (i + 1 == N ? "\n" : " ");
    cout << "No  Demand  Policy-A  Policy-B  Policy-C\n";
    for (int i = 0; i < N; i++)
        cout << setw(2) << i + 1 << "  " << demand[i] << "  " << A[i] << "  " << B[i] << "  " << Cc[i] << "\n";
    cout << "A measures: FULL=" << fa << " ZERO=" << za << " MIN%=" << ma << " AVG%=" << aa << "\n";
    cout << "B measures: FULL=" << fb << " ZERO=" << zb << " MIN%=" << mb << " AVG%=" << ab << "\n";
    cout << "C measures: FULL=" << fc << " ZERO=" << zc << " MIN%=" << mc << " AVG%=" << ac << "\n";
    for (int i = 0; i < 3; i++)
        cout << "X=" << X[i] << " BINARY answer=" << ba[i] << " comparisons=" << bc[i]
             << " LINEAR answer=" << la[i] << " comparisons=" << lcomp[i] << "\n";
    cout << "P2 SIGNATURE = ";
}

// Runs all three sharing policies and calculates the Part 2 signature.
void sharePart(int id, int show, long long &sig) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    getParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    int type[MAXN], size[MAXN], lr[MAXN], lc[MAXN], Nout;
    long long demand[MAXN], D, p1; char codes[MAXN][7];
    peoplePart(id, 0, p1, Nout, type, size, demand, codes, lr, lc, D);
    long long V = D * PCT / 100, A[MAXN], B[MAXN], Cc[MAXN];
    int order[MAXN]; sortPriority(N, order, type, demand, VAR);
    long long left = V;
    for (int i = 0; i < N; i++) A[i] = 0;
    for (int k = 0; k < N; k++) {
        int i = order[k];
        if (left >= demand[i]) { A[i] = demand[i]; left -= demand[i]; }
        else { A[i] = left; left = 0; }
    }
    policyB(N, V, D, demand, B); policyC(N, V, demand, Cc);
    int fa, za, ma, aa, fb, zb, mb, ab, fc, zc, mc, ac;
    measures(N, demand, A, fa, za, ma, aa); measures(N, demand, B, fb, zb, mb, ab);
    measures(N, demand, Cc, fc, zc, mc, ac);
    long long sorted[MAXN], X[3] = {V / N, 50000, 250000};
    sortDemands(N, demand, sorted);
    int ba[3], bc[3], la[3], lcomp[3];
    for (int i = 0; i < 3; i++) {
        ba[i] = binaryCount(N, sorted, X[i], bc[i]);
        la[i] = linearCount(N, sorted, X[i], lcomp[i]);
    }
    sig = 0; addSig(sig, V);
    for (int i = 0; i < N; i++) addSig(sig, A[i]);
    for (int i = 0; i < N; i++) addSig(sig, B[i]);
    addSig(sig, fa); addSig(sig, za); addSig(sig, ma); addSig(sig, aa);
    addSig(sig, fb); addSig(sig, zb); addSig(sig, mb); addSig(sig, ab);
    for (int i = 0; i < 3; i++) {
        addSig(sig, X[i]); addSig(sig, ba[i]); addSig(sig, bc[i]); addSig(sig, lcomp[i]);
    }
    if (show) {
        printShareOutput(N, V, order, demand, A, B, Cc, fa, za, ma, aa,
                         fb, zb, mb, ab, fc, zc, mc, ac, X, ba, bc, la, lcomp);
        cout << sig << "\n\n";
    }
}

// Recursively explores tanker requests using one of the three required versions.
void tankRec(int version, int idx, int n, int sizes[], int priorities[],
             long long capacity, long long litres, int priority,
             int chosen[], int chosenCount, int bestChosen[], int &bestCount,
             long long &bestLitres, int &bestPriority, long long &calls) {
    calls++;
    if (version == 3) {
        int possible = priority;
        for (int i = idx; i < n; i++) possible += priorities[i];
        if (possible < bestPriority) return;
    }
    if (idx == n) {
        if (litres <= capacity &&
            (priority > bestPriority || (priority == bestPriority && litres < bestLitres))) {
            bestPriority = priority; bestLitres = litres; bestCount = chosenCount;
            for (int i = 0; i < chosenCount; i++) bestChosen[i] = chosen[i];
        }
        return;
    }
    if (version == 1 || litres + sizes[idx] <= capacity) {
        chosen[chosenCount] = idx + 1;
        tankRec(version, idx + 1, n, sizes, priorities, capacity,
                litres + sizes[idx], priority + priorities[idx], chosen,
                chosenCount + 1, bestChosen, bestCount, bestLitres,
                bestPriority, calls);
    }
    tankRec(version, idx + 1, n, sizes, priorities, capacity, litres,
            priority, chosen, chosenCount, bestChosen, bestCount,
            bestLitres, bestPriority, calls);
}

// Starts one tanker search and returns its chosen requests and call count.
void runTankSearch(int version, int n, int sizes[], int priorities[],
                   long long capacity, int bestChosen[], int &bestCount,
                   long long &bestLitres, int &bestPriority, long long &calls) {
    int chosen[MAXN];
    bestCount = 0; bestLitres = 0; bestPriority = 0; calls = 0;
    tankRec(version, 0, n, sizes, priorities, capacity, 0, 0, chosen, 0,
            bestChosen, bestCount, bestLitres, bestPriority, calls);
}

// Runs the emergency tanker problem and creates the Part 3 signature.
void tankerPart(int id, int show, long long &sig) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    getParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    int sizes[MAXN], priorities[MAXN]; long long state;
    startPart(state, id, 3);
    for (int i = 0; i < M; i++) {
        sizes[i] = rnd(state, 10, 90) * 100;
        priorities[i] = rnd(state, 1, 9);
    }
    int best1[MAXN], best2[MAXN], best3[MAXN], c1, c2, c3, p1, p2, p3;
    long long l1, l2, l3, calls1, calls2, calls3;
    runTankSearch(1, M, sizes, priorities, Q, best1, c1, l1, p1, calls1);
    runTankSearch(2, M, sizes, priorities, Q, best2, c2, l2, p2, calls2);
    runTankSearch(3, M, sizes, priorities, Q, best3, c3, l3, p3, calls3);
    int q4 = (sizes[0] + sizes[1] + sizes[2] + sizes[3]) / 2;
    int smallBest[MAXN], smallCount, smallPriority;
    long long smallLitres, smallCalls;
    runTankSearch(2, 4, sizes, priorities, q4, smallBest, smallCount,
                  smallLitres, smallPriority, smallCalls);
    sig = 0;
    for (int i = 0; i < M; i++) { addSig(sig, sizes[i]); addSig(sig, priorities[i]); }
    for (int i = 0; i < c2; i++) addSig(sig, best2[i]);
    addSig(sig, p2); addSig(sig, l2); addSig(sig, calls1); addSig(sig, calls2); addSig(sig, calls3);
    addSig(sig, q4);
    for (int i = 0; i < smallCount; i++) addSig(sig, smallBest[i]);
    addSig(sig, smallPriority); addSig(sig, smallLitres); addSig(sig, smallCalls);
    if (!show) return;
    printPartHeader(3, "THE EMERGENCY TANKER");
    for (int i = 0; i < M; i++)
        cout << "Request " << i + 1 << ": " << sizes[i] << " litres, priority " << priorities[i] << "\n";
    cout << "Best group: ";
    for (int i = 0; i < c2; i++) cout << best2[i] << (i + 1 == c2 ? "" : ", ");
    if (c2 == 0) cout << "EMPTY";
    cout << " (" << l2 << " litres, priority " << p2 << ")\n";
    cout << "Calls: Version 1=" << calls1 << " Version 2=" << calls2
         << " Version 3=" << calls3 << "\n";
    int same = (p1 == p2 && p2 == p3 && l1 == l2 && l2 == l3 && c1 == c2 && c2 == c3);
    for (int i = 0; i < c2; i++) if (best1[i] != best2[i] || best2[i] != best3[i]) same = 0;
    cout << "SAME ANSWER IN ALL VERSIONS: " << (same ? "YES" : "NO") << "\n";
    cout << "Small test: Q4=" << q4 << " best group: ";
    for (int i = 0; i < smallCount; i++) cout << smallBest[i] << (i + 1 == smallCount ? "" : ", ");
    if (smallCount == 0) cout << "EMPTY";
    cout << " (" << smallLitres << " litres, priority " << smallPriority
         << "), calls=" << smallCalls << "\n";
    cout << "P3 SIGNATURE = " << sig << "\n\n";
}

// Returns the absolute value of an integer without using a library function.
int myAbs(int x) {
    if (x < 0) return -x;
    return x;
}

// Returns the direction order selected by the personal DIR parameter.
void getDirectionOrder(int DIR, int order[]) {
    int all[8][4] = {{0,1,2,3},{1,2,3,0},{2,3,0,1},{3,0,1,2},
                     {0,3,2,1},{3,2,1,0},{2,1,0,3},{1,0,3,2}};
    for (int i = 0; i < 4; i++) order[i] = all[DIR][i];
}

// Finds the first lowest strictly lower neighbour in the required direction order.
void nextCell(int r, int c, int R, int C, int h[][MAXC], int rock[][MAXC],
              int well[][MAXC], int DIR, int &nr, int &nc, int &direction) {
    nr = r; nc = c; direction = -1;
    if (well[r][c]) return;
    int order[4], dr[4] = {-1,0,1,0}, dc[4] = {0,1,0,-1};
    getDirectionOrder(DIR, order);
    int low = h[r][c];
    for (int k = 0; k < 4; k++) {
        int d = order[k], rr = r + dr[d], cc = c + dc[d];
        if (rr >= 0 && rr < R && cc >= 0 && cc < C && !rock[rr][cc]) {
            if (h[rr][cc] < low) {
                low = h[rr][cc]; nr = rr; nc = cc; direction = d;
            }
        }
    }
}

// Finds a cell's sink recursively and saves every result for later calls.
void findSinkMemo(int r, int c, int R, int C, int h[][MAXC], int rock[][MAXC],
                  int well[][MAXC], int DIR, int memoR[][MAXC], int memoC[][MAXC],
                  int &sinkR, int &sinkC, long long &calls) {
    calls++;
    if (memoR[r][c] != -1) { sinkR = memoR[r][c]; sinkC = memoC[r][c]; return; }
    int nr, nc, direction;
    nextCell(r, c, R, C, h, rock, well, DIR, nr, nc, direction);
    if (direction == -1) { sinkR = r; sinkC = c; }
    else findSinkMemo(nr, nc, R, C, h, rock, well, DIR, memoR, memoC,
                      sinkR, sinkC, calls);
    memoR[r][c] = sinkR; memoC[r][c] = sinkC;
}

// Finds a cell's sink recursively without using a saved answer.
void findSinkNoMemo(int r, int c, int R, int C, int h[][MAXC], int rock[][MAXC],
                    int well[][MAXC], int DIR, int &sinkR, int &sinkC,
                    long long &calls) {
    calls++;
    int nr, nc, direction;
    nextCell(r, c, R, C, h, rock, well, DIR, nr, nc, direction);
    if (direction == -1) { sinkR = r; sinkC = c; }
    else findSinkNoMemo(nr, nc, R, C, h, rock, well, DIR, sinkR, sinkC, calls);
}

// Converts a basin index into the required uppercase-then-lowercase name.
char basinLetter(int index) {
    if (index < 26) return (char)('A' + index);
    if (index < 52) return (char)('a' + index - 26);
    return '?';
}

// Finds the basin number for a sink coordinate.
int sinkIndex(int count, int sinkR[], int sinkC[], int r, int c) {
    for (int i = 0; i < count; i++) if (sinkR[i] == r && sinkC[i] == c) return i;
    return -1;
}

// Prints a character grid with one space between neighbouring cells.
void printCharGrid(int R, int C, char grid[][MAXC]) {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cout << grid[i][j] << (j + 1 == C ? "" : " ");
        cout << "\n";
    }
}

// Finds every non-rock cell's sink and counts both recursive approaches.
void findAllSinks(int R, int C, int DIR, int h[][MAXC], int rock[][MAXC],
                  int well[][MAXC], int memoR[][MAXC], int memoC[][MAXC],
                  int sinkAtR[][MAXC], int sinkAtC[][MAXC],
                  long long &callsMemo, long long &callsPlain) {
    callsMemo = 0; callsPlain = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
        memoR[i][j] = -1; memoC[i][j] = -1;
        sinkAtR[i][j] = -1; sinkAtC[i][j] = -1;
    }
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) if (!rock[i][j]) {
        int sr, sc;
        findSinkMemo(i, j, R, C, h, rock, well, DIR, memoR, memoC, sr, sc, callsMemo);
        sinkAtR[i][j] = sr; sinkAtC[i][j] = sc;
    }
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) if (!rock[i][j]) {
        int sr, sc;
        findSinkNoMemo(i, j, R, C, h, rock, well, DIR, sr, sc, callsPlain);
    }
}

// Collects unique sinks and sorts them by height, row and column.
void sortSinks(int R, int C, int h[][MAXC], int sinkAtR[][MAXC],
               int sinkAtC[][MAXC], int sinkR[], int sinkC[], int &count) {
    count = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++)
        if (sinkAtR[i][j] == i && sinkAtC[i][j] == j) {
            sinkR[count] = i; sinkC[count] = j; count++;
        }
    for (int i = 1; i < count; i++) {
        int rr = sinkR[i], cc = sinkC[i], j = i - 1;
        while (j >= 0 && (h[sinkR[j]][sinkC[j]] > h[rr][cc] ||
              (h[sinkR[j]][sinkC[j]] == h[rr][cc] && sinkR[j] > rr) ||
              (h[sinkR[j]][sinkC[j]] == h[rr][cc] && sinkR[j] == rr && sinkC[j] > cc))) {
            sinkR[j + 1] = sinkR[j]; sinkC[j + 1] = sinkC[j]; j--;
        }
        sinkR[j + 1] = rr; sinkC[j + 1] = cc;
    }
}

// Assigns basin letters and calculates each basin's cell count and water.
void fillBasins(int R, int C, int rock[][MAXC], int rain[][MAXC],
                int sinkAtR[][MAXC], int sinkAtC[][MAXC], int basinCount,
                int sinkR[], int sinkC[], char basin[][MAXC], char names[],
                int cells[], long long water[]) {
    long long rainSum[MAXB];
    for (int b = 0; b < basinCount; b++) {
        names[b] = basinLetter(b); rainSum[b] = 0; cells[b] = 0; water[b] = 0;
    }
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
        basin[i][j] = '#';
        if (!rock[i][j]) {
            int b = sinkIndex(basinCount, sinkR, sinkC, sinkAtR[i][j], sinkAtC[i][j]);
            if (b >= 0) {
                basin[i][j] = names[b]; rainSum[b] += rain[i][j]; cells[b]++;
            }
        }
    }
    for (int b = 0; b < basinCount; b++) water[b] = rainSum[b] * 200;
}

// Creates the visual flow direction for each cell in the map.
void makeFlowGrid(int R, int C, int DIR, int h[][MAXC], int rock[][MAXC],
                  int well[][MAXC], char flow[][MAXC]) {
    char arrows[4] = {'^','>','v','<'};
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
        if (rock[i][j]) flow[i][j] = '#';
        else if (well[i][j]) flow[i][j] = 'W';
        else {
            int nr, nc, d;
            nextCell(i, j, R, C, h, rock, well, DIR, nr, nc, d);
            flow[i][j] = (d == -1 ? 'o' : arrows[d]);
        }
    }
}

// Adds the map data and recursive call counts to the Part 4 signature.
void mapSignature(int R, int C, int h[][MAXC], char basin[][MAXC],
                  int basinCount, int sinkR[], int sinkC[], int cells[],
                  long long water[], long long callsMemo, long long callsPlain,
                  long long &sig) {
    sig = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) addSig(sig, h[i][j]);
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) addSig(sig, (unsigned char)basin[i][j]);
    for (int b = 0; b < basinCount; b++) {
        addSig(sig, sinkR[b]); addSig(sig, sinkC[b]);
        addSig(sig, cells[b]); addSig(sig, water[b]);
    }
    addSig(sig, callsMemo); addSig(sig, callsPlain);
}

// Prints the maps, basin table and recursion call totals for Part 4.
void printMapOutput(int mode, int R, int C, int h[][MAXC], int well[][MAXC],
                    char flow[][MAXC], char basin[][MAXC], int basinCount,
                    int sinkR[], int sinkC[], char names[], int cells[],
                    long long water[], long long callsMemo, long long callsPlain,
                    long long sig) {
    if (mode > 0) printPartHeader(4, "MAP THE VALLEY");
    if (mode == 1) {
        cout << "HEIGHT MAP\n";
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) cout << setw(4) << h[i][j];
            cout << "\n";
        }
    }
    cout << "FLOW MAP\n"; printCharGrid(R, C, flow);
    cout << "BASIN MAP\n"; printCharGrid(R, C, basin);
    cout << "BASIN  SINK-R  SINK-C  HEIGHT  KIND      CELLS  WATER\n";
    for (int b = 0; b < basinCount; b++)
        cout << names[b] << "      " << sinkR[b] << "       " << sinkC[b]
             << "       " << h[sinkR[b]][sinkC[b]] << "      "
             << (well[sinkR[b]][sinkC[b]] ? "WELL" : "NATURAL")
             << "    " << cells[b] << "    " << water[b] << "\n";
    cout << "CALLS WITH MEMORY=" << callsMemo << " WITHOUT MEMORY=" << callsPlain << "\n";
    if (mode == 1) cout << "P4 SIGNATURE = " << sig << "\n\n";
}

// Analyzes flow, basins, water and both recursive call counts for a map.
void analyzeMap(int R, int C, int DIR, int h[][MAXC], int rock[][MAXC],
                int well[][MAXC], int rain[][MAXC], int show, long long &sig,
                char basin[][MAXC], int &basinCount, int sinkR[], int sinkC[],
                char names[], long long water[]) {
    int memoR[MAXR][MAXC], memoC[MAXR][MAXC], sinkAtR[MAXR][MAXC], sinkAtC[MAXR][MAXC];
    int cells[MAXB]; char flow[MAXR][MAXC]; long long callsMemo, callsPlain;
    findAllSinks(R, C, DIR, h, rock, well, memoR, memoC, sinkAtR, sinkAtC,
                 callsMemo, callsPlain);
    sortSinks(R, C, h, sinkAtR, sinkAtC, sinkR, sinkC, basinCount);
    fillBasins(R, C, rock, rain, sinkAtR, sinkAtC, basinCount,
               sinkR, sinkC, basin, names, cells, water);
    makeFlowGrid(R, C, DIR, h, rock, well, flow);
    mapSignature(R, C, h, basin, basinCount, sinkR, sinkC, cells, water,
                 callsMemo, callsPlain, sig);
    if (show) printMapOutput(show, R, C, h, well, flow, basin, basinCount,
                             sinkR, sinkC, names, cells, water,
                             callsMemo, callsPlain, sig);
}

// Generates the personal height map, wells, rocks and storm in the exact order.
void generateMap(int id, int R, int C, int SM, int KW, int KB,
                 int h[][MAXC], int rock[][MAXC], int well[][MAXC], int rain[][MAXC]) {
    long long state; startPart(state, id, 4);
    int temp[MAXR][MAXC];
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) h[i][j] = rnd(state, 0, 499);
    for (int round = 0; round < SM; round++) {
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
            int sum = h[i][j], count = 1;
            if (i > 0) { sum += h[i - 1][j]; count++; }
            if (j + 1 < C) { sum += h[i][j + 1]; count++; }
            if (i + 1 < R) { sum += h[i + 1][j]; count++; }
            if (j > 0) { sum += h[i][j - 1]; count++; }
            temp[i][j] = sum / count;
        }
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) h[i][j] = temp[i][j];
    }
    int cr = rnd(state, 0, R - 1), cc = rnd(state, 0, C - 1);
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++)
        h[i][j] += 12 * (myAbs(i - cr) + myAbs(j - cc));
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) { rock[i][j] = 0; well[i][j] = 0; }
    for (int k = 0; k < KW; k++) {
        int r, c;
        do { r = rnd(state, 0, R - 1); c = rnd(state, 0, C - 1); }
        while (well[r][c] || rock[r][c]);
        well[r][c] = 1;
    }
    for (int k = 0; k < KB; k++) {
        int r, c;
        do { r = rnd(state, 0, R - 1); c = rnd(state, 0, C - 1); }
        while (well[r][c] || rock[r][c]);
        rock[r][c] = 1;
    }
    int sr = rnd(state, 0, R - 1), sc = rnd(state, 0, C - 1), P = rnd(state, 60, 120);
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
        int value = P - 6 * (myAbs(i - sr) + myAbs(j - sc));
        if (value < 0 || rock[i][j]) value = 0;
        rain[i][j] = value;
    }
}

// Runs Part 4 and optionally returns the basin map and water for Part 6.
void mapPart(int id, int show, long long &sig, char basin[][MAXC],
             int &basinCount, int sinkR[], int sinkC[], char names[], long long water[]) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    getParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    int h[MAXR][MAXC], rock[MAXR][MAXC], well[MAXR][MAXC], rain[MAXR][MAXC];
    generateMap(id, R, C, SM, KW, KB, h, rock, well, rain);
    analyzeMap(R, C, DIR, h, rock, well, rain, show, sig, basin,
               basinCount, sinkR, sinkC, names, water);
    if (show) cout << "\n";
}

// Multiplies two square matrices modulo the required walk modulus.
void matrixMultiply(int n, long long A[][MAXMAT], long long B[][MAXMAT],
                    long long C[][MAXMAT], long long &multiplications) {
    multiplications++;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
        long long sum = 0;
        for (int k = 0; k < n; k++)
            sum = (sum + A[i][k] * B[k][j]) % WALKMOD;
        C[i][j] = sum;
    }
}

// Copies a square matrix without using library functions.
void copyMatrix(int n, long long from[][MAXMAT], long long to[][MAXMAT]) {
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) to[i][j] = from[i][j];
}

// Computes a matrix power recursively and counts every matrix multiplication.
void powerMatrix(int n, int k, long long A[][MAXMAT], long long result[][MAXMAT],
                 long long &multiplications) {
    if (k == 1) { copyMatrix(n, A, result); return; }
    long long half[MAXMAT][MAXMAT], product[MAXMAT][MAXMAT], temp[MAXMAT][MAXMAT];
    powerMatrix(n, k / 2, A, half, multiplications);
    matrixMultiply(n, half, half, product, multiplications);
    if (k % 2 == 1) {
        matrixMultiply(n, product, A, temp, multiplications);
        copyMatrix(n, temp, result);
    } else copyMatrix(n, product, result);
}

// Calculates a determinant recursively by expanding across the first row.
long long determinant(long long matrix[][MAXMAT], int n, long long &calls) {
    calls++;
    if (n == 1) return matrix[0][0];
    long long answer = 0;
    for (int col = 0; col < n; col++) {
        long long minor[MAXMAT][MAXMAT];
        for (int i = 1; i < n; i++) {
            int jj = 0;
            for (int j = 0; j < n; j++) if (j != col) {
                minor[i - 1][jj] = matrix[i][j]; jj++;
            }
        }
        long long sub = determinant(minor, n - 1, calls);
        if (col % 2 == 0) answer += matrix[0][col] * sub;
        else answer -= matrix[0][col] * sub;
    }
    return answer;
}

// Recursively visits all reservoirs reachable through the selected pipes.
void visitNetwork(int node, int n, int edgeU[], int edgeV[], int selected[],
                  int selectedCount, int visited[], int &visitedCount) {
    visited[node] = 1; visitedCount++;
    for (int i = 0; i < selectedCount; i++) {
        int e = selected[i], other = -1;
        if (edgeU[e] == node) other = edgeV[e];
        else if (edgeV[e] == node) other = edgeU[e];
        if (other >= 0 && !visited[other])
            visitNetwork(other, n, edgeU, edgeV, selected, selectedCount,
                         visited, visitedCount);
    }
}

// Enumerates every group of n-1 pipes and counts connected spanning plans.
void choosePipeGroups(int n, int m, int edgeU[], int edgeV[], int need,
                      int start, int selectedCount, int selected[],
                      long long &groupsChecked, long long &plansFound) {
    if (selectedCount == need) {
        groupsChecked++;
        int visited[MAXMAT] = {0}, visitedCount = 0;
        visitNetwork(0, n, edgeU, edgeV, selected, selectedCount,
                     visited, visitedCount);
        if (visitedCount == n) plansFound++;
        return;
    }
    for (int i = start; i <= m - (need - selectedCount); i++) {
        selected[selectedCount] = i;
        choosePipeGroups(n, m, edgeU, edgeV, need, i + 1,
                         selectedCount + 1, selected, groupsChecked, plansFound);
    }
}

// Builds the graph Laplacian minor and obtains its spanning-tree determinant.
long long determinantPlans(int n, int m, int edgeU[], int edgeV[], long long &calls) {
    long long lap[MAXMAT][MAXMAT] = {{0}}, minor[MAXMAT][MAXMAT] = {{0}};
    for (int i = 0; i < m; i++) {
        lap[edgeU[i]][edgeU[i]]++;
        lap[edgeV[i]][edgeV[i]]++;
        lap[edgeU[i]][edgeV[i]] = -1;
        lap[edgeV[i]][edgeU[i]] = -1;
    }
    for (int i = 0; i < n - 1; i++) for (int j = 0; j < n - 1; j++)
        minor[i][j] = lap[i][j];
    calls = 0;
    return determinant(minor, n - 1, calls);
}

// Prints adjacency, two-step pipe counts, degrees and the walk matrix.
void printPipeMatrices(int n, long long A[][MAXMAT], long long A2[][MAXMAT],
                       long long W[][MAXMAT]) {
    cout << "ADJACENCY MATRIX\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << A[i][j] << " ";
        cout << "\n";
    }
    cout << "DIAGONAL OF A^2: ";
    for (int i = 0; i < n; i++) cout << A2[i][i] << (i + 1 == n ? "\n" : " ");
    cout << "PIPES AT EACH RESERVOIR: ";
    for (int i = 0; i < n; i++) {
        int degree = 0;
        for (int j = 0; j < n; j++) degree += (int)A[i][j];
        cout << degree << (i + 1 == n ? "\n" : " ");
    }
    cout << "WALK MATRIX A^K\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << W[i][j] << " ";
        cout << "\n";
    }
}

// Prints the adjacency matrix and all graph statistics for a supplied network.
void printPipeTest(int n, int m, int edgeU[], int edgeV[], int showWalks,
                   int K, long long &plansDet, long long &detCalls,
                   long long &groupsChecked, long long &plansEnum,
                   long long &mult1, long long &mult2,
                   long long W[][MAXMAT], long long A[][MAXMAT]) {
    long long A2[MAXMAT][MAXMAT] = {{0}}, temp[MAXMAT][MAXMAT] = {{0}};
    for (int i = 0; i < m; i++) { A[edgeU[i]][edgeV[i]] = 1; A[edgeV[i]][edgeU[i]] = 1; }
    mult1 = 0; mult2 = 0;
    long long unusedCount = 0;
    matrixMultiply(n, A, A, A2, unusedCount);
    copyMatrix(n, A, W);
    for (int step = 1; step < K; step++) {
        matrixMultiply(n, W, A, temp, mult1);
        copyMatrix(n, temp, W);
    }
    powerMatrix(n, K, A, temp, mult2);
    long long recursiveResult[MAXMAT][MAXMAT];
    copyMatrix(n, temp, recursiveResult);
    int sameMatrix = 1;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
        if (W[i][j] != recursiveResult[i][j]) sameMatrix = 0;
    plansDet = determinantPlans(n, m, edgeU, edgeV, detCalls);
    int selected[MAXE]; groupsChecked = 0; plansEnum = 0;
    if (m >= n - 1)
        choosePipeGroups(n, m, edgeU, edgeV, n - 1, 0, 0, selected,
                         groupsChecked, plansEnum);
    if (showWalks) {
        printPartHeader(5, "CONNECT THE RESERVOIRS");
        cout << "PIPE LIST: ";
        for (int i = 0; i < m; i++)
            cout << (char)('A' + edgeU[i]) << (char)('A' + edgeV[i]) << (i + 1 == m ? "\n" : " ");
        printPipeMatrices(n, A, A2, W);
        cout << "REPEATED MULTIPLICATIONS=" << mult1
             << " RECURSIVE MULTIPLICATIONS=" << mult2 << "\n";
        cout << "BOTH WALK MATRICES MATCH: " << (sameMatrix ? "YES" : "NO") << "\n";
        cout << "PLANS BY DETERMINANT=" << plansDet << " DET CALLS=" << detCalls << "\n";
        cout << "GROUPS CHECKED=" << groupsChecked << " PLANS BY ENUMERATION=" << plansEnum << "\n";
    }
}

// Generates the personal reservoir network and calculates Part 5's signature.
void pipesPart(int id, int show, long long &sig) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    getParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    long long state; startPart(state, id, 5);
    long long A[MAXMAT][MAXMAT] = {{0}}, W[MAXMAT][MAXMAT] = {{0}};
    int edgeU[MAXE], edgeV[MAXE], m = 0;
    for (int u = 0; u < NR; u++) for (int v = u + 1; v < NR; v++)
        if (rnd(state, 1, 100) <= 40) {
            edgeU[m] = u; edgeV[m] = v; A[u][v] = 1; A[v][u] = 1; m++;
        }
    for (int v = 1; v < NR; v++) {
        int found = 0;
        for (int u = 0; u < v; u++) if (A[u][v]) found = 1;
        if (!found) { edgeU[m] = v - 1; edgeV[m] = v; A[v - 1][v] = 1; A[v][v - 1] = 1; m++; }
    }
    // Rebuild the pipe list in strict first-letter, then second-letter order.
    m = 0;
    for (int u = 0; u < NR; u++) for (int v = u + 1; v < NR; v++) if (A[u][v]) {
        edgeU[m] = u; edgeV[m] = v; m++;
    }
    long long plansDet, detCalls, groupsChecked, plansEnum, mult1, mult2;
    printPipeTest(NR, m, edgeU, edgeV, show, K, plansDet, detCalls,
                  groupsChecked, plansEnum, mult1, mult2, W, A);
    sig = 0; addSig(sig, NR); addSig(sig, m);
    for (int i = 0; i < m; i++) { addSig(sig, edgeU[i]); addSig(sig, edgeV[i]); }
    for (int i = 0; i < NR; i++) for (int j = 0; j < NR; j++) addSig(sig, W[i][j]);
    addSig(sig, mult1); addSig(sig, mult2); addSig(sig, plansDet);
    addSig(sig, detCalls); addSig(sig, groupsChecked); addSig(sig, plansEnum);
    if (show) cout << "P5 SIGNATURE = " << sig << "\n\n";
}

// Returns the number of characters before the null terminator.
int textLength(char text[]) {
    int n = 0;
    while (text[n] != '\0') n++;
    return n;
}

// Copies one character array into another, including its null terminator.
void copyText(char source[], char target[]) {
    int i = 0;
    while (source[i] != '\0') { target[i] = source[i]; i++; }
    target[i] = '\0';
}

// Compares two character arrays and returns zero when they are equal.
int textCompare(char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return (unsigned char)a[i] - (unsigned char)b[i];
        i++;
    }
    return (unsigned char)a[i] - (unsigned char)b[i];
}

// Changes lowercase English letters in a character array to uppercase.
void upperText(char text[]) {
    for (int i = 0; text[i] != '\0'; i++)
        if (text[i] >= 'a' && text[i] <= 'z') text[i] = (char)(text[i] - 'a' + 'A');
}

// Splits a command line into words using spaces and tabs.
int splitWords(char line[], char words[][101], int maxWords) {
    int i = 0, count = 0;
    while (line[i] != '\0' && count < maxWords) {
        while (line[i] == ' ' || line[i] == '\t') i++;
        if (line[i] == '\0') break;
        int j = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t') {
            if (j < 100) words[count][j++] = line[i];
            i++;
        }
        words[count][j] = '\0'; count++;
    }
    return count;
}

// Converts a digit-only character array to an integer and reports invalid text.
int textToNumber(char text[], int &valid) {
    int n = textLength(text), value = 0;
    valid = 1;
    if (n == 0 || n > 9) { valid = 0; return 0; }
    for (int i = 0; i < n; i++) {
        if (text[i] < '0' || text[i] > '9') { valid = 0; return 0; }
        value = value * 10 + text[i] - '0';
    }
    return value;
}

// Appends one character to a text buffer and maintains its terminator.
void appendChar(char text[], int &length, char ch) {
    text[length] = ch; length++; text[length] = '\0';
}

// Appends a non-negative integer to a text buffer in decimal form.
void appendNumber(char text[], int &length, int value) {
    char digits[20]; int n = 0;
    if (value == 0) digits[n++] = '0';
    while (value > 0) { digits[n++] = (char)('0' + value % 10); value /= 10; }
    for (int i = n - 1; i >= 0; i--) appendChar(text, length, digits[i]);
}

// Reads one line of space-separated signed integers for a test height map.
int parseIntegerLine(char line[], int values[], int maxValues) {
    int i = 0, count = 0;
    while (line[i] != '\0' && count < maxValues) {
        while (line[i] == ' ' || line[i] == '\t') i++;
        if (line[i] == '\0') break;
        int sign = 1, value = 0;
        if (line[i] == '-') { sign = -1; i++; }
        while (line[i] >= '0' && line[i] <= '9') { value = value * 10 + line[i] - '0'; i++; }
        values[count++] = value * sign;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t') i++;
    }
    return count;
}

// Computes the polynomial hash used by the SMS report.
long long reportHash(char report[]) {
    long long h = 0;
    for (int i = 0; report[i] != '\0'; i++)
        h = (h * 131 + (unsigned char)report[i]) % SIGMOD;
    return h;
}

// Finds a basin's array index by its assigned letter.
int basinNumber(int count, char names[], char letter) {
    for (int i = 0; i < count; i++) if (names[i] == letter) return i;
    return -1;
}

// Creates the compressed basin-map report and checks that decoding restores it.
void makeSmsReport(int id, int R, int C, char basin[][MAXC], char report[],
                   int &reportLen, int &sms, long long &hash, int &roundTrip) {
    report[0] = '\0'; reportLen = 0;
    char prefix[] = "KAREZ";
    for (int i = 0; prefix[i] != '\0'; i++) appendChar(report, reportLen, prefix[i]);
    int divs[6] = {100000,10000,1000,100,10,1};
    for (int i = 0; i < 6; i++) appendChar(report, reportLen, (char)('0' + (id / divs[i]) % 10));
    appendChar(report, reportLen, ':');
    for (int r = 0; r < R; r++) {
        if (r > 0) appendChar(report, reportLen, '/');
        int c = 0;
        while (c < C) {
            int end = c + 1;
            while (end < C && basin[r][end] == basin[r][c]) end++;
            int run = end - c;
            if (run > 1) appendNumber(report, reportLen, run);
            appendChar(report, reportLen, basin[r][c]);
            c = end;
        }
    }
    sms = (reportLen + 159) / 160; hash = reportHash(report);
    char decoded[MAXR][MAXC];
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) decoded[r][c] = '\0';
    int pos = 12, row = 0, col = 0;
    while (pos < reportLen && row < R) {
        if (report[pos] == '/') { row++; col = 0; pos++; }
        else {
            int run = 0, hasNumber = 0;
            while (pos < reportLen && report[pos] >= '0' && report[pos] <= '9') {
                run = run * 10 + report[pos] - '0'; hasNumber = 1; pos++;
            }
            if (!hasNumber) run = 1;
            if (pos < reportLen) {
                char ch = report[pos++];
                for (int k = 0; k < run && col < C; k++) decoded[row][col++] = ch;
            }
        }
    }
    roundTrip = 1;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++)
        if (decoded[r][c] != basin[r][c]) roundTrip = 0;
}

// Locates every mohalla in the basin map and marks rock cells as cut off.
void locateMohallas(int N, int R, int C, int lr[], int lc[], char basin[][MAXC],
                    char mohallaBasin[], int cutOff[]) {
    for (int i = 0; i < N; i++) {
        int rr = lr[i] * R / 100, cc = lc[i] * C / 100;
        mohallaBasin[i] = basin[rr][cc]; cutOff[i] = (mohallaBasin[i] == '#');
    }
}

// Allocates basin water proportionally among only the mohallas in that basin.
void allocateSupply(int N, int basinCount, char names[], long long water[],
                    char mohallaBasin[], long long demand[], long long received[]) {
    for (int i = 0; i < N; i++) received[i] = 0;
    for (int b = 0; b < basinCount; b++) {
        int members[MAXN], count = 0; long long totalDemand = 0;
        for (int i = 0; i < N; i++) if (mohallaBasin[i] == names[b]) {
            members[count++] = i; totalDemand += demand[i];
        }
        if (count == 0) continue;
        if (totalDemand <= water[b]) {
            for (int j = 0; j < count; j++) received[members[j]] = demand[members[j]];
        } else {
            long long rem[MAXN], baseSum = 0; int used[MAXN] = {0};
            for (int j = 0; j < count; j++) {
                int i = members[j];
                received[i] = water[b] * demand[i] / totalDemand;
                rem[j] = water[b] * demand[i] % totalDemand; baseSum += received[i];
            }
            int left = (int)(water[b] - baseSum);
            for (int k = 0; k < left; k++) {
                int best = -1;
                for (int j = 0; j < count; j++) if (!used[j])
                    if (best == -1 || rem[j] > rem[best] ||
                        (rem[j] == rem[best] && members[j] < members[best])) best = j;
                if (best >= 0) { received[members[best]]++; used[best] = 1; }
            }
        }
    }
}

// Totals delivered water, cut-off mohallas and water remaining in all basins.
void supplyTotals(int N, int basinCount, long long water[], int cutOff[],
                  long long received[], long long &delivered,
                  int &cutCount, long long &waterLeft) {
    delivered = 0; cutCount = 0; waterLeft = 0;
    for (int i = 0; i < N; i++) {
        delivered += received[i]; if (cutOff[i]) cutCount++;
    }
    for (int b = 0; b < basinCount; b++) waterLeft += water[b];
    waterLeft -= delivered;
}

// Prints the SMS report and the basin water delivered to each mohalla.
void printReportOutput(char report[], int reportLen, int sms, long long hash,
                       int roundTrip, int N, char codes[][7], char basin[],
                       long long demand[], long long received[],
                       long long delivered, int cutCount, long long waterLeft) {
    printPartHeader(6, "CONTROL ROOM REPORT");
    cout << "SMS REPORT: " << report << "\n";
    cout << "LENGTH=" << reportLen << " SMS NEEDED=" << sms << " HASH=" << hash << "\n";
    cout << "ROUND TRIP: " << (roundTrip ? "OK" : "FAILED") << "\n";
    cout << "No  Code   Basin  Demand  Received  Percent\n";
    for (int i = 0; i < N; i++)
        cout << setw(2) << i + 1 << "  " << codes[i] << "   " << basin[i]
             << "      " << demand[i] << "   " << received[i] << "   "
             << received[i] * 100 / demand[i] << "%\n";
    cout << "DELIVERED=" << delivered << " CUT OFF=" << cutCount
         << " WATER LEFT=" << waterLeft << "\n";
}

// Runs basin supply for every mohalla and computes the final Part 6 signature.
void reportPart(int id, int show, long long &sig) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    getParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    int type[MAXN], size[MAXN], lr[MAXN], lc[MAXN], Nout;
    long long demand[MAXN], D, p1; char codes[MAXN][7];
    peoplePart(id, 0, p1, Nout, type, size, demand, codes, lr, lc, D);
    char basinMap[MAXR][MAXC], names[MAXB], mohallaBasin[MAXN];
    int basinCount, sinkR[MAXB], sinkC[MAXB], cutOff[MAXN];
    long long water[MAXB], p4, received[MAXN], delivered, waterLeft, hash;
    mapPart(id, 0, p4, basinMap, basinCount, sinkR, sinkC, names, water);
    char report[20000]; int reportLen, sms, roundTrip, cutCount;
    makeSmsReport(id, R, C, basinMap, report, reportLen, sms, hash, roundTrip);
    locateMohallas(N, R, C, lr, lc, basinMap, mohallaBasin, cutOff);
    allocateSupply(N, basinCount, names, water, mohallaBasin, demand, received);
    supplyTotals(N, basinCount, water, cutOff, received, delivered, cutCount, waterLeft);
    sig = 0; addSig(sig, reportLen); addSig(sig, sms); addSig(sig, hash);
    for (int i = 0; i < N; i++) {
        addSig(sig, (unsigned char)mohallaBasin[i]); addSig(sig, received[i]);
    }
    addSig(sig, delivered); addSig(sig, waterLeft);
    if (show) {
        printReportOutput(report, reportLen, sms, hash, roundTrip, N, codes,
                          mohallaBasin, demand, received, delivered, cutCount, waterLeft);
        cout << "P6 SIGNATURE = " << sig << "\n\n";
    }
}

// Prints the command list supported by the KAREZ control room.
void printHelp() {
    cout << "COMMANDS: ID n, PARAMS, PEOPLE, SHARE, TANKER, MAP, PIPES, REPORT,\n";
    cout << "FIND code, TESTMAP r c, TESTPIPES n m, ALL, SIGN, HELP, QUIT\n";
}

// Finds a code by binary search over a sorted index array and counts comparisons.
void findMohalla(int id, char query[]) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    getParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    int type[MAXN], size[MAXN], lr[MAXN], lc[MAXN], Nout, order[MAXN];
    long long demand[MAXN], D, sig; char codes[MAXN][7];
    peoplePart(id, 0, sig, Nout, type, size, demand, codes, lr, lc, D);
    upperText(query);
    for (int i = 0; i < N; i++) order[i] = i;
    for (int i = 1; i < N; i++) {
        int key = order[i], j = i - 1;
        while (j >= 0 && textCompare(codes[key], codes[order[j]]) < 0) {
            order[j + 1] = order[j]; j--;
        }
        order[j + 1] = key;
    }
    int lo = 0, hi = N, found = -1, comparisons = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2; comparisons++;
        int result = textCompare(query, codes[order[mid]]);
        if (result == 0) { found = order[mid]; break; }
        if (result < 0) hi = mid;
        else lo = mid + 1;
    }
    if (found >= 0)
        cout << "FOUND: mohalla " << found + 1 << " code " << codes[found]
             << " with " << comparisons << " comparisons\n";
    else cout << "NOT FOUND after " << comparisons << " comparisons\n";
}

// Reads and analyzes a small user-supplied height map with no wells or rain.
void testMapCommand(int R, int C, int DIR) {
    int h[MAXR][MAXC], rock[MAXR][MAXC], well[MAXR][MAXC], rain[MAXR][MAXC];
    int values[MAXC]; char line[101];
    for (int i = 0; i < R; i++) {
        cin.getline(line, 101);
        int count = parseIntegerLine(line, values, C);
        for (int j = 0; j < C; j++) {
            h[i][j] = (j < count ? values[j] : 0);
            rock[i][j] = 0; well[i][j] = 0; rain[i][j] = 0;
        }
    }
    char basin[MAXR][MAXC], names[MAXB];
    int basinCount, sinkR[MAXB], sinkC[MAXB];
    long long water[MAXB], sig;
    cout << "TESTMAP " << R << " " << C << "\n";
    analyzeMap(R, C, DIR, h, rock, well, rain, 2, sig, basin,
               basinCount, sinkR, sinkC, names, water);
    cout << "\n";
}

// Reads a user-supplied pipe list and checks both spanning-tree methods.
void testPipesCommand(int n, int m) {
    int edgeU[MAXE], edgeV[MAXE], got = 0; char line[101];
    for (int i = 0; i < m; i++) {
        cin.getline(line, 101);
        char words[10][101]; int count = splitWords(line, words, 10);
        if (count >= 2 && words[0][0] >= 'A' && words[0][0] < 'A' + n &&
            words[1][0] >= 'A' && words[1][0] < 'A' + n) {
            int a = words[0][0] - 'A', b = words[1][0] - 'A';
            if (a != b && got < MAXE) {
                if (a > b) { int t = a; a = b; b = t; }
                edgeU[got] = a; edgeV[got] = b; got++;
            }
        }
    }
    long long A[MAXMAT][MAXMAT] = {{0}}, W[MAXMAT][MAXMAT] = {{0}};
    long long plansDet, detCalls, groupsChecked, plansEnum, mult1, mult2;
    cout << "TESTPIPES " << n << " " << got << "\n";
    printPipeTest(n, got, edgeU, edgeV, 1, 1, plansDet, detCalls,
                  groupsChecked, plansEnum, mult1, mult2, W, A);
    cout << "TEST PLANS MATCH: " << (plansDet == plansEnum ? "YES" : "NO") << "\n\n";
}

// Prints all seven parts in assignment order and the combined final signature.
void runAll(int id) {
    long long p0, p1, p2, p3, p4, p5, p6, finalSig;
    paramsPart(id, 1, p0);
    int type[MAXN], size[MAXN], lr[MAXN], lc[MAXN], Nout;
    long long demand[MAXN], D; char codes[MAXN][7];
    peoplePart(id, 1, p1, Nout, type, size, demand, codes, lr, lc, D);
    sharePart(id, 1, p2); tankerPart(id, 1, p3);
    char basin[MAXR][MAXC], names[MAXB]; int basinCount, sinkR[MAXB], sinkC[MAXB];
    long long water[MAXB];
    mapPart(id, 1, p4, basin, basinCount, sinkR, sinkC, names, water);
    pipesPart(id, 1, p5); reportPart(id, 1, p6);
    finalSig = 0; addSig(finalSig, p0); addSig(finalSig, p1); addSig(finalSig, p2);
    addSig(finalSig, p3); addSig(finalSig, p4); addSig(finalSig, p5); addSig(finalSig, p6);
    cout << "FINAL = " << finalSig << "\n\n";
}

// Calculates all signatures quietly and prints only P0 through P6 and FINAL.
void signOnly(int id) {
    long long p0, p1, p2, p3, p4, p5, p6, finalSig;
    paramsPart(id, 0, p0);
    int type[MAXN], size[MAXN], lr[MAXN], lc[MAXN], Nout;
    long long demand[MAXN], D; char codes[MAXN][7];
    peoplePart(id, 0, p1, Nout, type, size, demand, codes, lr, lc, D);
    sharePart(id, 0, p2); tankerPart(id, 0, p3);
    char basin[MAXR][MAXC], names[MAXB]; int basinCount, sinkR[MAXB], sinkC[MAXB];
    long long water[MAXB];
    mapPart(id, 0, p4, basin, basinCount, sinkR, sinkC, names, water);
    pipesPart(id, 0, p5); reportPart(id, 0, p6);
    finalSig = 0; addSig(finalSig, p0); addSig(finalSig, p1); addSig(finalSig, p2);
    addSig(finalSig, p3); addSig(finalSig, p4); addSig(finalSig, p5); addSig(finalSig, p6);
    cout << "P0 SIGNATURE = " << p0 << "\nP1 SIGNATURE = " << p1
         << "\nP2 SIGNATURE = " << p2 << "\nP3 SIGNATURE = " << p3
         << "\nP4 SIGNATURE = " << p4 << "\nP5 SIGNATURE = " << p5
         << "\nP6 SIGNATURE = " << p6 << "\nFINAL = " << finalSig << "\n\n";
}

// Handles TESTMAP and TESTPIPES, including their input validation.
int handleTestCommand(char words[][101], int count, int currentID) {
    if (textCompare(words[0], "TESTMAP") == 0) {
        if (count < 3) { cout << "ERROR: missing value\n"; return 1; }
        int v1, v2, r = textToNumber(words[1], v1), c = textToNumber(words[2], v2);
        if (!v1 || !v2) cout << "ERROR: bad number\n";
        else if (r < 1 || r > MAXR || c < 1 || c > MAXC) cout << "ERROR: bad number\n";
        else {
            int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
            getParams(currentID, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
            testMapCommand(r, c, DIR);
        }
        return 1;
    }
    if (textCompare(words[0], "TESTPIPES") == 0) {
        if (count < 3) { cout << "ERROR: missing value\n"; return 1; }
        int v1, v2, n = textToNumber(words[1], v1), m = textToNumber(words[2], v2);
        if (!v1 || !v2) cout << "ERROR: bad number\n";
        else if (n < 2 || n > 8 || m < 0 || m > MAXE) cout << "ERROR: bad number\n";
        else testPipesCommand(n, m);
        return 1;
    }
    return 0;
}

// Converts a recognized command word into its numeric command code.
int commandNumber(char command[]) {
    if (textCompare(command, "ID") == 0) return 1;
    if (textCompare(command, "HELP") == 0) return 2;
    if (textCompare(command, "QUIT") == 0) return 3;
    if (textCompare(command, "TESTMAP") == 0) return 4;
    if (textCompare(command, "TESTPIPES") == 0) return 5;
    if (textCompare(command, "PARAMS") == 0) return 6;
    if (textCompare(command, "PEOPLE") == 0) return 7;
    if (textCompare(command, "SHARE") == 0) return 8;
    if (textCompare(command, "TANKER") == 0) return 9;
    if (textCompare(command, "MAP") == 0) return 10;
    if (textCompare(command, "PIPES") == 0) return 11;
    if (textCompare(command, "REPORT") == 0) return 12;
    if (textCompare(command, "FIND") == 0) return 13;
    if (textCompare(command, "ALL") == 0) return 14;
    if (textCompare(command, "SIGN") == 0) return 15;
    return 0;
}

// Runs a regular numbered command after the ID has been set.
void handleRegularCommand(int command, char words[][101], int count, int currentID) {
    switch (command) {
        case 6: {
            long long sig; paramsPart(currentID, 1, sig); break;
        }
        case 7: {
            int type[MAXN], size[MAXN], lr[MAXN], lc[MAXN], Nout;
            long long demand[MAXN], D, sig; char codes[MAXN][7];
            peoplePart(currentID, 1, sig, Nout, type, size, demand, codes, lr, lc, D);
            break;
        }
        case 8: {
            long long sig; sharePart(currentID, 1, sig); break;
        }
        case 9: {
            long long sig; tankerPart(currentID, 1, sig); break;
        }
        case 10: {
            char basin[MAXR][MAXC], names[MAXB]; int bc, sr[MAXB], sc[MAXB];
            long long water[MAXB], sig;
            mapPart(currentID, 1, sig, basin, bc, sr, sc, names, water);
            break;
        }
        case 11: {
            long long sig; pipesPart(currentID, 1, sig); break;
        }
        case 12: {
            long long sig; reportPart(currentID, 1, sig); break;
        }
        case 13:
            if (count < 2) cout << "ERROR: missing value\n";
            else findMohalla(currentID, words[1]);
            break;
        case 14:
            runAll(currentID); break;
        case 15:
            signOnly(currentID); break;
        default:
            cout << "ERROR: unknown command\n";
    }
}

// Handles each command by switching on its numeric command code.
int processCommand(char line[], int &currentID, int &hasID) {
    char words[10][101]; int count = splitWords(line, words, 10);
    if (count == 0) return 0;
    upperText(words[0]); cout << ">> " << line << "\n";
    int command = commandNumber(words[0]);
    switch (command) {
        case 3:
            return 1;
        case 2:
            printHelp(); return 0;
        case 1: {
            if (count < 2) { cout << "ERROR: missing value\n"; return 0; }
            int valid, value = textToNumber(words[1], valid);
            if (!valid) cout << "ERROR: bad number\n";
            else if (value > 999999) cout << "ERROR: ID must be from 0 to 999999\n";
            else {
                currentID = value; hasID = 1;
                long long sig; paramsPart(currentID, 1, sig);
            }
            return 0;
        }
        case 4:
        case 5:
            if (!hasID) cout << "ERROR: give ID first\n";
            else handleTestCommand(words, count, currentID);
            return 0;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (!hasID) cout << "ERROR: give ID first\n";
            else handleRegularCommand(command, words, count, currentID);
            return 0;
        default:
            if (!hasID) cout << "ERROR: give ID first\n";
            else cout << "ERROR: unknown command\n";
            return 0;
    }
}

// Starts the control room and reads commands until QUIT or end of input.
int main() {
    cout << "KAREZ-26 by " << STUDENT_NAME << ", CMS ID " << CMS_TEXT << "\n";
    int currentID = 0, hasID = 0, quit = 0; char line[101];
    while (!quit && cin.getline(line, 101)) quit = processCommand(line, currentID, hasID);
    return 0;
}
