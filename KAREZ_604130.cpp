#include <iostream>
#include <iomanip>
using namespace std;

// Only fixed limits and student-identification text are global constants.
const int MAX_N = 20;
const int MAX_M = 16;
const int MAX_R = 20;
const int MAX_C = 24;
const int MAX_CELLS = MAX_R * MAX_C;
const int MAX_RES = 10;
const int MAX_EDGES = 45;
const long long MODSIG = 1000000007LL;
const long long MODWALK = 1000003LL;
const char STUDENT_NAME[] = "Muhammad Hannan";
const char STUDENT_CMS[] = "604130";

// Returns the number of characters before the null terminator.
int textLength(const char text[])
{
    int i = 0;
    while (text[i] != '\0') i++;
    return i;
}

// Copies one character array into another, including its null terminator.
void textCopy(char (&to)[101], const char from[])
{
    int i = 0;
    while (from[i] != '\0' && i < 100) { to[i] = from[i]; i++; }
    to[i] = '\0';
}

// Changes lowercase English letters to uppercase in place.
void textUpper(char text[])
{
    int i = 0;
    while (text[i] != '\0') {
        if (text[i] >= 'a' && text[i] <= 'z') text[i] = char(text[i] - 'a' + 'A');
        i++;
    }
}

// Compares two null-terminated character arrays and returns -1, 0, or 1.
int textCompare(const char a[], const char b[])
{
    int i = 0;
    while (a[i] == b[i] && a[i] != '\0') i++;
    if (a[i] < b[i]) return -1;
    if (a[i] > b[i]) return 1;
    return 0;
}

// Splits a command line into at most four words stored in fixed arrays.
int splitWords(char line[], char (&word)[4][101])
{
    int i = 0, count = 0;
    while (line[i] != '\0' && count < 4) {
        while (line[i] == ' ' || line[i] == '\t') i++;
        if (line[i] == '\0') break;
        int j = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && j < 100)
            word[count][j++] = line[i++];
        word[count][j] = '\0';
        count++;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t') i++;
    }
    return count;
}

// Converts a digit-only word to an integer and reports malformed or missing input.
int textToNumber(const char word[], int &value, int &error)
{
    int n = textLength(word), i;
    value = 0; error = 0;
    if (n == 0) { error = 1; return 0; }
    if (n > 9) { error = 2; return 0; }
    for (i = 0; i < n; i++) {
        if (word[i] < '0' || word[i] > '9') { error = 2; return 0; }
        value = value * 10 + word[i] - '0';
    }
    return 1;
}

// Updates the rolling signature using one non-negative value.
void signatureAdd(long long &signature, long long value)
{
    signature = (signature * 31 + value) % MODSIG;
}

// Advances the specified deterministic pseudo-random generator state.
long long nextRandom(long long &state)
{
    state = (state * 48271LL) % 2147483647LL;
    return state;
}

// Returns a deterministic random integer in the inclusive range lo to hi.
int randomInRange(long long &state, int lo, int hi)
{
    return lo + int(nextRandom(state) % (hi - lo + 1));
}

// Starts a fresh random sequence for one assignment part and warms it up.
void startPart(long long &state, int id, int part)
{
    state = (long long)id * 10 + part;
    for (int i = 0; i < 10; i++) nextRandom(state);
}

// Computes the thirteen personal parameters in the exact order of the handout.
void calculateParameters(int id, int (&p)[13])
{
    p[0] = 12 + id % 7;
    p[1] = 40 + id % 31;
    p[2] = id % 2;
    p[3] = 10 + id % 6;
    p[4] = 12000 + 500 * (id % 13);
    p[5] = 12 + id % 5;
    p[6] = 16 + (id / 10) % 7;
    p[7] = 5 + (id / 100) % 3;
    p[8] = id % 8;
    p[9] = 2 + (id / 1000) % 3;
    p[10] = 3 + (id / 10000) % 4;
    p[11] = 6 + (id / 7) % 3;
    p[12] = 20 + id % 11;
}

// Prints Part 0 parameters and returns its signature.
long long printPart0(int id, int (&p)[13])
{
    const char names[13][4] = {"N", "PCT", "VAR", "M", "Q", "R", "C", "SM", "DIR", "KW", "KB", "NR", "K"};
    calculateParameters(id, p);
    cout << "PART 0 - PERSONAL PARAMETERS\n";
    for (int i = 0; i < 13; i++) cout << names[i] << " = " << p[i] << '\n';
    long long sig = 0;
    for (int i = 0; i < 13; i++) signatureAdd(sig, p[i]);
    cout << "P0 SIGNATURE = " << sig << "\n";
    return sig;
}

// Creates one new six-character mohalla code that is not already in the list.
void makeUniqueCode(long long &state, int count, char (&codes)[MAX_N][7], char (&code)[7])
{
    bool duplicate = true;
    while (duplicate) {
        code[0] = char('A' + randomInRange(state, 0, 25));
        code[1] = char('A' + randomInRange(state, 0, 25));
        int number = randomInRange(state, 100, 999);
        code[2] = '-';
        code[3] = char('0' + number / 100);
        code[4] = char('0' + number / 10 % 10);
        code[5] = char('0' + number % 10);
        code[6] = '\0';
        duplicate = false;
        for (int i = 0; i < count; i++) if (textCompare(codes[i], code) == 0) duplicate = true;
    }
}

// Generates all personal mohalla records and the Part 1 signature inputs.
void generatePeople(int id, int (&p)[13], int &n, char (&codes)[MAX_N][7], char (&types)[MAX_N], int (&sizes)[MAX_N], int (&lr)[MAX_N], int (&lc)[MAX_N], long long (&demand)[MAX_N], long long &totalDemand, long long &sig)
{
    calculateParameters(id, p); n = p[0]; totalDemand = 0; sig = 0;
    long long state; startPart(state, id, 1);
    for (int i = 0; i < n; i++) {
        int t = randomInRange(state, 1, 100), low, high, rate;
        if (t <= 8) { types[i] = 'H'; low = 50; high = 400; rate = 120; }
        else if (t <= 20) { types[i] = 'S'; low = 200; high = 1500; rate = 20; }
        else if (t <= 40) { types[i] = 'F'; low = 5; high = 60; rate = 3000; }
        else { types[i] = 'R'; low = 300; high = 6000; rate = 75; }
        sizes[i] = randomInRange(state, low, high);
        char code[7]; makeUniqueCode(state, i, codes, code);
        for (int k = 0; k < 7; k++) codes[i][k] = code[k];
        lr[i] = randomInRange(state, 0, 99); lc[i] = randomInRange(state, 0, 99);
        demand[i] = (long long)sizes[i] * rate; totalDemand += demand[i];
        int typeNumber = types[i] == 'H' ? 1 : (types[i] == 'S' ? 2 : (types[i] == 'R' ? 3 : 4));
        signatureAdd(sig, typeNumber); signatureAdd(sig, sizes[i]);
        for (int k = 0; k < 6; k++) signatureAdd(sig, (int)codes[i][k]);
        signatureAdd(sig, lr[i]); signatureAdd(sig, lc[i]); signatureAdd(sig, demand[i]);
    }
    signatureAdd(sig, totalDemand);
}

// Prints the complete Part 1 people table, category totals, and signature.
void runPeople(int id, int (&p)[13], int &n, char (&codes)[MAX_N][7], char (&types)[MAX_N], int (&sizes)[MAX_N], int (&lr)[MAX_N], int (&lc)[MAX_N], long long (&demand)[MAX_N], long long &totalDemand, long long &sig)
{
    generatePeople(id, p, n, codes, types, sizes, lr, lc, demand, totalDemand, sig);
    cout << "PART 1 - PEOPLE\nNo.  Code    Type  Size  Demand  Location\n";
    for (int i = 0; i < n; i++)
        cout << i + 1 << "    " << codes[i] << "   " << types[i] << "     " << sizes[i] << "   " << demand[i] << "   (" << lr[i] << "," << lc[i] << ")\n";
    const char order[4] = {'H', 'S', 'R', 'F'};
    for (int t = 0; t < 4; t++) {
        int count = 0; long long sum = 0;
        for (int i = 0; i < n; i++) if (types[i] == order[t]) { count++; sum += demand[i]; }
        cout << order[t] << ": " << count << " mohallas, demand " << sum << '\n';
    }
    cout << "TOTAL DEMAND D = " << totalDemand << "\nP1 SIGNATURE = " << sig << "\n";
}

// Sorts mohalla indices into the required priority and within-type order.
void sortPriority(int n, char (&types)[MAX_N], long long (&demand)[MAX_N], int var, int (&order)[MAX_N])
{
    for (int i = 0; i < n; i++) order[i] = i;
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            int a = order[j], b = order[best];
            int ta = types[a] == 'H' ? 1 : (types[a] == 'S' ? 2 : (types[a] == 'R' ? 3 : 4));
            int tb = types[b] == 'H' ? 1 : (types[b] == 'S' ? 2 : (types[b] == 'R' ? 3 : 4));
            bool before = ta < tb;
            if (ta == tb) before = var == 0 ? demand[a] < demand[b] : demand[a] > demand[b];
            if (ta == tb && demand[a] == demand[b]) before = a < b;
            if (before) best = j;
        }
        int temp = order[i]; order[i] = order[best]; order[best] = temp;
    }
}

// Allocates water by the largest-remainder method for a list of mohalla indices.
void largestRemainder(int count, int (&indices)[MAX_N], long long water, long long (&demand)[MAX_N], long long (&allocation)[MAX_N])
{
    long long sumDemand = 0, base[MAX_N], rem[MAX_N];
    for (int j = 0; j < count; j++) sumDemand += demand[indices[j]];
    if (sumDemand == 0) return;
    long long used = 0;
    for (int j = 0; j < count; j++) {
        int i = indices[j];
        base[j] = water * demand[i] / sumDemand;
        rem[j] = water * demand[i] % sumDemand;
        allocation[i] = base[j]; used += base[j];
    }
    int left = int(water - used);
    bool awarded[MAX_N] = {false};
    for (int x = 0; x < left; x++) {
        int best = -1;
        for (int j = 0; j < count; j++) if (!awarded[j]) {
            if (best == -1 || rem[j] > rem[best] || (rem[j] == rem[best] && indices[j] < indices[best])) best = j;
        }
        if (best >= 0) { allocation[indices[best]]++; awarded[best] = true; }
    }
}

// Computes FULL, ZERO, MIN percent, and AVG percent for one water allocation.
void calculateMeasures(int n, long long (&demand)[MAX_N], long long (&a)[MAX_N], int (&m)[4])
{
    m[0] = 0; m[1] = 0; m[2] = 100; long long sum = 0;
    for (int i = 0; i < n; i++) {
        int percent = int(a[i] * 100 / demand[i]);
        if (a[i] == demand[i]) m[0]++;
        if (a[i] == 0) m[1]++;
        if (percent < m[2]) m[2] = percent;
        sum += percent;
    }
    m[3] = int(sum / n);
}

// Performs binary and linear counting searches on the sorted demand array.
void countSearches(int n, long long (&sorted)[MAX_N], long long x, int &answerB, int &callsB, int &answerL, int &callsL)
{
    int lo = 0, hi = n; callsB = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2; callsB++;
        if (sorted[mid] <= x) lo = mid + 1; else hi = mid;
    }
    answerB = lo; int pos = 0; callsL = 0;
    while (pos < n) { callsL++; if (sorted[pos] > x) break; pos++; }
    answerL = pos;
}

// Calculates and prints all three water policies and returns the Part 2 signature.
long long runShare(int (&p)[13], int n, long long (&demand)[MAX_N], long long totalDemand, char (&types)[MAX_N])
{
    long long v = totalDemand * p[1] / 100, a[MAX_N] = {0}, b[MAX_N] = {0}, c[MAX_N] = {0};
    int serving[MAX_N]; sortPriority(n, types, demand, p[2], serving);
    long long left = v;
    for (int j = 0; j < n; j++) {
        int i = serving[j];
        if (left >= demand[i]) { a[i] = demand[i]; left -= demand[i]; }
        else { a[i] = left; left = 0; }
    }
    int all[MAX_N]; for (int i = 0; i < n; i++) all[i] = i;
    largestRemainder(n, all, v, demand, b);
    // Policy C: reserve at least ten percent for each mohalla, then share the remainder proportionally.
    long long reserved = 0;
    for (int i = 0; i < n; i++) { c[i] = demand[i] / 10; reserved += c[i]; }
    long long remainWeights[MAX_N];
    for (int i = 0; i < n; i++) remainWeights[i] = demand[i] - c[i];
    long long saved[MAX_N]; for (int i = 0; i < n; i++) saved[i] = demand[i];
    for (int i = 0; i < n; i++) demand[i] = remainWeights[i];
    long long extra[MAX_N] = {0};
    largestRemainder(n, all, v - reserved, demand, extra);
    for (int i = 0; i < n; i++) { c[i] += extra[i]; demand[i] = saved[i]; }
    int ma[4], mb[4], mc[4]; calculateMeasures(n, demand, a, ma); calculateMeasures(n, demand, b, mb); calculateMeasures(n, demand, c, mc);
    cout << "PART 2 - WATER SHARING\nAvailable V = " << v << "\nPolicy A serving order:";
    for (int i = 0; i < n; i++) cout << ' ' << serving[i] + 1;
    cout << "\nNo.  Demand       A            B            C\n";
    for (int i = 0; i < n; i++) cout << i + 1 << "    " << demand[i] << "    " << a[i] << "    " << b[i] << "    " << c[i] << '\n';
    cout << "A measures FULL " << ma[0] << " ZERO " << ma[1] << " MIN% " << ma[2] << " AVG% " << ma[3] << '\n';
    cout << "B measures FULL " << mb[0] << " ZERO " << mb[1] << " MIN% " << mb[2] << " AVG% " << mb[3] << '\n';
    cout << "C measures FULL " << mc[0] << " ZERO " << mc[1] << " MIN% " << mc[2] << " AVG% " << mc[3] << '\n';
    long long sorted[MAX_N]; for (int i = 0; i < n; i++) sorted[i] = demand[i];
    for (int i = 0; i < n - 1; i++) for (int j = 0; j < n - 1 - i; j++) if (sorted[j] > sorted[j + 1]) { long long t = sorted[j]; sorted[j] = sorted[j + 1]; sorted[j + 1] = t; }
    long long xs[3] = {v / n, 50000, 250000};
    long long sig = 0; signatureAdd(sig, v);
    for (int i = 0; i < n; i++) signatureAdd(sig, a[i]);
    for (int i = 0; i < n; i++) signatureAdd(sig, b[i]);
    for (int j = 0; j < 4; j++) signatureAdd(sig, ma[j]);
    for (int j = 0; j < 4; j++) signatureAdd(sig, mb[j]);
    for (int k = 0; k < 3; k++) {
        int ab, cb, al, cl; countSearches(n, sorted, xs[k], ab, cb, al, cl);
        cout << "X = " << xs[k] << ": binary answer " << ab << " (" << cb << " comparisons), linear answer " << al << " (" << cl << " comparisons)\n";
        signatureAdd(sig, xs[k]); signatureAdd(sig, ab); signatureAdd(sig, cb); signatureAdd(sig, cl);
    }
    cout << "P2 SIGNATURE = " << sig << "\n";
    return sig;
}

// Runs the recursive tanker subset search in the selected version.
void tankerSearch(int at, int m, int version, int capacity, int (&sizes)[MAX_M], int (&priority)[MAX_M], bool (&chosen)[MAX_M], bool (&bestChosen)[MAX_M], int litres, int points, int &bestLitres, int &bestPoints, long long &calls)
{
    calls++;
    if (version == 3) {
        int possible = points;
        for (int i = at; i < m; i++) possible += priority[i];
        if (possible < bestPoints) return;
    }
    if (at == m) {
        if (litres <= capacity && (points > bestPoints || (points == bestPoints && litres < bestLitres))) {
            bestPoints = points; bestLitres = litres;
            for (int i = 0; i < m; i++) bestChosen[i] = chosen[i];
        }
        return;
    }
    if (version == 1 || litres + sizes[at] <= capacity) {
        chosen[at] = true;
        tankerSearch(at + 1, m, version, capacity, sizes, priority, chosen, bestChosen, litres + sizes[at], points + priority[at], bestLitres, bestPoints, calls);
    }
    chosen[at] = false;
    tankerSearch(at + 1, m, version, capacity, sizes, priority, chosen, bestChosen, litres, points, bestLitres, bestPoints, calls);
}

// Prints the best tanker combination for one version and fills its signature data.
void solveTankerVersion(int m, int version, int capacity, int (&sizes)[MAX_M], int (&priority)[MAX_M], bool (&best)[MAX_M], int &bestL, int &bestP, long long &calls)
{
    bool current[MAX_M] = {false};
    for (int i = 0; i < MAX_M; i++) best[i] = false;
    bestL = 0; bestP = 0; calls = 0;
    tankerSearch(0, m, version, capacity, sizes, priority, current, best, 0, 0, bestL, bestP, calls);
}

// Generates tanker requests, executes three recursive methods, and prints Part 3.
long long runTanker(int id, int (&p)[13])
{
    int m = p[3], sizes[MAX_M] = {0}, priority[MAX_M] = {0};
    long long state; startPart(state, id, 3);
    cout << "PART 3 - EMERGENCY TANKER\n";
    for (int i = 0; i < m; i++) { sizes[i] = randomInRange(state, 10, 90) * 100; priority[i] = randomInRange(state, 1, 9); cout << "Request " << i + 1 << ": " << sizes[i] << " litres, priority " << priority[i] << '\n'; }
    bool best[3][MAX_M]; int bestL[3], bestP[3]; long long calls[3];
    for (int v = 1; v <= 3; v++) solveTankerVersion(m, v, p[4], sizes, priority, best[v - 1], bestL[v - 1], bestP[v - 1], calls[v - 1]);
    cout << "Best group:"; for (int i = 0; i < m; i++) if (best[0][i]) cout << ' ' << i + 1;
    cout << " (" << bestL[0] << " litres, priority " << bestP[0] << ")\n";
    cout << "Calls: Version 1 = " << calls[0] << ", Version 2 = " << calls[1] << ", Version 3 = " << calls[2] << '\n';
    cout << "SAME ANSWER IN ALL VERSIONS: " << ((bestL[0] == bestL[1] && bestL[1] == bestL[2] && bestP[0] == bestP[1] && bestP[1] == bestP[2]) ? "YES" : "NO") << '\n';
    int q4 = (sizes[0] + sizes[1] + sizes[2] + sizes[3]) / 2;
    bool smallBest[MAX_M]; int smallL, smallP; long long smallCalls;
    solveTankerVersion(4, 2, q4, sizes, priority, smallBest, smallL, smallP, smallCalls);
    cout << "Small test Q4 = " << q4 << ", best group:";
    for (int i = 0; i < 4; i++) if (smallBest[i]) cout << ' ' << i + 1;
    cout << " (priority " << smallP << ", litres " << smallL << "), calls " << smallCalls << '\n';
    long long sig = 0;
    for (int i = 0; i < m; i++) { signatureAdd(sig, sizes[i]); signatureAdd(sig, priority[i]); }
    for (int i = 0; i < m; i++) if (best[0][i]) signatureAdd(sig, i + 1);
    signatureAdd(sig, bestP[0]); signatureAdd(sig, bestL[0]);
    signatureAdd(sig, calls[0]); signatureAdd(sig, calls[1]); signatureAdd(sig, calls[2]); signatureAdd(sig, q4);
    for (int i = 0; i < 4; i++) if (smallBest[i]) signatureAdd(sig, i + 1);
    signatureAdd(sig, smallP); signatureAdd(sig, smallL); signatureAdd(sig, smallCalls);
    cout << "P3 SIGNATURE = " << sig << "\n";
    return sig;
}

// Returns the ordered direction offset for one position in the user's NESW order.
void directionOffset(int dir, int position, int &dr, int &dc)
{
    const int rows[8][4] = {{-1,0,1,0},{0,1,0,-1},{1,0,-1,0},{0,-1,0,1},{-1,0,1,0},{0,1,0,-1},{1,0,-1,0},{0,-1,0,1}};
    const int cols[8][4] = {{0,1,0,-1},{1,0,-1,0},{0,-1,0,1},{-1,0,1,0},{0,-1,0,1},{-1,0,1,0},{0,1,0,-1},{1,0,-1,0}};
    dr = rows[dir][position]; dc = cols[dir][position];
}

// Finds the first strictly lowest non-rock neighbour, preserving direction priority.
void lowerNeighbour(int r, int c, int rows, int cols, int dir, int (&h)[MAX_R][MAX_C], int (&kind)[MAX_R][MAX_C], int &nr, int &nc, int &found)
{
    int lowest = h[r][c]; found = 0; nr = r; nc = c;
    for (int k = 0; k < 4; k++) {
        int dr, dc; directionOffset(dir, k, dr, dc);
        int rr = r + dr, cc = c + dc;
        if (rr >= 0 && rr < rows && cc >= 0 && cc < cols && kind[rr][cc] != 2 && h[rr][cc] < lowest) {
            lowest = h[rr][cc]; nr = rr; nc = cc; found = 1;
        }
    }
}

// Recursively finds a sink and saves every result for later calls.
void findSinkMemory(int r, int c, int rows, int cols, int dir, int (&h)[MAX_R][MAX_C], int (&kind)[MAX_R][MAX_C], int (&memoR)[MAX_R][MAX_C], int (&memoC)[MAX_R][MAX_C], int &sr, int &sc, long long &calls)
{
    calls++;
    if (memoR[r][c] != -1) { sr = memoR[r][c]; sc = memoC[r][c]; return; }
    int nr, nc, found;
    if (kind[r][c] == 1) found = 0;
    else lowerNeighbour(r, c, rows, cols, dir, h, kind, nr, nc, found);
    if (kind[r][c] == 1 || !found) { sr = r; sc = c; }
    else findSinkMemory(nr, nc, rows, cols, dir, h, kind, memoR, memoC, sr, sc, calls);
    memoR[r][c] = sr; memoC[r][c] = sc;
}

// Recursively finds a sink without saving previously computed results.
void findSinkNoMemory(int r, int c, int rows, int cols, int dir, int (&h)[MAX_R][MAX_C], int (&kind)[MAX_R][MAX_C], int &sr, int &sc, long long &calls)
{
    calls++;
    int nr = r, nc = c, found = 0;
    if (kind[r][c] != 1) lowerNeighbour(r, c, rows, cols, dir, h, kind, nr, nc, found);
    if (kind[r][c] == 1 || !found) { sr = r; sc = c; }
    else findSinkNoMemory(nr, nc, rows, cols, dir, h, kind, sr, sc, calls);
}

// Names the sinks by height, row, and column and maps every non-rock cell to a basin.
void assignBasins(int rows, int cols, int (&h)[MAX_R][MAX_C], int (&kind)[MAX_R][MAX_C], int (&memoR)[MAX_R][MAX_C], int (&memoC)[MAX_R][MAX_C], char (&basin)[MAX_R][MAX_C], int (&sinkRows)[MAX_CELLS], int (&sinkCols)[MAX_CELLS], int (&sinkHeights)[MAX_CELLS], int (&cellCounts)[MAX_CELLS], long long (&water)[MAX_CELLS], int &basinCount, int (&nameChars)[MAX_CELLS])
{
    basinCount = 0;
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) {
        if (kind[r][c] != 2 && memoR[r][c] == r && memoC[r][c] == c) {
            int pos = basinCount++;
            sinkRows[pos] = r; sinkCols[pos] = c; sinkHeights[pos] = h[r][c];
            cellCounts[pos] = 0; water[pos] = 0;
        }
    }
    for (int i = 0; i < basinCount - 1; i++) for (int j = 0; j < basinCount - 1 - i; j++) {
        bool swapNeeded = sinkHeights[j] > sinkHeights[j + 1] ||
            (sinkHeights[j] == sinkHeights[j + 1] && sinkRows[j] > sinkRows[j + 1]) ||
            (sinkHeights[j] == sinkHeights[j + 1] && sinkRows[j] == sinkRows[j + 1] && sinkCols[j] > sinkCols[j + 1]);
        if (swapNeeded) {
            int t = sinkRows[j]; sinkRows[j] = sinkRows[j + 1]; sinkRows[j + 1] = t;
            t = sinkCols[j]; sinkCols[j] = sinkCols[j + 1]; sinkCols[j + 1] = t;
            t = sinkHeights[j]; sinkHeights[j] = sinkHeights[j + 1]; sinkHeights[j + 1] = t;
        }
    }
    for (int i = 0; i < basinCount; i++) nameChars[i] = i < 26 ? 'A' + i : 'a' + i - 26;
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) {
        if (kind[r][c] == 2) { basin[r][c] = '#'; continue; }
        for (int b = 0; b < basinCount; b++) if (memoR[r][c] == sinkRows[b] && memoC[r][c] == sinkCols[b]) {
            basin[r][c] = char(nameChars[b]); cellCounts[b]++; break;
        }
    }
}

// Builds the flow-arrow grid from each cell's selected lower neighbour.
void makeFlowMap(int rows, int cols, int dir, int (&h)[MAX_R][MAX_C], int (&kind)[MAX_R][MAX_C], char (&flow)[MAX_R][MAX_C])
{
    const char arrows[4] = {'^', '>', 'v', '<'};
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) {
        if (kind[r][c] == 2) { flow[r][c] = '#'; continue; }
        if (kind[r][c] == 1) { flow[r][c] = 'W'; continue; }
        int nr, nc, found; lowerNeighbour(r, c, rows, cols, dir, h, kind, nr, nc, found);
        if (!found) flow[r][c] = 'o';
        else {
            int dr = nr - r, dc = nc - c;
            if (dr == -1) flow[r][c] = arrows[0];
            else if (dc == 1) flow[r][c] = arrows[1];
            else if (dr == 1) flow[r][c] = arrows[2];
            else flow[r][c] = arrows[3];
        }
    }
}

// Runs both sink algorithms, creates basin labels, and calculates basin water.
void processMap(int rows, int cols, int dir, int (&h)[MAX_R][MAX_C], int (&kind)[MAX_R][MAX_C], int (&rain)[MAX_R][MAX_C], int (&memoR)[MAX_R][MAX_C], int (&memoC)[MAX_R][MAX_C], char (&basin)[MAX_R][MAX_C], char (&flow)[MAX_R][MAX_C], int (&sinkRows)[MAX_CELLS], int (&sinkCols)[MAX_CELLS], int (&sinkHeights)[MAX_CELLS], int (&cellCounts)[MAX_CELLS], long long (&water)[MAX_CELLS], int &basinCount, int (&nameChars)[MAX_CELLS], long long &callsMem, long long &callsNo)
{
    callsMem = 0; callsNo = 0;
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) { memoR[r][c] = -1; memoC[r][c] = -1; }
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) if (kind[r][c] != 2) {
        int sr, sc; findSinkMemory(r, c, rows, cols, dir, h, kind, memoR, memoC, sr, sc, callsMem);
        findSinkNoMemory(r, c, rows, cols, dir, h, kind, sr, sc, callsNo);
    }
    assignBasins(rows, cols, h, kind, memoR, memoC, basin, sinkRows, sinkCols, sinkHeights, cellCounts, water, basinCount, nameChars);
    for (int b = 0; b < basinCount; b++) water[b] = 0;
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) if (kind[r][c] != 2) {
        for (int b = 0; b < basinCount; b++) if (basin[r][c] == nameChars[b]) water[b] += (long long)rain[r][c] * 200;
    }
    makeFlowMap(rows, cols, dir, h, kind, flow);
}

// Prints a character grid with one space between neighbouring cells.
void printCharGrid(int rows, int cols, char (&grid)[MAX_R][MAX_C])
{
    for (int r = 0; r < rows; r++) { for (int c = 0; c < cols; c++) cout << grid[r][c] << ' '; cout << '\n'; }
}

// Generates the personalized Quetta height map, rain, wells, and rocks.
void generateMap(int id, int (&p)[13], int (&h)[MAX_R][MAX_C], int (&kind)[MAX_R][MAX_C], int (&rain)[MAX_R][MAX_C])
{
    int rows = p[5], cols = p[6]; long long state; startPart(state, id, 4);
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) { h[r][c] = randomInRange(state, 0, 499); kind[r][c] = 0; rain[r][c] = 0; }
    int temp[MAX_R][MAX_C];
    for (int round = 0; round < p[7]; round++) {
        for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) {
            int sum = h[r][c], count = 1;
            if (r > 0) { sum += h[r - 1][c]; count++; }
            if (c + 1 < cols) { sum += h[r][c + 1]; count++; }
            if (r + 1 < rows) { sum += h[r + 1][c]; count++; }
            if (c > 0) { sum += h[r][c - 1]; count++; }
            temp[r][c] = sum / count;
        }
        for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) h[r][c] = temp[r][c];
    }
    int cr = randomInRange(state, 0, rows - 1), cc = randomInRange(state, 0, cols - 1);
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) {
        int dr = r - cr; if (dr < 0) dr = -dr;
        int dc = c - cc; if (dc < 0) dc = -dc;
        h[r][c] += 12 * (dr + dc);
    }
    for (int z = 0; z < p[9]; z++) {
        int r, c; do { r = randomInRange(state, 0, rows - 1); c = randomInRange(state, 0, cols - 1); } while (kind[r][c] != 0);
        kind[r][c] = 1;
    }
    for (int z = 0; z < p[10]; z++) {
        int r, c; do { r = randomInRange(state, 0, rows - 1); c = randomInRange(state, 0, cols - 1); } while (kind[r][c] != 0);
        kind[r][c] = 2;
    }
    int sr = randomInRange(state, 0, rows - 1), sc = randomInRange(state, 0, cols - 1), amount = randomInRange(state, 60, 120);
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) {
        int dr = r - sr; if (dr < 0) dr = -dr;
        int dc = c - sc; if (dc < 0) dc = -dc;
        int value = amount - 6 * (dr + dc);
        if (value < 0 || kind[r][c] == 2) value = 0;
        rain[r][c] = value;
    }
}

// Runs Part 4 and returns the signature after printing the maps and basin table.
long long runMap(int id, int (&p)[13], int (&h)[MAX_R][MAX_C], int (&kind)[MAX_R][MAX_C], int (&rain)[MAX_R][MAX_C], int (&memoR)[MAX_R][MAX_C], int (&memoC)[MAX_R][MAX_C], char (&basin)[MAX_R][MAX_C], char (&flow)[MAX_R][MAX_C], int (&sinkRows)[MAX_CELLS], int (&sinkCols)[MAX_CELLS], int (&sinkHeights)[MAX_CELLS], int (&cellCounts)[MAX_CELLS], long long (&water)[MAX_CELLS], int &basinCount, int (&nameChars)[MAX_CELLS], long long &callsMem, long long &callsNo)
{
    int rows = p[5], cols = p[6]; generateMap(id, p, h, kind, rain);
    processMap(rows, cols, p[8], h, kind, rain, memoR, memoC, basin, flow, sinkRows, sinkCols, sinkHeights, cellCounts, water, basinCount, nameChars, callsMem, callsNo);
    cout << "PART 4 - MAP\nHEIGHT MAP\n";
    for (int r = 0; r < rows; r++) { for (int c = 0; c < cols; c++) cout << setw(4) << h[r][c]; cout << '\n'; }
    cout << "FLOW MAP\n"; printCharGrid(rows, cols, flow);
    cout << "BASIN MAP\n"; printCharGrid(rows, cols, basin);
    cout << "BASINS\nName Sink(row,col) Height Type Cells Water(litres)\n";
    long long sig = 0;
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) signatureAdd(sig, h[r][c]);
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) signatureAdd(sig, (int)basin[r][c]);
    for (int b = 0; b < basinCount; b++) {
        bool well = kind[sinkRows[b]][sinkCols[b]] == 1;
        cout << char(nameChars[b]) << "    (" << sinkRows[b] << ',' << sinkCols[b] << ")    " << sinkHeights[b] << "    " << (well ? "WELL" : "NATURAL") << "    " << cellCounts[b] << "    " << water[b] << '\n';
        signatureAdd(sig, sinkRows[b]); signatureAdd(sig, sinkCols[b]); signatureAdd(sig, cellCounts[b]); signatureAdd(sig, water[b]);
    }
    cout << "Calls with memory = " << callsMem << ", without memory = " << callsNo << '\n';
    signatureAdd(sig, callsMem); signatureAdd(sig, callsNo);
    cout << "P4 SIGNATURE = " << sig << "\n";
    return sig;
}

// Multiplies two reservoir matrices modulo 1000003 and increments the multiplication count.
void multiplyMatrices(int n, long long (&a)[MAX_RES][MAX_RES], long long (&b)[MAX_RES][MAX_RES], long long (&out)[MAX_RES][MAX_RES], long long &multiplications)
{
    long long temp[MAX_RES][MAX_RES] = {{0}};
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
        long long sum = 0;
        for (int k = 0; k < n; k++) sum = (sum + a[i][k] * b[k][j]) % MODWALK;
        temp[i][j] = sum;
    }
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) out[i][j] = temp[i][j];
    multiplications++;
}

// Copies an adjacency or walk matrix into another fixed-size matrix.
void copyMatrix(int n, long long (&from)[MAX_RES][MAX_RES], long long (&to)[MAX_RES][MAX_RES])
{
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) to[i][j] = from[i][j];
}

// Computes A to the k power recursively using repeated squaring.
void powerMatrix(int n, int k, long long (&a)[MAX_RES][MAX_RES], long long (&out)[MAX_RES][MAX_RES], long long &multiplications)
{
    if (k == 1) { copyMatrix(n, a, out); return; }
    long long half[MAX_RES][MAX_RES] = {{0}}, product[MAX_RES][MAX_RES] = {{0}};
    powerMatrix(n, k / 2, a, half, multiplications);
    multiplyMatrices(n, half, half, product, multiplications);
    if (k % 2 == 1) {
        long long extra[MAX_RES][MAX_RES] = {{0}};
        multiplyMatrices(n, product, a, extra, multiplications);
        copyMatrix(n, extra, out);
    } else copyMatrix(n, product, out);
}

// Builds the cofactor minor after removing row zero and one selected column.
void makeMinor(int size, int excluded, long long (&matrix)[MAX_RES][MAX_RES], long long (&minor)[MAX_RES][MAX_RES])
{
    for (int r = 1; r < size; r++) {
        int cc = 0;
        for (int c = 0; c < size; c++) if (c != excluded) minor[r - 1][cc++] = matrix[r][c];
    }
}

// Computes a determinant by recursive expansion along row zero and counts every call.
long long determinant(int size, long long (&matrix)[MAX_RES][MAX_RES], long long &calls)
{
    calls++;
    if (size == 1) return matrix[0][0];
    long long answer = 0;
    for (int c = 0; c < size; c++) {
        long long minor[MAX_RES][MAX_RES] = {{0}};
        makeMinor(size, c, matrix, minor);
        long long term = matrix[0][c] * determinant(size - 1, minor, calls);
        if (c % 2 == 0) answer += term; else answer -= term;
    }
    return answer;
}

// Recursively visits every reservoir reachable through the selected pipe group.
void visitSelected(int at, int n, int edges, int (&eu)[MAX_EDGES], int (&ev)[MAX_EDGES], bool (&selected)[MAX_EDGES], bool (&visited)[MAX_RES])
{
    visited[at] = true;
    for (int e = 0; e < edges; e++) if (selected[e]) {
        int next = -1;
        if (eu[e] == at) next = ev[e];
        else if (ev[e] == at) next = eu[e];
        if (next >= 0 && next < n && !visited[next]) visitSelected(next, n, edges, eu, ev, selected, visited);
    }
}

// Checks whether a selected set of n-1 pipes connects every reservoir.
bool selectedIsConnected(int n, int edges, int (&eu)[MAX_EDGES], int (&ev)[MAX_EDGES], bool (&selected)[MAX_EDGES])
{
    bool visited[MAX_RES] = {false};
    visitSelected(0, n, edges, eu, ev, selected, visited);
    for (int i = 0; i < n; i++) if (!visited[i]) return false;
    return true;
}

// Enumerates every group of n-1 pipes and counts connected groups as pipe plans.
void enumeratePipeGroups(int start, int chosen, int n, int edges, int (&eu)[MAX_EDGES], int (&ev)[MAX_EDGES], bool (&selected)[MAX_EDGES], long long &groups, long long &plans)
{
    if (chosen == n - 1) {
        groups++;
        if (selectedIsConnected(n, edges, eu, ev, selected)) plans++;
        return;
    }
    for (int e = start; e <= edges - ((n - 1) - chosen); e++) {
        selected[e] = true;
        enumeratePipeGroups(e + 1, chosen + 1, n, edges, eu, ev, selected, groups, plans);
        selected[e] = false;
    }
}

// Generates the personalized undirected pipe network using the Part 5 random sequence.
void generatePipes(int id, int n, int (&adj)[MAX_RES][MAX_RES], int (&eu)[MAX_EDGES], int (&ev)[MAX_EDGES], int &edges)
{
    for (int i = 0; i < MAX_RES; i++) for (int j = 0; j < MAX_RES; j++) adj[i][j] = 0;
    edges = 0; long long state; startPart(state, id, 5);
    for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (randomInRange(state, 1, 100) <= 40) {
        adj[u][v] = 1; adj[v][u] = 1; eu[edges] = u; ev[edges] = v; edges++;
    }
    for (int v = 1; v < n; v++) {
        bool hasPrevious = false;
        for (int u = 0; u < v; u++) if (adj[u][v]) hasPrevious = true;
        if (!hasPrevious) { adj[v - 1][v] = 1; adj[v][v - 1] = 1; eu[edges] = v - 1; ev[edges] = v; edges++; }
    }
    for (int i = 0; i < edges - 1; i++) for (int j = 0; j < edges - 1 - i; j++)
        if (eu[j] > eu[j + 1] || (eu[j] == eu[j + 1] && ev[j] > ev[j + 1])) {
            int t = eu[j]; eu[j] = eu[j + 1]; eu[j + 1] = t;
            t = ev[j]; ev[j] = ev[j + 1]; ev[j + 1] = t;
        }
}

// Calculates the Kirchhoff determinant and exhaustive pipe-plan count for a network.
void calculatePipePlans(int n, int edges, int (&adj)[MAX_RES][MAX_RES], int (&eu)[MAX_EDGES], int (&ev)[MAX_EDGES], long long &plansDet, long long &detCalls, long long &groups, long long &plansTry)
{
    long long laplacian[MAX_RES][MAX_RES] = {{0}};
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
        if (i == j) { for (int k = 0; k < n; k++) laplacian[i][i] += adj[i][k]; }
        else if (adj[i][j]) laplacian[i][j] = -1;
    }
    long long reduced[MAX_RES][MAX_RES] = {{0}};
    for (int i = 0; i < n - 1; i++) for (int j = 0; j < n - 1; j++) reduced[i][j] = laplacian[i][j];
    detCalls = 0; plansDet = determinant(n - 1, reduced, detCalls);
    bool selected[MAX_EDGES] = {false}; groups = 0; plansTry = 0;
    enumeratePipeGroups(0, 0, n, edges, eu, ev, selected, groups, plansTry);
}

// Runs Part 5 matrix calculations, both spanning-tree methods, and the signature.
long long runPipes(int id, int (&p)[13], int (&adj)[MAX_RES][MAX_RES], int (&eu)[MAX_EDGES], int (&ev)[MAX_EDGES], int &edges, long long (&walks)[MAX_RES][MAX_RES])
{
    int n = p[11], k = p[12]; generatePipes(id, n, adj, eu, ev, edges);
    cout << "PART 5 - CONNECT THE RESERVOIRS\nPipe list:";
    long long sig = 0; signatureAdd(sig, n); signatureAdd(sig, edges);
    for (int e = 0; e < edges; e++) { cout << ' ' << char('A' + eu[e]) << char('A' + ev[e]); signatureAdd(sig, eu[e]); signatureAdd(sig, ev[e]); }
    cout << "\nADJACENCY MATRIX\n";
    long long a[MAX_RES][MAX_RES] = {{0}};
    for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) { a[i][j] = adj[i][j]; cout << adj[i][j] << ' '; } cout << '\n'; }
    long long a2[MAX_RES][MAX_RES] = {{0}}, tempCount = 0;
    multiplyMatrices(n, a, a, a2, tempCount);
    cout << "Diagonal of A^2:";
    for (int i = 0; i < n; i++) cout << ' ' << a2[i][i];
    cout << "\nDegree at each reservoir:";
    for (int i = 0; i < n; i++) { int degree = 0; for (int j = 0; j < n; j++) degree += adj[i][j]; cout << ' ' << degree; }
    long long repeated[MAX_RES][MAX_RES] = {{0}}; copyMatrix(n, a, repeated);
    long long mult1 = 0;
    for (int x = 1; x < k; x++) { long long next[MAX_RES][MAX_RES] = {{0}}; multiplyMatrices(n, repeated, a, next, mult1); copyMatrix(n, next, repeated); }
    long long mult2 = 0; powerMatrix(n, k, a, walks, mult2);
    cout << "\nW = A^" << k << " (repeated method)\n";
    for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) cout << walks[i][j] << ' '; cout << '\n'; }
    cout << "Multiplications: Method 1 = " << mult1 << ", Method 2 = " << mult2 << '\n';
    long long plansDet, detCalls, groups, plansTry;
    calculatePipePlans(n, edges, adj, eu, ev, plansDet, detCalls, groups, plansTry);
    cout << "Pipe plans: determinant " << plansDet << ", exhaustive " << plansTry << " (det calls " << detCalls << ", groups checked " << groups << ")\n";
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) signatureAdd(sig, walks[i][j]);
    signatureAdd(sig, mult1); signatureAdd(sig, mult2); signatureAdd(sig, plansDet); signatureAdd(sig, detCalls); signatureAdd(sig, groups); signatureAdd(sig, plansTry);
    cout << "P5 SIGNATURE = " << sig << "\n";
    return sig;
}

// Builds an adjacency matrix for a user-supplied TESTPIPES network and prints both plan counts.
void runTestPipes(int n, int edges, int (&eu)[MAX_EDGES], int (&ev)[MAX_EDGES])
{
    int adj[MAX_RES][MAX_RES] = {{0}};
    for (int e = 0; e < edges; e++) { adj[eu[e]][ev[e]] = 1; adj[ev[e]][eu[e]] = 1; }
    long long pd, dc, groups, pt;
    calculatePipePlans(n, edges, adj, eu, ev, pd, dc, groups, pt);
    cout << "TESTPIPES: determinant plans = " << pd << ", exhaustive plans = " << pt << ", det calls = " << dc << ", groups checked = " << groups << '\n';
}

// Appends one character to a null-terminated report buffer.
void appendCharacter(char (&text)[1000], int &length, char value)
{
    if (length < 998) { text[length] = value; length++; text[length] = '\0'; }
}

// Appends a non-negative whole number as decimal digits to the report buffer.
void appendNumber(char (&text)[1000], int &length, int value)
{
    char digits[12]; int count = 0;
    if (value == 0) digits[count++] = '0';
    while (value > 0) { digits[count++] = char('0' + value % 10); value /= 10; }
    for (int i = count - 1; i >= 0; i--) appendCharacter(text, length, digits[i]);
}

// Creates the six-digit personal ID text, including leading zeroes.
void makeSixDigitID(int id, char (&digits)[7])
{
    for (int i = 5; i >= 0; i--) { digits[i] = char('0' + id % 10); id /= 10; }
    digits[6] = '\0';
}

// Builds, decodes, and verifies the SMS basin-map report.
void buildSmsReport(int id, int rows, int cols, char (&basin)[MAX_R][MAX_C], char (&report)[1000], int &length, int &sms, long long &hash, bool &roundTrip)
{
    length = 0; report[0] = '\0';
    char idText[7]; makeSixDigitID(id, idText);
    for (int i = 0; i < 5; i++) appendCharacter(report, length, "KAREZ"[i]);
    for (int i = 0; i < 6; i++) appendCharacter(report, length, idText[i]);
    appendCharacter(report, length, ':');
    for (int r = 0; r < rows; r++) {
        if (r > 0) appendCharacter(report, length, '/');
        int c = 0;
        while (c < cols) {
            int run = 1;
            while (c + run < cols && basin[r][c + run] == basin[r][c]) run++;
            if (run > 1) appendNumber(report, length, run);
            appendCharacter(report, length, basin[r][c]); c += run;
        }
    }
    sms = (length + 159) / 160; hash = 0;
    for (int i = 0; i < length; i++) hash = (hash * 131 + (unsigned char)report[i]) % MODSIG;
    char decoded[MAX_R][MAX_C]; int pos = 12; roundTrip = true;
    for (int r = 0; r < rows; r++) {
        int c = 0;
        while (c < cols && pos < length) {
            int count = 0;
            if (report[pos] >= '0' && report[pos] <= '9') {
                while (pos < length && report[pos] >= '0' && report[pos] <= '9') { count = count * 10 + report[pos] - '0'; pos++; }
            } else count = 1;
            if (pos >= length || report[pos] == '/') { roundTrip = false; break; }
            char value = report[pos++];
            for (int k = 0; k < count && c < cols; k++) decoded[r][c++] = value;
        }
        if (c != cols) roundTrip = false;
        if (r + 1 < rows) { if (pos < length && report[pos] == '/') pos++; else roundTrip = false; }
    }
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) if (decoded[r][c] != basin[r][c]) roundTrip = false;
}

// Assigns every mohalla to a basin and distributes basin water according to the handout.
void allocateBasinSupply(int n, int rows, int cols, int basinCount, int (&lr)[MAX_N], int (&lc)[MAX_N], int (&kind)[MAX_R][MAX_C], char (&basin)[MAX_R][MAX_C], int (&names)[MAX_CELLS], long long (&demand)[MAX_N], long long (&basinWater)[MAX_CELLS], int (&mohallaBasin)[MAX_N], long long (&received)[MAX_N], int &cutOff, long long &delivered, long long &remaining)
{
    int lists[MAX_CELLS][MAX_N] = {{0}}, listCount[MAX_CELLS] = {0}; cutOff = 0; delivered = 0; remaining = 0;
    for (int i = 0; i < n; i++) {
        int r = lr[i] * rows / 100, c = lc[i] * cols / 100;
        if (kind[r][c] == 2) { mohallaBasin[i] = -1; cutOff++; }
        else {
            mohallaBasin[i] = -1;
            for (int b = 0; b < basinCount; b++) if (basin[r][c] == names[b]) mohallaBasin[i] = b;
            if (mohallaBasin[i] >= 0) lists[mohallaBasin[i]][listCount[mohallaBasin[i]]++] = i;
        }
    }
    for (int b = 0; b < basinCount; b++) {
        long long groupDemand = 0; int count = listCount[b], indices[MAX_N];
        for (int j = 0; j < count; j++) { indices[j] = lists[b][j]; groupDemand += demand[indices[j]]; }
        if (groupDemand <= basinWater[b]) for (int j = 0; j < count; j++) received[indices[j]] = demand[indices[j]];
        else largestRemainder(count, indices, basinWater[b], demand, received);
        for (int j = 0; j < count; j++) delivered += received[indices[j]];
        long long used = 0;
        for (int j = 0; j < count; j++) used += received[indices[j]];
        remaining += basinWater[b] - used;
    }
}

// Prints basin supply by mohalla and calculates the Part 6 signature.
long long printBasinSupply(int n, int (&mohallaBasin)[MAX_N], int (&names)[MAX_CELLS], char (&codes)[MAX_N][7], long long (&demand)[MAX_N], long long (&received)[MAX_N], int reportLength, int sms, long long hash, long long delivered, int cutOff, long long remaining)
{
    cout << "MOHALLA SUPPLY\nNo. Code   Basin Demand Received Percent\n";
    long long sig = 0; signatureAdd(sig, reportLength); signatureAdd(sig, sms); signatureAdd(sig, hash);
    for (int i = 0; i < n; i++) {
        char basinName = mohallaBasin[i] < 0 ? '#' : char(names[mohallaBasin[i]]);
        int percent = int(received[i] * 100 / demand[i]);
        cout << i + 1 << "   " << codes[i] << "   " << basinName << "   " << demand[i] << "   " << received[i] << "   " << percent << "%\n";
        signatureAdd(sig, (int)basinName); signatureAdd(sig, received[i]);
    }
    cout << "Delivered = " << delivered << ", cut off mohallas = " << cutOff << ", water left = " << remaining << '\n';
    signatureAdd(sig, delivered); signatureAdd(sig, remaining);
    cout << "P6 SIGNATURE = " << sig << "\n";
    return sig;
}

// Runs Part 6 basin supply and prints the compressed SMS report and delivery totals.
long long runReport(int id, int (&p)[13])
{
    int n, sizes[MAX_N], lr[MAX_N], lc[MAX_N], rows = p[5], cols = p[6], localP[13];
    char codes[MAX_N][7], types[MAX_N]; long long demand[MAX_N], totalDemand, p1sig;
    generatePeople(id, localP, n, codes, types, sizes, lr, lc, demand, totalDemand, p1sig);
    int h[MAX_R][MAX_C] = {{0}}, kind[MAX_R][MAX_C] = {{0}}, rain[MAX_R][MAX_C] = {{0}};
    generateMap(id, p, h, kind, rain);
    int mr[MAX_R][MAX_C], mc[MAX_R][MAX_C], sr[MAX_CELLS], sc[MAX_CELLS], sh[MAX_CELLS], cells[MAX_CELLS], names[MAX_CELLS];
    char basin[MAX_R][MAX_C], flow[MAX_R][MAX_C]; long long basinWater[MAX_CELLS], cm, cn; int basinCount;
    processMap(rows, cols, p[8], h, kind, rain, mr, mc, basin, flow, sr, sc, sh, cells, basinWater, basinCount, names, cm, cn);
    char report[1000]; int reportLength, sms; long long hash; bool roundTrip;
    buildSmsReport(id, rows, cols, basin, report, reportLength, sms, hash, roundTrip);
    cout << "PART 6 - CONTROL ROOM REPORT\nSMS TEXT: " << report << '\n';
    cout << "Length = " << reportLength << ", SMS needed = " << sms << ", hash = " << hash << '\n';
    cout << "ROUND TRIP: " << (roundTrip ? "OK" : "FAILED") << '\n';
    int mohallaBasin[MAX_N], cutOff; long long received[MAX_N] = {0}, delivered, remaining;
    allocateBasinSupply(n, rows, cols, basinCount, lr, lc, kind, basin, names, demand, basinWater, mohallaBasin, received, cutOff, delivered, remaining);
    return printBasinSupply(n, mohallaBasin, names, codes, demand, received, reportLength, sms, hash, delivered, cutOff, remaining);
}

// Compares the two letters, hyphen, and three-digit number as four code fields.
bool compareCodeFields(const char stored[7], const char wanted[101], int &comparisons)
{
    for (int i = 0; i < 3; i++) {
        comparisons++;
        if (wanted[i] == '\0' || stored[i] != wanted[i]) return false;
    }
    int storedNumber = (stored[3] - '0') * 100 + (stored[4] - '0') * 10 + stored[5] - '0';
    int wantedNumber = 0;
    for (int i = 3; i < 6; i++) {
        if (wanted[i] < '0' || wanted[i] > '9') { comparisons++; return false; }
        wantedNumber = wantedNumber * 10 + wanted[i] - '0';
    }
    comparisons++;
    return wanted[6] == '\0' && storedNumber == wantedNumber;
}

// Searches the generated mohalla codes and reports the matching field-comparison count.
void runFind(int id, char requested[])
{
    int n, sizes[MAX_N], lr[MAX_N], lc[MAX_N]; char codes[MAX_N][7], types[MAX_N];
    long long demand[MAX_N], total, sig; int localP[13];
    generatePeople(id, localP, n, codes, types, sizes, lr, lc, demand, total, sig);
    textUpper(requested); int comparisons = 0, found = -1;
    for (int i = 0; i < n; i++) if (compareCodeFields(codes[i], requested, comparisons)) { found = i; break; }
    if (found < 0) cout << "FIND: code not found after " << comparisons << " comparisons\n";
    else cout << "FIND: mohalla " << found + 1 << " (" << codes[found] << "), type " << types[found] << ", demand " << demand[found] << ", " << comparisons << " comparisons\n";
}

// Executes a small user-provided height map without wells, rocks, or rain.
void runTestMap(int rows, int cols, int dir)
{
    int h[MAX_R][MAX_C] = {{0}}, kind[MAX_R][MAX_C] = {{0}}, rain[MAX_R][MAX_C] = {{0}};
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) cin >> h[r][c];
    cin.ignore(1000, '\n');
    int memoR[MAX_R][MAX_C], memoC[MAX_R][MAX_C], sinkRows[MAX_CELLS], sinkCols[MAX_CELLS], sinkHeights[MAX_CELLS], cellCounts[MAX_CELLS], names[MAX_CELLS];
    char basin[MAX_R][MAX_C], flow[MAX_R][MAX_C]; long long water[MAX_CELLS]; int basinCount; long long cm, cn;
    processMap(rows, cols, dir, h, kind, rain, memoR, memoC, basin, flow, sinkRows, sinkCols, sinkHeights, cellCounts, water, basinCount, names, cm, cn);
    cout << "TESTMAP FLOW\n"; printCharGrid(rows, cols, flow);
    cout << "TESTMAP BASINS\n"; printCharGrid(rows, cols, basin);
    cout << "Basin table: name sink-row sink-col height cells\n";
    for (int b = 0; b < basinCount; b++) cout << char(names[b]) << ' ' << sinkRows[b] << ' ' << sinkCols[b] << ' ' << sinkHeights[b] << ' ' << cellCounts[b] << '\n';
    cout << "Calls with memory = " << cm << ", without memory = " << cn << '\n';
}

// Runs all seven parts in order and prints the combined FINAL signature.
void runAllParts(int id)
{
    int p[13], n, sizes[MAX_N], lr[MAX_N], lc[MAX_N];
    char codes[MAX_N][7], types[MAX_N]; long long demand[MAX_N], totalDemand, sig1;
    long long signatures[7]; signatures[0] = printPart0(id, p);
    runPeople(id, p, n, codes, types, sizes, lr, lc, demand, totalDemand, sig1); signatures[1] = sig1;
    signatures[2] = runShare(p, n, demand, totalDemand, types);
    signatures[3] = runTanker(id, p);
    int h[MAX_R][MAX_C] = {{0}}, kind[MAX_R][MAX_C] = {{0}}, rain[MAX_R][MAX_C] = {{0}};
    int memoR[MAX_R][MAX_C], memoC[MAX_R][MAX_C], sr[MAX_CELLS], sc[MAX_CELLS], sh[MAX_CELLS], cells[MAX_CELLS], names[MAX_CELLS];
    char basin[MAX_R][MAX_C], flow[MAX_R][MAX_C]; long long water[MAX_CELLS], cm, cn; int basinCount;
    signatures[4] = runMap(id, p, h, kind, rain, memoR, memoC, basin, flow, sr, sc, sh, cells, water, basinCount, names, cm, cn);
    int adj[MAX_RES][MAX_RES], eu[MAX_EDGES], ev[MAX_EDGES], edges; long long walks[MAX_RES][MAX_RES];
    signatures[5] = runPipes(id, p, adj, eu, ev, edges, walks);
    signatures[6] = runReport(id, p);
    long long finalSig = 0;
    for (int i = 0; i < 7; i++) { cout << "P" << i << " SIGNATURE = " << signatures[i] << '\n'; signatureAdd(finalSig, signatures[i]); }
    cout << "FINAL = " << finalSig << "\n";
}

// Calculates every signature silently, then prints only P0 through P6 and FINAL.
void runSignatures(int id)
{
    cout.setstate(ios::failbit);
    int p[13], n, sizes[MAX_N], lr[MAX_N], lc[MAX_N];
    char codes[MAX_N][7], types[MAX_N]; long long demand[MAX_N], totalDemand, sig1;
    long long signatures[7]; signatures[0] = printPart0(id, p);
    runPeople(id, p, n, codes, types, sizes, lr, lc, demand, totalDemand, sig1); signatures[1] = sig1;
    signatures[2] = runShare(p, n, demand, totalDemand, types);
    signatures[3] = runTanker(id, p);
    int h[MAX_R][MAX_C] = {{0}}, kind[MAX_R][MAX_C] = {{0}}, rain[MAX_R][MAX_C] = {{0}};
    int memoR[MAX_R][MAX_C], memoC[MAX_R][MAX_C], sr[MAX_CELLS], sc[MAX_CELLS], sh[MAX_CELLS], cells[MAX_CELLS], names[MAX_CELLS];
    char basin[MAX_R][MAX_C], flow[MAX_R][MAX_C]; long long water[MAX_CELLS], cm, cn; int basinCount;
    signatures[4] = runMap(id, p, h, kind, rain, memoR, memoC, basin, flow, sr, sc, sh, cells, water, basinCount, names, cm, cn);
    int adj[MAX_RES][MAX_RES], eu[MAX_EDGES], ev[MAX_EDGES], edges; long long walks[MAX_RES][MAX_RES];
    signatures[5] = runPipes(id, p, adj, eu, ev, edges, walks);
    signatures[6] = runReport(id, p);
    cout.clear();
    long long finalSig = 0;
    for (int i = 0; i < 7; i++) { cout << "P" << i << " SIGNATURE = " << signatures[i] << '\n'; signatureAdd(finalSig, signatures[i]); }
    cout << "FINAL = " << finalSig << '\n';
}

// Converts a command word into the integer used by the control-room switch.
int commandNumber(char word[])
{
    if (textCompare(word, "ID") == 0) return 1;
    if (textCompare(word, "PARAMS") == 0) return 2;
    if (textCompare(word, "PEOPLE") == 0) return 3;
    if (textCompare(word, "SHARE") == 0) return 4;
    if (textCompare(word, "TANKER") == 0) return 5;
    if (textCompare(word, "MAP") == 0) return 6;
    if (textCompare(word, "PIPES") == 0) return 7;
    if (textCompare(word, "REPORT") == 0) return 8;
    if (textCompare(word, "FIND") == 0) return 9;
    if (textCompare(word, "TESTMAP") == 0) return 10;
    if (textCompare(word, "TESTPIPES") == 0) return 11;
    if (textCompare(word, "ALL") == 0) return 12;
    if (textCompare(word, "SIGN") == 0) return 13;
    if (textCompare(word, "HELP") == 0) return 14;
    if (textCompare(word, "QUIT") == 0) return 15;
    return 0;
}

// Prints the command list supplied in the assignment.
void printHelp()
{
    cout << "Commands: ID n, PARAMS, PEOPLE, SHARE, TANKER, MAP, PIPES, REPORT,\n";
    cout << "FIND code, TESTMAP r c, TESTPIPES n m, ALL, SIGN, HELP, QUIT\n";
}

// Handles ID, HELP, and QUIT before an ID has been supplied.
int handleEarlyCommand(int command, int count, char (&words)[4][101], int &id, bool &idSet, bool &quit)
{
    if (command == 15) { quit = true; return 1; }
    if (command == 14) { printHelp(); return 1; }
    if (command == 1) {
        int value, error;
        if (count < 2) { cout << "ERROR: missing value\n"; return 1; }
        if (!textToNumber(words[1], value, error)) { cout << (error == 1 ? "ERROR: missing value\n" : "ERROR: bad number\n"); return 1; }
        if (value > 999999) { cout << "ERROR: ID must be from 0 to 999999\n"; return 1; }
        id = value; idSet = true;
        int p[13]; printPart0(id, p);
        return 1;
    }
    return 0;
}

// Reads two integer arguments and prints the exact command error for missing or malformed input.
bool readTwoNumbers(int count, char (&words)[4][101], int &first, int &second)
{
    int error;
    if (count < 3) { cout << "ERROR: missing value\n"; return false; }
    if (!textToNumber(words[1], first, error)) { cout << (error == 1 ? "ERROR: missing value\n" : "ERROR: bad number\n"); return false; }
    if (!textToNumber(words[2], second, error)) { cout << (error == 1 ? "ERROR: missing value\n" : "ERROR: bad number\n"); return false; }
    return true;
}

// Runs the ordinary output commands from PARAMS through REPORT and FIND.
void executeBasicCommand(int command, int count, char (&words)[4][101], int id, int (&p)[13])
{
    switch (command) {
        case 2: printPart0(id, p); break;
        case 3: {
            int n, sizes[MAX_N], lr[MAX_N], lc[MAX_N]; char codes[MAX_N][7], types[MAX_N];
            long long demand[MAX_N], total, sig;
            runPeople(id, p, n, codes, types, sizes, lr, lc, demand, total, sig); break;
        }
        case 4: {
            int n, sizes[MAX_N], lr[MAX_N], lc[MAX_N]; char codes[MAX_N][7], types[MAX_N];
            long long demand[MAX_N], total, sig;
            generatePeople(id, p, n, codes, types, sizes, lr, lc, demand, total, sig);
            runShare(p, n, demand, total, types); break;
        }
        case 5: runTanker(id, p); break;
        case 6: {
            int h[MAX_R][MAX_C] = {{0}}, kind[MAX_R][MAX_C] = {{0}}, rain[MAX_R][MAX_C] = {{0}};
            int mr[MAX_R][MAX_C], mc[MAX_R][MAX_C], sr[MAX_CELLS], sc[MAX_CELLS], sh[MAX_CELLS], cells[MAX_CELLS], names[MAX_CELLS];
            char basin[MAX_R][MAX_C], flow[MAX_R][MAX_C]; long long water[MAX_CELLS], cm, cn; int bc;
            runMap(id, p, h, kind, rain, mr, mc, basin, flow, sr, sc, sh, cells, water, bc, names, cm, cn); break;
        }
        case 7: {
            int adj[MAX_RES][MAX_RES], eu[MAX_EDGES], ev[MAX_EDGES], edges; long long walks[MAX_RES][MAX_RES];
            runPipes(id, p, adj, eu, ev, edges, walks); break;
        }
        case 8: runReport(id, p); break;
        case 9: {
            if (count < 2) { cout << "ERROR: missing value\n"; break; }
            char code[101]; textCopy(code, words[1]); runFind(id, code); break;
        }
    }
}

// Reads and executes TESTMAP and TESTPIPES, including their following input rows.
void executeTestCommand(int command, int count, char (&words)[4][101], int (&p)[13])
{
    int first, second;
    if (!readTwoNumbers(count, words, first, second)) return;
    if (command == 10) {
        if (first < 1 || first > MAX_R || second < 1 || second > MAX_C) { cout << "ERROR: bad number\n"; return; }
        runTestMap(first, second, p[8]); return;
    }
    if (first < 2 || first > 8 || second < 0 || second > MAX_EDGES) { cout << "ERROR: bad number\n"; return; }
    int eu[MAX_EDGES], ev[MAX_EDGES];
    for (int i = 0; i < second; i++) {
        char a, b; cin >> a >> b;
        if (a >= 'a' && a <= 'z') a = char(a - 'a' + 'A');
        if (b >= 'a' && b <= 'z') b = char(b - 'a' + 'A');
        eu[i] = a - 'A'; ev[i] = b - 'A';
        if (eu[i] < 0 || eu[i] >= first || ev[i] < 0 || ev[i] >= first || eu[i] == ev[i]) { eu[i] = 0; ev[i] = 0; }
    }
    cin.ignore(1000, '\n'); runTestPipes(first, second, eu, ev);
}

// Dispatches a recognized command using a switch on the command number.
void executeCommand(int command, int count, char (&words)[4][101], int id)
{
    int p[13]; calculateParameters(id, p);
    switch (command) {
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
            executeBasicCommand(command, count, words, id, p); break;
        case 10: case 11: executeTestCommand(command, count, words, p); break;
        case 12: runAllParts(id); break;
        case 13: runSignatures(id); break;
        default: cout << "ERROR: unknown command\n"; break;
    }
}

// Reads command lines and runs the control-room command dispatcher until QUIT or EOF.
void controlRoom()
{
    cout << "KAREZ-26 by " << STUDENT_NAME << ", CMS ID " << STUDENT_CMS << '\n';
    char line[101]; int id = 0; bool idSet = false, quit = false;
    while (!quit && cin.getline(line, 101)) {
        if (textLength(line) == 0) continue;
        cout << ">> " << line << '\n';
        char words[4][101] = {{0}}; int count = splitWords(line, words);
        if (count == 0) continue;
        textUpper(words[0]); int command = commandNumber(words[0]);
        if (handleEarlyCommand(command, count, words, id, idSet, quit)) continue;
        if (command == 0) { cout << "ERROR: unknown command\n"; continue; }
        if (!idSet) { cout << "ERROR: give ID first\n"; continue; }
        executeCommand(command, count, words, id);
    }
}

// Starts the single-file KAREZ-26 application.
int main()
{
    controlRoom();
    return 0;
}
