#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <random>
#include <algorithm>
#include <filesystem>
#include <iomanip>
using namespace std;
using namespace std::chrono;
namespace fs = std::filesystem;

struct Bid { string bidderId; double amount; long long timestamp; int auctionId; };

void printBids(const vector<Bid>& v, size_t limit = 10) {
    for (size_t i = 0; i < min(v.size(), limit); ++i)
        cout << "[" << v[i].bidderId << "] $" << fixed << setprecision(2)
             << v[i].amount << " @ " << v[i].timestamp << "\n";
    if (v.size() > limit) cout << "... (" << v.size() << " total)\n";
}

bool loadBids(const string& path, vector<Bid>& out) {
    ifstream f(path);
    if (!f.is_open()) return false;
    Bid b;
    while (f >> b.bidderId >> b.amount >> b.timestamp >> b.auctionId) out.push_back(b);
    return !f.bad();
}

bool generateBids(const string& path, int n) {
    ofstream f(path);
    if (!f.is_open()) return false;
    mt19937 rng(42);
    uniform_real_distribution<double> amount(1.0, 10000.0);
    uniform_int_distribution<int> user(1, 500), auction(1, 50);
    for (int i = 0; i < n; ++i)
        f << "user" << user(rng) << ' ' << amount(rng) << ' '
          << 1700000000000LL + i << ' ' << auction(rng) << '\n';
    return f.good();
}

bool lessBid(const Bid& a, const Bid& b) {
    if (a.amount != b.amount) return a.amount < b.amount;
    return a.timestamp < b.timestamp;
}

void insertionSort(vector<Bid>& v) {
    for (int i = 1; i < (int)v.size(); i++) {
        Bid key = v[i]; int j = i - 1;
        while (j >= 0 && lessBid(key, v[j])) { v[j + 1] = v[j]; j--; }
        v[j + 1] = key;
    }
}

void selectionSort(vector<Bid>& v) {
    int n = (int)v.size();
    for (int i = 0; i < n - 1; i++) {
        int maxIndex = i;
        for (int j = i + 1; j < n; j++)
            if (v[j].amount > v[maxIndex].amount) maxIndex = j;
        if (maxIndex != i) swap(v[i], v[maxIndex]);
    }
}

void interchangeSort(vector<Bid>& v) {
    int n = (int)v.size(), swaps = 0;
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (lessBid(v[j], v[i])) { swap(v[i], v[j]); swaps++; }
    cout << "Total swaps: " << swaps << "\n";
}

bool bubbleSortEarlyStop(vector<Bid>& v) {
    int n = (int)v.size(); bool swapped = false;
    for (int i = 0; i < n - 1; i++) {
        swapped = false;
        for (int j = 0; j < n - i - 1; j++)
            if (lessBid(v[j + 1], v[j])) { swap(v[j], v[j + 1]); swapped = true; }
        if (!swapped) return (i == 0);
    }
    return (n <= 1);
}

void quickSort(vector<Bid>& v, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    if (lessBid(v[mid], v[lo])) swap(v[mid], v[lo]);
    if (lessBid(v[hi], v[lo])) swap(v[hi], v[lo]);
    if (lessBid(v[hi], v[mid])) swap(v[hi], v[mid]);
    Bid pivot = v[mid];
    int i = lo, j = hi;
    while (i <= j) {
        while (lessBid(v[i], pivot)) i++;
        while (lessBid(pivot, v[j])) j--;
        if (i <= j) { swap(v[i], v[j]); i++; j--; }
    }
    if (lo < j) quickSort(v, lo, j);
    if (i < hi) quickSort(v, i, hi);
}

void quickSortWrapper(vector<Bid>& v) {
    if (!v.empty()) quickSort(v, 0, (int)v.size() - 1);
}

int main() {
    fs::create_directories("test_data");
    if (!fs::exists("test_data/small.txt")) {
        ofstream smallFile("test_data/small.txt");
        if (!smallFile) { cerr << "Cannot create small.txt\n"; return 1; }
        smallFile << "alice 100.0 1000 1\n"
                  << "bob 102.5 1005 1\n"
                  << "carol 101.0 1003 1\n"
                  << "dave 103.0 1010 1\n";
    }
    if (!generateBids("test_data/large.txt", 100000)) {
        cerr << "Cannot create large.txt\n"; return 1;
    }
    vector<Bid> small, large;
    if (!loadBids("test_data/small.txt", small) || !loadBids("test_data/large.txt", large)) {
        cerr << "Cannot load test data\n"; return 1;
    }
    cout << "====================================\nAUCTIONHUB SORTING TEST\n====================================\n";
    cout << "Small bids: " << small.size() << "\nLarge bids: " << large.size() << "\n";
    vector<Bid> a = small;
    cout << "\n===== TASK A: INSERTION SORT =====\n";
    insertionSort(a); printBids(a);
    vector<Bid> b = small;
    cout << "\n===== TASK B: SELECTION SORT =====\n";
    selectionSort(b);
    cout << "Top 3 bids:\n";
    for (size_t i = 0; i < min<size_t>(3, b.size()); ++i) {
        cout << "[" << b[i].bidderId << "] $"
             << fixed << setprecision(2) << b[i].amount
             << " @ " << b[i].timestamp << "\n";
    }
    vector<Bid> c = small;
    cout << "\n===== TASK C: INTERCHANGE SORT =====\n";
    interchangeSort(c); printBids(c);
    vector<Bid> d = a;
    cout << "\n===== TASK D: BUBBLE SORT =====\n";
    bool alreadySorted = bubbleSortEarlyStop(d);
    cout << "Already sorted: " << (alreadySorted ? "STABLE" : "UNSTABLE") << "\n";
    reverse(d.begin(), d.end());
    bool reversedSorted = bubbleSortEarlyStop(d);
    cout << "Reversed data: " << (reversedSorted ? "STABLE" : "UNSTABLE") << "\n";
    cout << "\n===== TASK E: QUICK SORT =====\n";
    auto start = high_resolution_clock::now();
    quickSortWrapper(large);
    auto stop = high_resolution_clock::now();
    double runtime = duration<double, milli>(stop - start).count();
    cout << fixed << setprecision(3) << "Quick Sort Runtime: " << runtime << " ms\n";
    bool sorted = is_sorted(large.begin(), large.end(), lessBid);
    cout << "Sorting result: " << (sorted ? "Sorted OK" : "SORTING ERROR") << "\n";
    cout << "Total records tested: " << large.size() << "\n";
    cout << "\n====================================\nTEST FINISHED\n====================================\n";
    return sorted && large.size() == 100000 ? 0 : 2;
}
