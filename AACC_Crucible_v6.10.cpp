/* =====================================================================
 * AACC TOPODYNAMIC CRUCIBLE VERIFIER - ACADEMIC EDITION [v6.10-TH]
 * Terminology-Harmonized Release for Zenodo Archive
 * (Numerical core, RNG, and SHA-256 witness schemas identical to v6.10)
 * Author: Ying-Chao Chen, MD (ORCID: https://orcid.org/0009-0001-5119-7048)
 *
 * Authorship & AI Transparency Note:
 *   Conceptual framework, Mod-4 ECF routing classification, AACC Conjecture,
 *   and experimental design by the author. C++17/GMP software architecture
 *   and optimization implemented via iterative human-AI collaboration.
 *
 * Capabilities:
 * + 4096-Cell Bounding Matrix for Delta*<0 Universal Boundary (N<=63)
 * + Tri-State Outcomes: [C] Cycle, [Z] Zero, [U] Unresolved Record
 * + S2 (4n+2) Gateway Empirical First-Order Diagnostics
 * + Cryptographic Integrity Hashes for all three terminal states
 * =====================================================================
 * Required: GNU Multiple Precision (GMP) Library, C++17 Standard
 * Compilation: clang++ -O3 -std=c++17 -pthread AACC_Crucible_v610.cpp -lgmpxx -lgmp -o aacc_v6_10
 */

#include <iostream>
#include <fstream>
#include <cstdio>
#include <vector>
#include <cmath>
#include <string>
#include <iomanip>
#include <limits>
#include <random>
#include <thread>
#include <mutex>
#include <atomic>
#include <unordered_map>
#include <deque>
#include <csignal>
#include <algorithm>
#include <memory>
#include <chrono>
#include <sstream>
#include <cstring>
#include <gmpxx.h>

using namespace std;

// =====================================================================
// [ MINIMAL SHA-256 IMPLEMENTATION ]
// =====================================================================
class SHA256 {
protected:
    const static uint32_t sha256_k[];
    static const unsigned int SHA224_256_BLOCK_SIZE = (512/8);
public:
    void init();
    void update(const unsigned char *message, unsigned int len);
    void final(unsigned char *digest);
    static const unsigned int DIGEST_SIZE = (256/8);
protected:
    void transform(const unsigned char *message, unsigned int block_nb);
    unsigned int m_tot_len;
    unsigned int m_len;
    unsigned char m_block[2*SHA224_256_BLOCK_SIZE];
    uint32_t m_h[8];
};
#define SHA2_SHFR(x, n)    (x >> n)
#define SHA2_ROTR(x, n)   ((x >> n) | (x << ((sizeof(x) << 3) - n)))
#define SHA2_CH(x, y, z)  ((x & y) ^ (~x & z))
#define SHA2_MAJ(x, y, z) ((x & y) ^ (x & z) ^ (y & z))
#define SHA256_F1(x) (SHA2_ROTR(x,  2) ^ SHA2_ROTR(x, 13) ^ SHA2_ROTR(x, 22))
#define SHA256_F2(x) (SHA2_ROTR(x,  6) ^ SHA2_ROTR(x, 11) ^ SHA2_ROTR(x, 25))
#define SHA256_F3(x) (SHA2_ROTR(x,  7) ^ SHA2_ROTR(x, 18) ^ SHA2_SHFR(x,  3))
#define SHA256_F4(x) (SHA2_ROTR(x, 17) ^ SHA2_ROTR(x, 19) ^ SHA2_SHFR(x, 10))
#define SHA2_UNPACK32(x, str) { \
    ((unsigned char*)(str))[3] = (uint8_t)x; \
    ((unsigned char*)(str))[2] = (uint8_t)(x >> 8); \
    ((unsigned char*)(str))[1] = (uint8_t)(x >> 16); \
    ((unsigned char*)(str))[0] = (uint8_t)(x >> 24); \
}
#define SHA2_PACK32(str, x)   { \
    x = ((uint32_t)(((const unsigned char*)(str))[3])) | \
        ((uint32_t)(((const unsigned char*)(str))[2]) << 8) | \
        ((uint32_t)(((const unsigned char*)(str))[1]) << 16) | \
        ((uint32_t)(((const unsigned char*)(str))[0]) << 24); \
}
const uint32_t SHA256::sha256_k[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};
void SHA256::transform(const unsigned char *message, unsigned int block_nb) {
    uint32_t w[64], wv[8]; const unsigned char *sub_block;
    for (unsigned int i = 0; i < block_nb; i++) {
        sub_block = message + (i << 6);
        for (int j = 0; j < 16; j++) SHA2_PACK32((sub_block + (j << 2)), w[j]);
        for (int j = 16; j < 64; j++) w[j] =  SHA256_F4(w[j -  2]) + w[j -  7] + SHA256_F3(w[j - 15]) + w[j - 16];
        for (int j = 0; j < 8; j++) wv[j] = m_h[j];
        for (int j = 0; j < 64; j++) {
            uint32_t t1 = wv[7] + SHA256_F2(wv[4]) + SHA2_CH(wv[4], wv[5], wv[6]) + sha256_k[j] + w[j];
            uint32_t t2 = SHA256_F1(wv[0]) + SHA2_MAJ(wv[0], wv[1], wv[2]);
            wv[7] = wv[6]; wv[6] = wv[5]; wv[5] = wv[4]; wv[4] = wv[3] + t1; wv[3] = wv[2]; wv[2] = wv[1]; wv[1] = wv[0]; wv[0] = t1 + t2;
        }
        for (int j = 0; j < 8; j++) m_h[j] += wv[j];
    }
}
void SHA256::init() {
    m_h[0] = 0x6a09e667; m_h[1] = 0xbb67ae85; m_h[2] = 0x3c6ef372; m_h[3] = 0xa54ff53a;
    m_h[4] = 0x510e527f; m_h[5] = 0x9b05688c; m_h[6] = 0x1f83d9ab; m_h[7] = 0x5be0cd19;
    m_len = 0; m_tot_len = 0;
}
void SHA256::update(const unsigned char *message, unsigned int len) {
    unsigned int block_nb, new_len, rem_len, tmp_len; const unsigned char *shifted_message;
    tmp_len = SHA224_256_BLOCK_SIZE - m_len; rem_len = len < tmp_len ? len : tmp_len;
    memcpy(&m_block[m_len], message, rem_len);
    if (m_len + len < SHA224_256_BLOCK_SIZE) { m_len += len; return; }
    new_len = len - rem_len; block_nb = new_len / SHA224_256_BLOCK_SIZE; shifted_message = message + rem_len;
    transform(m_block, 1); transform(shifted_message, block_nb);
    rem_len = new_len % SHA224_256_BLOCK_SIZE; memcpy(m_block, &shifted_message[block_nb << 6], rem_len);
    m_len = rem_len; m_tot_len += (block_nb + 1) << 6;
}
void SHA256::final(unsigned char *digest) {
    unsigned int block_nb = (1 + ((SHA224_256_BLOCK_SIZE - 9) < (m_len % SHA224_256_BLOCK_SIZE)));
    unsigned int len_b = (m_tot_len + m_len) << 3; unsigned int pm_len = block_nb << 6;
    memset(m_block + m_len, 0, pm_len - m_len); m_block[m_len] = 0x80;
    SHA2_UNPACK32(len_b, (m_block + pm_len - 4));
    transform(m_block, block_nb);
    for (int i = 0 ; i < 8; i++) SHA2_UNPACK32(m_h[i], (digest + (i << 2)));
}
string get_sha256(const string& input) {
    SHA256 sha; sha.init(); sha.update((const unsigned char*)input.c_str(), input.length());
    unsigned char digest[SHA256::DIGEST_SIZE]; sha.final(digest);
    stringstream ss; for(int i=0; i<SHA256::DIGEST_SIZE; i++) ss << hex << setw(2) << setfill('0') << (int)digest[i];
    return ss.str();
}

// =====================================================================
// [ SYSTEM SIGNALS & CORE STRUCTS ]
// =====================================================================

volatile sig_atomic_t g_interrupt_flag = 0;
void handle_sigint(int sig) { g_interrupt_flag = 1; }

enum class RunStatus { CYCLE_DETECTED, SINGULAR_ZERO_REACHED, MAGNITUDE_CUTOFF_EXCEEDED, STEP_LIMIT_REACHED, EXEMPT_NOT_IN_SCOPE, INTERRUPTED };

string statusToString(RunStatus st) {
    switch (st) {
        case RunStatus::CYCLE_DETECTED:            return "BOUNDED (Finite Cycle)";
        case RunStatus::SINGULAR_ZERO_REACHED:     return "BOUNDED (Zero Absorption)";
        case RunStatus::MAGNITUDE_CUTOFF_EXCEEDED: return "UNRESOLVED (Magnitude Cutoff)";
        case RunStatus::STEP_LIMIT_REACHED:        return "UNRESOLVED (Step Limit)";
        case RunStatus::EXEMPT_NOT_IN_SCOPE:       return "EXEMPT (Positive Drift)";
        case RunStatus::INTERRUPTED:               return "INTERRUPTED";
    }
    return "UNKNOWN";
}

struct FuzzConfig { int original_id; long long n1, n2, p1, p2; int rho; double delta; };

struct HorizonEstimate {
    long long expected_evap;     // 1x T_evap = (1 + rho) * log2(|x0|) / |Delta*|
    long long buffered_horizon;  // 2x T_evap safety margin for transients & cycle closure
    bool has_negative_drift;
};

struct CycleInfo {
    RunStatus status;
    long long steps_to_collision;
    long long steps_to_cycle_start;
    long long cycle_length;
    mpz_class cycle_min_abs;
    mpz_class cycle_min_signed;
    mpz_class cycle_max_signed;
    string raw_witness;
    string sequence_hash;
    string full_system_hash;
};

struct ACTResult {
    vector<double> stats; string end_message; RunStatus status; bool loop_detected;
    string final_val_str; vector<uint32_t> digit_history;
    long long peak_step; uint32_t peak_digits;
    long long nadir_step; uint32_t nadir_digits;
    unordered_map<int, long long> emp_N_counts;
    vector<mpz_class> loop_sequence;
    double cesaro_perturbation;
    CycleInfo cycle_data;
    uint64_t trans_11 = 0, trans_13 = 0, trans_31 = 0, trans_33 = 0;
};

struct StepRecord { bool is_odd; int N; mpz_class p; mpz_class val; };

uint64_t g_rng_seed = 0;

// =====================================================================
// [ FORMATTING & MATH UTILITIES ]
// =====================================================================

bool getYesNoPrompt(const string& prompt) {
    string s;
    while (true) {
        cout << prompt; cin >> s;
        if (s == "y" || s == "Y") { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return true; }
        if (s == "n" || s == "N") { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return false; }
        cout << "  [Error] Please enter y or n.\n";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

bool parseInputString(const string& input, mpz_class& out) {
    if (input.empty()) return false; try { out = mpz_class(input); return true; } catch (...) { return false; }
}

uint32_t getExactDigits(const mpz_class& n) {
    if (n == 0) return 1;
    mpz_class abs_n = abs(n);
    if (abs_n.fits_ulong_p()) {
        unsigned long long v = abs_n.get_ui();
        if (v < 10ULL) return 1; if (v < 100ULL) return 2; if (v < 1000ULL) return 3;
        if (v < 10000ULL) return 4; if (v < 100000ULL) return 5; if (v < 1000000ULL) return 6;
        if (v < 10000000ULL) return 7; if (v < 100000000ULL) return 8; if (v < 1000000000ULL) return 9;
        if (v < 10000000000ULL) return 10; if (v < 100000000000ULL) return 11; if (v < 1000000000000ULL) return 12;
        if (v < 10000000000000ULL) return 13; if (v < 100000000000000ULL) return 14; if (v < 1000000000000000ULL) return 15;
        if (v < 10000000000000000ULL) return 16; if (v < 100000000000000000ULL) return 17; if (v < 1000000000000000000ULL) return 18;
        return 19;
    }
    return (uint32_t)abs_n.get_str().length();
}

inline int fast_mod4(const mpz_class& n) { return (int)mpz_fdiv_ui(n.get_mpz_t(), 4); }

string format_ecf(long long n1, long long p1, long long n2, long long p2) {
    string s1 = to_string(n1) + "x" + (p1 < 0 ? to_string(p1) : "+" + to_string(p1));
    string s2 = to_string(n2) + "x" + (p2 < 0 ? to_string(p2) : "+" + to_string(p2));
    return "ECF(" + s1 + ", " + s2 + ")";
}

string formatBigNumber(const mpz_class& n) {
    string s = n.get_str();
    if (n > 0 && s[0] != '+') s = "+" + s;
    if (s.length() <= 40) return s;
    int head_len = (s[0] == '-' || s[0] == '+') ? 21 : 20;
    return s.substr(0, head_len) + " ... " + s.substr(s.length() - 20) + " (" + to_string(s.length() - 1) + "d)";
}

string get_explicit_sign_str(const mpz_class& n) {
    string s = n.get_str();
    if (n > 0 && s[0] != '+') return "+" + s;
    return s;
}

string format_witness(const string& raw_wit, const string& indent = "         ") {
    if (raw_wit.length() > 150) {
        return raw_wit.substr(0, 70) + "\n" + indent + "... [ " +
               to_string(raw_wit.length() - 140) +
               " bytes structurally omitted for display ] ...\n" + indent +
               raw_wit.substr(raw_wit.length() - 70);
    }
    return raw_wit;
}

double compute_delta_prime(long long n1, long long n2, int rho) {
    if (n1 == 0 || n2 == 0) return 999.0;
    long double product = fabsl((long double)n1) * fabsl((long double)n2);
    return (double)(0.5L * log2l(product)) - rho;
}

inline void next_state(mpz_class& state, const mpz_class& n1, const mpz_class& p1, const mpz_class& n2, const mpz_class& p2) {
    if (sgn(state) == 0) return;
    if (mpz_even_p(state.get_mpz_t())) { mpz_divexact_ui(state.get_mpz_t(), state.get_mpz_t(), 2); }
    else {
        unsigned long rem = mpz_fdiv_ui(state.get_mpz_t(), 4);
        if (rem == 1) state = state * n1 + p1; else state = state * n2 + p2;
    }
}

double calculateTheoreticalEO(long long N1, long long N2, const mpz_class& p1, const mpz_class& p2) {
    mpz_class v1 = mpz_class(to_string(N1)) + p1; double e1 = (fast_mod4(v1) == 0) ? 3.0 : 1.0;
    mpz_class v2 = mpz_class(to_string(N2)) * 3 + p2; double e2 = (fast_mod4(v2) == 0) ? 3.0 : 1.0;
    return (e1 + e2) / 2.0;
}

void printDynastyReport(const vector<uint32_t>& history, uint32_t end_digits, long long total_steps, long long peak_step, uint32_t peak_digits, long long nadir_step, uint32_t nadir_digits) {
    if (history.empty() || total_steps < 10) return;
    cout << "\n--- Trajectory Lifecycle Report (Magnitude History) ---\nStart: " << history.front() << " digits\n";
    for (int i = 1; i <= 9; ++i) { size_t idx = (history.size() * i) / 10; if (idx < history.size()) cout << i * 10 << "%  : " << history[idx] << " digits\n"; }
    cout << "End  : " << end_digits << " digits\n";
    double peak_pos = (total_steps > 0) ? ((double)peak_step / total_steps) * 100.0 : 0.0;
    double nadir_pos = (total_steps > 0) ? ((double)nadir_step / total_steps) * 100.0 : 0.0;
    cout << "Peak : at " << fixed << setprecision(5) << peak_pos << "% life span (" << peak_digits << " digits)\nNadir: at " << fixed << setprecision(5) << nadir_pos << "% life span (" << nadir_digits << " digits)\n----------------------------------------------\n";
}

mpz_class getValidOddInput(const string& prompt, bool positiveOnly = false, string min_str = "", string max_str = "") {
    mpz_class val; mpz_class min_val, max_val; bool check_bounds = false;
    if (!min_str.empty() && !max_str.empty()) { min_val = mpz_class(min_str); max_val = mpz_class(max_str); check_bounds = true; }
    while (true) {
        cout << prompt;
        if (cin >> val) {
            if (positiveOnly && val <= 0) { cout << "  [Error] Must be positive (>0).\n"; continue; }
            if (val % 2 == 0) { cout << "  [Error] Must be an ODD integer.\n"; continue; }
            if (check_bounds && (val < min_val || val > max_val)) { cout << "  [Error] Out of bounds.\n"; continue; } return val;
        } else { cout << "  [Error] Invalid format.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }
    }
}

HorizonEstimate calculate_heuristic_baseline_horizon(const string& seed_str, const vector<FuzzConfig>& configs) {
    uint32_t seed_digits = getExactDigits(mpz_class(seed_str));
    long long max_p = 1;
    double max_step_factor = 0.0;
    int worst_rho = 3;
    double worst_abs_delta = 0.011;
    bool found_neg = false;
    for (const auto& c : configs) {
        if (c.delta < 0.0) {
            found_neg = true;
            max_p = max({max_p, abs(c.p1), abs(c.p2)});
            int eff_rho = (c.rho >= 1 && c.rho <= 3) ? c.rho : 3;
            double factor = (1.0 + eff_rho) / abs(c.delta);
            if (factor > max_step_factor) {
                max_step_factor = factor;
                worst_rho = eff_rho;
                worst_abs_delta = abs(c.delta);
            }
        }
    }
    uint32_t p_digits = (max_p == 0) ? 1 : (uint32_t)to_string(max_p).length();
    uint32_t effective_digits = max(seed_digits, p_digits);
    if (!found_neg || worst_abs_delta == 0.0) {
        worst_rho = 3;
        worst_abs_delta = 0.011;
    }
    long long t_evap = (long long)((effective_digits / (log10(2.0) * worst_abs_delta)) * (double)(1 + worst_rho));
    long long buffered = max({100000LL, (long long)((effective_digits / (log10(2.0) * worst_abs_delta)) * (double)(2 * (1 + worst_rho))), (long long)(seed_digits * 6.64)});
    return {t_evap, buffered, found_neg};
}

// =====================================================================
// [ SEED GENERATION WITH STRICT REPRODUCIBILITY ]
// =====================================================================

void generate_random_algebraic_seed(int target_digits, string& out_formula, mpz_class& out_seed) {
    mt19937_64 gen(g_rng_seed);
    uniform_int_distribution<int> dist_B(2, 99);
    long long B = dist_B(gen);
    long long C = max(1LL, (long long)round(target_digits / log10(B)));
    uniform_int_distribution<int> dist_A_mag(1, 9999);
    uniform_int_distribution<int> dist_sign(0, 1);
    long long A = dist_A_mag(gen) * (dist_sign(gen) ? 1 : -1);
    uniform_int_distribution<long long> dist_D(-999999, 999999);
    long long D = dist_D(gen);
    mpz_class mpz_A(to_string(A)), mpz_B(to_string(B)), mpz_D(to_string(D)), base_pow;
    mpz_pow_ui(base_pow.get_mpz_t(), mpz_B.get_mpz_t(), (unsigned long)C);
    out_seed = mpz_A * base_pow + mpz_D;
    if (out_seed == 0) { out_seed = 1; D += 1; }
    out_formula = "A=" + to_string(A) + ", B=" + to_string(B) + ", C=" + to_string(C) + ", D=" + to_string(D);
}

string unified_seed_input() {
    cout << "\n=====================================================================\n";
    cout << "   MASTER TARGET SEED INITIALIZATION\n";
    cout << "=====================================================================\n";
    cout << "Select Seed Generation Mode:\n";
    cout << "  [1] Auto-Random Algebraic Seed (Reproducible A*B^C+D)\n";
    cout << "  [2] Manual Input (Simple Integer or Custom Formula)\n";

    int mode = 2; string s;
    while (true) {
        cout << "Choice: "; getline(cin, s);
        if (s.empty()) continue;
        try { mode = stoi(s); if (mode == 1 || mode == 2) break; } catch(...) {}
        cout << "  [Error] Enter 1 or 2.\n";
    }

    mpz_class final_seed;
    if (mode == 1) {
        int digits = 100;
        cout << "Enter target magnitude (digits, 1 to 1000000) [Default: 100]: ";
        getline(cin, s);
        if (!s.empty()) { try { digits = stoi(s); } catch(...) {} }
        if (digits < 1) digits = 1;

        cout << "Enter RNG Seed (0 for system random): ";
        getline(cin, s);
        if (!s.empty()) { try { g_rng_seed = stoull(s); } catch(...) { g_rng_seed = 0; } }
        if (g_rng_seed == 0) { random_device rd; g_rng_seed = (uint64_t(rd()) << 32) | rd(); }

        string formula; generate_random_algebraic_seed(digits, formula, final_seed);
        cout << "\n---------------------------------------------------------------------\n";
        cout << "   >>> AUTO-GENERATED RANDOM SEED <<<\n";
        cout << "   Seed value reproducibility : Exact through recorded A,B,C,D\n";
        cout << "   Generator reproducibility  : RNG Seed = " << g_rng_seed << " (mt19937_64)\n";
        cout << "   Formula Structure          : A * B^C + D\n";
        cout << "   Generated Params           : " << formula << "\n";
        cout << "   Exact Magnitude            : " << getExactDigits(final_seed) << " digits\n";
        cout << "---------------------------------------------------------------------\n";
    } else {
        cout << "\nSelect manual format - [s] Simple Integer or [a] Algebraic (A*B^C+D)? ";
        getline(cin, s);
        if (s == "a" || s == "A") {
            mpz_class A, B, D; unsigned long C;
            cout << "Formula: A * B^C + D\n";
            cout << "A: "; cin >> A; cout << "B: "; cin >> B; cout << "C: "; cin >> C; cout << "D: "; cin >> D;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            mpz_pow_ui(final_seed.get_mpz_t(), B.get_mpz_t(), C); final_seed = A * final_seed + D;
        } else {
            cout << "Enter integer seed (supports negative space): "; getline(cin, s);
            if (!parseInputString(s, final_seed)) { cout << "  [Error] Invalid integer input. Defaulting to 3.\n"; final_seed = 3; }
        }
    }
    cout << "Target Seed Confirmed. Value: " << formatBigNumber(final_seed) << "\n";
    return final_seed.get_str();
}

vector<FuzzConfig> generate_stratified_configs(int target_configs) {
    vector<FuzzConfig> configs; mt19937 gen(g_rng_seed == 0 ? random_device{}() : g_rng_seed);
    uniform_int_distribution<long long> dist_p(-999999, 999999);
    uniform_int_distribution<int> sign_dist(0, 1);

    struct GroupDef { int rho; vector<pair<long long, long long>> pairs; };
    vector<GroupDef> groups = { {1, {{1, 3}}}, {2, {{3, 5}, {1, 15}}}, {3, {{7, 9}, {3, 21}, {1, 63}}} };
    int configs_per_group = target_configs / 3; if (configs_per_group == 0) configs_per_group = 1;

    for (size_t g_idx = 0; g_idx < groups.size(); ++g_idx) {
        const auto& grp = groups[g_idx]; int count = 0;
        int limit = (g_idx == groups.size() - 1) ? (target_configs - (int)configs.size()) : configs_per_group;
        while (count < limit) {
            uniform_int_distribution<int> pair_idx(0, (int)grp.pairs.size() - 1);
            auto base_pair = grp.pairs[pair_idx(gen)];
            long long n1 = base_pair.first * (sign_dist(gen) ? 1 : -1); long long n2 = base_pair.second * (sign_dist(gen) ? 1 : -1);
            if (sign_dist(gen)) swap(n1, n2);
            long long p1 = dist_p(gen); if (p1 % 2 == 0) p1++; long long p2 = dist_p(gen); if (p2 % 2 == 0) p2++;

            long long c1 = (n1 + p1) % 4; if (c1 < 0) c1 += 4; long long c2 = (n2 + p2) % 4; if (c2 < 0) c2 += 4;
            int actual_rho = -1;
            if (c1 == 2 && c2 == 0) actual_rho = 1; else if ((c1 == 2 && c2 == 2) || (c1 == 0 && c2 == 0)) actual_rho = 2; else if (c1 == 0 && c2 == 2) actual_rho = 3;
            if (actual_rho == grp.rho) {
                double delta = compute_delta_prime(n1, n2, actual_rho);
                if (delta < 0.0) { configs.push_back({(int)configs.size() + 1, n1, n2, p1, p2, actual_rho, delta}); count++; }
            }
        }
    }
    return configs;
}

// =====================================================================
// [ SIMULATION CORE (With Full Cycle Certificate) ]
// =====================================================================

CycleInfo simulate_ecf(const FuzzConfig& cfg, const string& seed_str, long long max_steps) {
    mpz_class tortoise(seed_str); mpz_class hare(seed_str);

    if (sgn(hare) == 0) {
        string t_witness = "N1=" + to_string(cfg.n1) + ",p1=" + to_string(cfg.p1) +
                           ",N2=" + to_string(cfg.n2) + ",p2=" + to_string(cfg.p2) +
                           ";step=0;predecessor=0;successor=0";
        return {RunStatus::SINGULAR_ZERO_REACHED, 0, 0, 0, 0, 0, 0, t_witness, "N/A", get_sha256(t_witness)};
    }

    mpz_class n1(to_string(cfg.n1)), p1(to_string(cfg.p1)), n2(to_string(cfg.n2)), p2(to_string(cfg.p2));
    long long collision_step = 0; bool cycle_found = false;
    mpz_class last_state_hare = hare;

    for (long long step = 1; step <= max_steps; ++step) {
        if (g_interrupt_flag) return {RunStatus::INTERRUPTED, step, 0, 0, 0, 0, 0, "", "", ""};

        next_state(tortoise, n1, p1, n2, p2);

        last_state_hare = hare;
        next_state(hare, n1, p1, n2, p2);
        if (sgn(hare) == 0) {
            long long hit_step = step * 2 - 1;
            string t_witness = "N1=" + to_string(cfg.n1) + ",p1=" + to_string(cfg.p1) +
                               ",N2=" + to_string(cfg.n2) + ",p2=" + to_string(cfg.p2) +
                               ";step=" + to_string(hit_step) + ";predecessor=" + get_explicit_sign_str(last_state_hare) + ";successor=0";
            return {RunStatus::SINGULAR_ZERO_REACHED, hit_step, hit_step, 0, 0, last_state_hare, 0, t_witness, "N/A", get_sha256(t_witness)};
        }

        last_state_hare = hare;
        next_state(hare, n1, p1, n2, p2);
        if (sgn(hare) == 0) {
            long long hit_step = step * 2;
            string t_witness = "N1=" + to_string(cfg.n1) + ",p1=" + to_string(cfg.p1) +
                               ",N2=" + to_string(cfg.n2) + ",p2=" + to_string(cfg.p2) +
                               ";step=" + to_string(hit_step) + ";predecessor=" + get_explicit_sign_str(last_state_hare) + ";successor=0";
            return {RunStatus::SINGULAR_ZERO_REACHED, hit_step, hit_step, 0, 0, last_state_hare, 0, t_witness, "N/A", get_sha256(t_witness)};
        }

        if (tortoise == hare) { cycle_found = true; collision_step = step; break; }
    }

    if (!cycle_found) return {RunStatus::STEP_LIMIT_REACHED, max_steps, 0, 0, 0, 0, 0, "", "", ""};

    mpz_class finder(seed_str); long long mu = 0;
    while (finder != tortoise) { next_state(finder, n1, p1, n2, p2); next_state(tortoise, n1, p1, n2, p2); mu++; }

    vector<mpz_class> cycle; cycle.push_back(finder);
    mpz_class runner = finder; next_state(runner, n1, p1, n2, p2);
    while (runner != finder) { cycle.push_back(runner); next_state(runner, n1, p1, n2, p2); }

    long long lambda = cycle.size();
    mpz_class min_abs_val = cycle[0], min_signed = cycle[0], max_signed = cycle[0];
    int canonical_idx = 0;

    for (int i = 0; i < lambda; ++i) {
        if (cycle[i] < min_signed) min_signed = cycle[i];
        if (cycle[i] > max_signed) max_signed = cycle[i];

        if (abs(cycle[i]) < abs(min_abs_val)) { min_abs_val = cycle[i]; canonical_idx = i; }
        else if (abs(cycle[i]) == abs(min_abs_val) && cycle[i] < min_abs_val) { min_abs_val = cycle[i]; canonical_idx = i; }
    }

    string serialized_cycle = "";
    for (int i = 0; i < lambda; ++i) {
        serialized_cycle += get_explicit_sign_str(cycle[(canonical_idx + i) % lambda]);
        if (i < lambda - 1) serialized_cycle += ",";
    }
    string seq_hash = get_sha256(serialized_cycle);

    string sys_str = "N1=" + to_string(cfg.n1) + ",p1=" + to_string(cfg.p1) +
                     ",N2=" + to_string(cfg.n2) + ",p2=" + to_string(cfg.p2) +
                     ",Len=" + to_string(lambda) + ";Seq=" + serialized_cycle;
    string full_sys_hash = get_sha256(sys_str);

    return {RunStatus::CYCLE_DETECTED, collision_step, mu, lambda, min_abs_val, min_signed, max_signed, sys_str, seq_hash, full_sys_hash};
}

void matrix_sweep_worker(const vector<FuzzConfig>& flat_configs, atomic<int>& index_counter, char* emp_results, CycleInfo* info_results, atomic<bool>* ready_flags, const string& shared_seed, long long max_steps) {
    int idx;
    while ((idx = index_counter.fetch_add(1)) < (int)flat_configs.size()) {
        if (g_interrupt_flag) break;
        if (ready_flags[idx].load()) continue;
        const FuzzConfig& cfg = flat_configs[idx];

        if (cfg.delta > 0) {
            emp_results[idx] = 'P';
            info_results[idx].status = RunStatus::EXEMPT_NOT_IN_SCOPE;
            ready_flags[idx].store(true); continue;
        }

        CycleInfo info = simulate_ecf(cfg, shared_seed, max_steps);
        if (g_interrupt_flag) break;

        if (info.status == RunStatus::SINGULAR_ZERO_REACHED) emp_results[idx] = 'Z';
        else if (info.status == RunStatus::CYCLE_DETECTED) emp_results[idx] = 'C';
        else emp_results[idx] = 'U';

        info_results[idx] = info; ready_flags[idx].store(true);
    }
}

// =====================================================================
// [ ENGINE 3: ACT TRAJECTORY ANATOMY TRACE (DECLARATION) ]
// =====================================================================
void run_anatomy_trace(const string& seed_str, long long N1, mpz_class p1, long long N2, mpz_class p2);

namespace ACT {
    ACTResult simulateTrajectory(const string& seed_str, long long N1_in, long long N2_in, mpz_class p1, mpz_class p2, long long max_steps_in, int disp, int fa, int lb) {
        ACTResult res; mpz_class current(seed_str); mpz_class hare(seed_str);
        long long steps = 0, eS = 0, oS = 0, oS1 = 0, oS2 = 0;
        long long c4k[4] = {0,0,0,0}; double sum_log_N = 0.0;
        mpz_class peak_val = abs(current); long long peak_step = 0;
        mpz_class nadir_val = abs(current); long long nadir_step = 0;

        // O(1) S2 (4n+2) Gateway Empirical First-Order Transition Counters
        uint64_t trans_11 = 0, trans_13 = 0, trans_31 = 0, trans_33 = 0;
        int prev_odd_branch = 0; // 0: initial unset, 1: 4k+1, 3: 4k+3

        mpz_class N1(to_string(N1_in)), N2(to_string(N2_in));
        long long ms = max_steps_in; res.loop_detected = false; res.status = RunStatus::STEP_LIMIT_REACHED; res.cesaro_perturbation = 0.0;
        uint32_t DIGIT_CEILING = max((uint32_t)2000000, getExactDigits(current) * 3);
        deque<StepRecord> rec_buf; mpz_class cP = 0; int cN = 0;
        mpz_class last_current = current;

        // O(1) memory uniform decimation (~80 KB max, unlimited trajectory length, avoids per-step decimal conversion bottleneck)
        const size_t MAX_HIST_SAMPLES = 20000;
        long long hist_stride = 1;

        if (disp == 1 && fa > 0) cout << "First " << fa << " steps:\n" << formatBigNumber(current) << " " << flush;
        else if (disp == 2) cout << "Full sequence:\n" << formatBigNumber(current) << " " << flush;

        try {
            while (true) {
                if (g_interrupt_flag) { res.end_message = "INTERRUPTED"; res.status = RunStatus::INTERRUPTED; break; }

                // Zero check before proceeding
                if (sgn(current) == 0) {
                    res.end_message = "SINGULAR_ZERO_REACHED at step " + to_string(steps);
                    res.status = RunStatus::SINGULAR_ZERO_REACHED;
                    string t_witness = "N1=" + to_string(N1_in) + ",p1=" + p1.get_str() +
                                       ",N2=" + to_string(N2_in) + ",p2=" + p2.get_str() +
                                       ";step=" + to_string(steps) + ";predecessor=" + get_explicit_sign_str(last_current) + ";successor=0";
                    res.cycle_data = {RunStatus::SINGULAR_ZERO_REACHED, steps, steps, 0, 0, last_current, 0, t_witness, "N/A", get_sha256(t_witness)};
                    break;
                }

                if (mpz_cmpabs(current.get_mpz_t(), peak_val.get_mpz_t()) > 0) { peak_val = abs(current); peak_step = steps; }
                if (mpz_cmpabs(current.get_mpz_t(), nadir_val.get_mpz_t()) < 0) { nadir_val = abs(current); nadir_step = steps; }

                if (steps >= ms) {
                    cout << "\n   [!] Horizon limit reached at " << ms << " steps (Current Magnitude: " << getExactDigits(current) << " digits)." << endl;
                    if (getYesNoPrompt("   [?] Extend execution horizon by another " + to_string(ms) + " steps? (y/n): ")) {
                        ms *= 2; cout << "   [+] Resuming trace..." << endl;
                    } else {
                        res.end_message = "UNRESOLVED: Simulation Step Limit Reached at step " + to_string(steps);
                        res.status = RunStatus::STEP_LIMIT_REACHED;
                        string u_witness = "Schema=AACC-U-v1;N1=" + to_string(N1_in) + ",p1=" + p1.get_str() +
                                           ",N2=" + to_string(N2_in) + ",p2=" + p2.get_str() +
                                           ";steps=" + to_string(steps) +
                                           ";terminal=" + get_explicit_sign_str(current) +
                                           ";digits=" + to_string(getExactDigits(current)) +
                                           ";status=UNRESOLVED_STEP_LIMIT";
                        res.cycle_data.raw_witness = u_witness;
                        res.cycle_data.full_system_hash = get_sha256(u_witness);
                        break;
                    }
                }

                if (steps > 0 && steps % 500000 == 0) cout << "." << flush;
                if (steps % hist_stride == 0) {
                    if (res.digit_history.size() >= MAX_HIST_SAMPLES) {
                        size_t half = res.digit_history.size() / 2;
                        for (size_t i = 0; i < half; ++i) res.digit_history[i] = res.digit_history[2 * i];
                        res.digit_history.resize(half);
                        hist_stride *= 2;
                    }
                    if (steps % hist_stride == 0) {
                        res.digit_history.push_back(getExactDigits(current));
                    }
                }
                if (steps > 0 && steps % 5000 == 0 && getExactDigits(current) > DIGIT_CEILING) {
                    res.end_message = "MAGNITUDE_CUTOFF_EXCEEDED at step " + to_string(steps);
                    res.status = RunStatus::MAGNITUDE_CUTOFF_EXCEEDED;
                    string u_witness = "Schema=AACC-U-v1;N1=" + to_string(N1_in) + ",p1=" + p1.get_str() +
                                       ",N2=" + to_string(N2_in) + ",p2=" + p2.get_str() +
                                       ";steps=" + to_string(steps) +
                                       ";terminal=" + get_explicit_sign_str(current) +
                                       ";digits=" + to_string(getExactDigits(current)) +
                                       ";status=UNRESOLVED_MAGNITUDE_CUTOFF";
                    res.cycle_data.raw_witness = u_witness;
                    res.cycle_data.full_system_hash = get_sha256(u_witness);
                    break;
                }

                int cur_mod4 = fast_mod4(current); c4k[cur_mod4]++;
                next_state(hare, N1, p1, N2, p2); next_state(hare, N1, p1, N2, p2);

                last_current = current;
                mpz_class next_c; bool is_odd = (cur_mod4 % 2 != 0);
                if (!is_odd) { mpz_divexact_ui(next_c.get_mpz_t(), current.get_mpz_t(), 2); eS++; }
                else {
                    // Record odd-to-odd branch transition across S2 (4n+2) exit gateway
                    int curr_odd_branch = cur_mod4;
                    if (prev_odd_branch == 1) {
                        if (curr_odd_branch == 1) trans_11++; else trans_13++;
                    } else if (prev_odd_branch == 3) {
                        if (curr_odd_branch == 1) trans_31++; else trans_33++;
                    }
                    prev_odd_branch = curr_odd_branch;

                    if (cur_mod4 == 1) { next_c = N1 * current + p1; oS1++; cN = (int)N1_in; cP = p1; }
                    else { next_c = N2 * current + p2; oS2++; cN = (int)N2_in; cP = p2; }
                    oS++; sum_log_N += log((double)abs(cN)) / log(2.0); res.emp_N_counts[cN]++;
                }
                if (disp == 2) cout << (is_odd ? " --["+to_string(cN)+"x"+(cP>=0?"+":"")+cP.get_str()+"]--> " : " --[/2]--> ") << formatBigNumber(next_c) << " " << flush;
                else if (disp == 1) {
                    if (steps < fa) cout << (is_odd ? " --["+to_string(cN)+"x"+(cP>=0?"+":"")+cP.get_str()+"]--> " : " --[/2]--> ") << formatBigNumber(next_c) << (steps < fa - 1 ? " " : " ...\n") << flush;
                    if (lb > 0) { rec_buf.push_back({is_odd, cN, cP, next_c}); if ((int)rec_buf.size() > lb) rec_buf.pop_front(); }
                }

                current = next_c; steps++;

                if (mpz_cmpabs(current.get_mpz_t(), peak_val.get_mpz_t()) > 0) { peak_val = abs(current); peak_step = steps; }
                if (mpz_cmpabs(current.get_mpz_t(), nadir_val.get_mpz_t()) < 0) { nadir_val = abs(current); nadir_step = steps; }

                if (sgn(current) == 0) {
                    res.end_message = "SINGULAR_ZERO_REACHED at step " + to_string(steps);
                    res.status = RunStatus::SINGULAR_ZERO_REACHED;
                    string t_witness = "N1=" + to_string(N1_in) + ",p1=" + p1.get_str() +
                                       ",N2=" + to_string(N2_in) + ",p2=" + p2.get_str() +
                                       ";step=" + to_string(steps) + ";predecessor=" + get_explicit_sign_str(last_current) + ";successor=0";
                    res.cycle_data = {RunStatus::SINGULAR_ZERO_REACHED, steps, steps, 0, 0, last_current, 0, t_witness, "N/A", get_sha256(t_witness)};
                    break;
                }

if (current == hare) { // Floyd's Tortoise-and-Hare Collision
    cout << "\n[!] Collision at step " << steps << "! Tracing preperiod (mu)..." << flush;
    mpz_class collision_val = current;
    mpz_class finder(seed_str); long long mu = 0;
    while (finder != current) {
        next_state(finder, N1, p1, N2, p2);
        next_state(current, N1, p1, N2, p2);
        mu++;
        if (mu % 1000000 == 0) cout << "+" << flush;
    }
    cout << " Done (mu=" << mu << ").\n" << flush;

                    vector<mpz_class> cycle; cycle.push_back(finder);
                    mpz_class runner = finder; next_state(runner, N1, p1, N2, p2);
                    while (runner != finder) { cycle.push_back(runner); next_state(runner, N1, p1, N2, p2); }

                    long long lambda = cycle.size();
                    mpz_class min_abs_val = cycle[0], min_signed = cycle[0], max_signed = cycle[0];
                    int canonical_idx = 0;
                    for (int i = 0; i < lambda; ++i) {
                        if (cycle[i] < min_signed) min_signed = cycle[i];
                        if (cycle[i] > max_signed) max_signed = cycle[i];
                        if (abs(cycle[i]) < abs(min_abs_val) || (abs(cycle[i]) == abs(min_abs_val) && cycle[i] < min_abs_val)) { min_abs_val = cycle[i]; canonical_idx = i; }
                    }
                    string serialized_cycle = "";
                    for (int i = 0; i < lambda; ++i) {
                        serialized_cycle += get_explicit_sign_str(cycle[(canonical_idx + i) % lambda]);
                        if (i < lambda - 1) serialized_cycle += ",";
                    }

                    string seq_hash = get_sha256(serialized_cycle);
                    string sys_str = "N1=" + to_string(N1_in) + ",p1=" + p1.get_str() +
                                     ",N2=" + to_string(N2_in) + ",p2=" + p2.get_str() +
                                     ",Len=" + to_string(lambda) + ";Seq=" + serialized_cycle;
                    string full_sys_hash = get_sha256(sys_str);

                    res.cycle_data = {RunStatus::CYCLE_DETECTED, steps, mu, lambda, min_abs_val, min_signed, max_signed, sys_str, seq_hash, full_sys_hash};
                    res.end_message = "[C] CYCLE_DETECTED";
                    res.status = RunStatus::CYCLE_DETECTED; res.loop_detected = true; res.loop_sequence = cycle;
                    current = collision_val;
                    break;
                }
            }
        } catch (const std::exception& e) { res.end_message = string("CRASH: ") + e.what(); }


        if (disp == 2) cout << "\n";
        if (disp == 1 && !rec_buf.empty()) {
            cout << "\nLast " << rec_buf.size() << " steps:\n" << (steps > fa + lb ? "... " : "");
            for (auto& r : rec_buf) cout << (r.is_odd ? " --["+to_string(r.N)+"x"+(r.p>=0?"+":"")+r.p.get_str()+"]--> " : " --[/2]--> ") << formatBigNumber(r.val) << " "; cout << "\n";
        }
        res.stats = { oS > 0 ? (double)eS / oS : 0.0, (double)c4k[0], (double)c4k[1], (double)c4k[3], (double)c4k[2], (double)oS, (double)steps, (double)eS, (double)oS1, (double)oS2, sum_log_N };
        res.final_val_str = current.get_str(); res.peak_step = peak_step; res.peak_digits = getExactDigits(peak_val);
        res.nadir_step = nadir_step; res.nadir_digits = getExactDigits(nadir_val);
        res.trans_11 = trans_11; res.trans_13 = trans_13; res.trans_31 = trans_31; res.trans_33 = trans_33;

        if (oS > 0 && sgn(current) != 0) {
            long int exp_cur = 0, exp_init = 0;
            double mant_cur = abs(mpz_get_d_2exp(&exp_cur, current.get_mpz_t()));
            double mant_init = abs(mpz_get_d_2exp(&exp_init, mpz_class(seed_str).get_mpz_t()));
            double log2_ratio = (log2(mant_cur) + exp_cur) - (log2(mant_init) + exp_init);
            res.cesaro_perturbation = (log2_ratio - sum_log_N + (double)eS) / (double)oS;
        } else {
            res.cesaro_perturbation = numeric_limits<double>::quiet_NaN();
        }

        return res;
    }
}

void run_anatomy_trace(const string& seed_str, long long N1, mpz_class p1, long long N2, mpz_class p2) {
    cout << "\n=====================================================================" << endl;
    cout << "   ACT ANATOMY TRACE INITIALIZED" << endl;
    cout << "=====================================================================" << endl;
    cout << "Target Seed  : " << formatBigNumber(mpz_class(seed_str)) << endl;
    double iei = (log((double)abs(N1)) + log((double)abs(N2))) / (2.0 * log(2.0));
    double estEO = calculateTheoreticalEO(N1, N2, p1, p2);
    double p_delta = iei - estEO;
    int c1_sig = fast_mod4(mpz_class(to_string(N1)) + p1);
    int c2_sig = fast_mod4(mpz_class(to_string(N2)) + p2);
    string sys_label = "ECF(" + to_string(N1) + "x" + (p1>=0?"+":"") + p1.get_str() + ", " + to_string(N2) + "x" + (p2>=0?"+":"") + p2.get_str() + ")";
    string reg_str = (estEO == 1.0) ? "Regime I (Quantized Gravity rho = 1.00)"
                   : ((estEO == 2.0) ? "Regime II (Quantized Gravity rho = 2.00)"
                                     : "Regime III (Quantized Gravity rho = 3.00)");

    cout << "System Defined    : " << sys_label << "\n";
    cout << "Routing Signatures: (C1, C2) = (" << c1_sig << ", " << c2_sig << ") | " << reg_str << "\n";
    cout << "Expansion Index I : " << fixed << setprecision(12) << iei << "\n";
    cout << "Drift Discriminant (Theoretical Delta*): " << (p_delta >= 0 ? "+" : "") << fixed << setprecision(12) << p_delta
         << (p_delta < 0 ? "  ==> [Negative-Drift Regime (AACC predicts boundedness)]\n" : "  ==> [Positive-Drift Regime (Outside AACC Scope)]\n");
    
    vector<FuzzConfig> single_cfg = {{1, N1, N2, (long long)p1.get_si(), (long long)p2.get_si(), (int)round(estEO), p_delta}};
    HorizonEstimate h_est = calculate_heuristic_baseline_horizon(seed_str, single_cfg);
    long long m_st = h_est.buffered_horizon;

    cout << "\n[*] Theoretical Boundary Evaluation:\n";
    cout << "    - Seed Magnitude : " << getExactDigits(mpz_class(seed_str)) << " digits\n";
    if (h_est.has_negative_drift) {
        cout << "    - Expected Evaporation Scale (1x T_evap) : " << h_est.expected_evap << " steps\n";
        cout << "    - Safety-Buffered Horizon (2x T_evap)    : " << m_st << " steps [2x margin for transients & cycle closure]\n";
    } else {
        cout << "    - Fallback Exploration Horizon (Delta* > 0) : " << m_st << " steps\n";
    }

    int disp = 0, fa = 0, lb = 0; string input_buf;
    cout << "[?] Enter Max steps (0 to use Safety-Buffered Horizon): "; getline(cin, input_buf);
    if (!input_buf.empty()) { try { long long user_steps = stoll(input_buf); if (user_steps > 0) m_st = user_steps; } catch(...) {} }

    cout << "Display:\n  0: None\n  1: First 'a' and last 'b' steps\n  2: Full sequence\nChoice: ";
    getline(cin, input_buf); if (!input_buf.empty()) { try { disp = stoi(input_buf); } catch(...) { disp = 0; } }
    if (disp == 1) {
        cout << "  First (a): "; getline(cin, input_buf); if (!input_buf.empty()) { try { fa = stoi(input_buf); } catch(...) {} }
        cout << "  Last (b): "; getline(cin, input_buf); if (!input_buf.empty()) { try { lb = stoi(input_buf); } catch(...) {} }
    }

    g_interrupt_flag = 0;
    ACTResult res = ACT::simulateTrajectory(seed_str, N1, N2, p1, p2, m_st, disp, fa, lb);
    if (res.end_message == "INTERRUPTED") return;

    long long tS = (long long)res.stats[6];
    long long eS_cnt = (long long)res.stats[7];
    long long oS_cnt = (long long)res.stats[5];
    long long c4k0 = (long long)res.stats[1];
    long long c4k1 = (long long)res.stats[2];
    long long c4k3 = (long long)res.stats[3];
    long long c4k2 = (long long)res.stats[4];
    long long oS1_cnt = (long long)res.stats[8];
    long long oS2_cnt = (long long)res.stats[9];

    double m_total = res.stats[5], m1 = res.stats[8], m2 = res.stats[9];
    double empirical_ei = (m_total > 0) ? (m1 / m_total) * (log((double)abs(N1)) / log(2.0)) + (m2 / m_total) * (log((double)abs(N2)) / log(2.0)) : iei;
    double empirical_delta = empirical_ei - res.stats[0];

    double pct0 = (tS > 0) ? ((double)c4k0 / tS) * 100.0 : 0.0;
    double pct1 = (tS > 0) ? ((double)c4k1 / tS) * 100.0 : 0.0;
    double pct3 = (tS > 0) ? ((double)c4k3 / tS) * 100.0 : 0.0;
    double pct2 = (tS > 0) ? ((double)c4k2 / tS) * 100.0 : 0.0;

    // Unified --- ACT Finite-Trajectory Results ---
    double struct_drift = empirical_ei - res.stats[0]; // I_m - E/O
    double exact_finite_drift = struct_drift + res.cesaro_perturbation;
    double freq_residual = struct_drift - p_delta;
    double total_residual = exact_finite_drift - p_delta;

    cout << "\n--- ACT Finite-Trajectory Results ---\n";
    cout << "Initial Seed : " << formatBigNumber(mpz_class(seed_str)) << "\n";
    cout << "Configuration: " << sys_label << "\n";
    cout << "Routing Signatures (C1, C2)    : (" << c1_sig << ", " << c2_sig << ")\n";
    cout << "Haar Stationary Regime         : " << (estEO == 1.0 ? "I" : (estEO == 2.0 ? "II" : "III")) << "\n";
    cout << "Quantized Gravity rho          : " << fixed << setprecision(0) << estEO << "\n";
    cout << "Theoretical Exp. Index (I)     : " << fixed << setprecision(12) << iei << "\n";
    cout << "Theoretical Discriminant Delta*: " << (p_delta >= 0 ? "+" : "") << fixed << setprecision(12) << p_delta << "\n";
    cout << "Finite Outcome : " << res.end_message << "\n";

    if (res.loop_detected) {
        cout << "  |- Floyd Detection Step  : " << res.cycle_data.steps_to_collision << "\n";
        cout << "  |- Preperiod (mu)        : " << res.cycle_data.steps_to_cycle_start << "\n";
        cout << "  |- Fundamental Period    : " << res.cycle_data.cycle_length << "\n";
        cout << "  |- Canonical Anchor      : " << formatBigNumber(res.cycle_data.cycle_min_abs) << "\n";
    }

    cout << "\nTotal elementary steps : " << tS << "\n";
    cout << "Even steps (S0 + S2)   : " << eS_cnt << "\n";
    cout << "Odd steps  (S1 + S3)   : " << oS_cnt << " (4k+1: " << oS1_cnt << " | 4k+3: " << oS2_cnt << ")\n";
    cout << "4n+0 (S0): " << c4k0 << " steps (" << fixed << setprecision(5) << pct0 << "%)\n";
    cout << "4n+1 (S1): " << c4k1 << " steps (" << fixed << setprecision(5) << pct1 << "%)\n";
    cout << "4n+2 (S2): " << c4k2 << " steps (" << fixed << setprecision(5) << pct2 << "%)\n";
    cout << "4n+3 (S3): " << c4k3 << " steps (" << fixed << setprecision(5) << pct3 << "%)\n";

    cout << "\nEmpirical E/O Ratio        : " << fixed << setprecision(12) << res.stats[0] << "\n";
    cout << "Empirical Exp. Index (I_m) : " << fixed << setprecision(12) << empirical_ei << "\n";
    cout << "Observed Drift (I_m - E/O) : " << (struct_drift >= 0 ? "+" : "") << fixed << setprecision(12) << struct_drift << "\n";

    if (res.status == RunStatus::SINGULAR_ZERO_REACHED) {
        cout << "Cesaro Offset epsilon_m    : N/A after zero absorption\n";
    } else {
        cout << "Cesaro Offset epsilon_m    : " << (res.cesaro_perturbation >= 0 ? "+" : "") << fixed << setprecision(12) << res.cesaro_perturbation << "\n";
        cout << "Exact Finite Drift Delta_m : " << (exact_finite_drift >= 0 ? "+" : "") << fixed << setprecision(12) << exact_finite_drift << "\n";
    }
    cout << "Frequency Residual (E_freq): " << (freq_residual >= 0 ? "+" : "") << fixed << setprecision(12) << freq_residual << "\n";
    if (res.status != RunStatus::SINGULAR_ZERO_REACHED) {
        cout << "Total Residual (E_total)   : " << (total_residual >= 0 ? "+" : "") << fixed << setprecision(12) << total_residual << "\n";
    }

    // S2 Gateway Empirical First-Order Diagnostics
    uint64_t total_trans = res.trans_11 + res.trans_13 + res.trans_31 + res.trans_33;
    if (total_trans > 0) {
        uint64_t row1 = res.trans_11 + res.trans_13;
        uint64_t row3 = res.trans_31 + res.trans_33;
        double p11 = (row1 > 0) ? (double)res.trans_11 / row1 : 0.0;
        double p13 = (row1 > 0) ? (double)res.trans_13 / row1 : 0.0;
        double p31 = (row3 > 0) ? (double)res.trans_31 / row3 : 0.0;
        double p33 = (row3 > 0) ? (double)res.trans_33 / row3 : 0.0;

        double r1 = ((double)(res.trans_11 + res.trans_33) - (double)(res.trans_13 + res.trans_31)) / (double)total_trans;
        double h1 = 0.0; if (p11 > 0) h1 -= p11 * log2(p11); if (p13 > 0) h1 -= p13 * log2(p13);
        double h3 = 0.0; if (p31 > 0) h3 -= p31 * log2(p31); if (p33 > 0) h3 -= p33 * log2(p33);
        double cond_entropy = ((double)row1 / total_trans) * h1 + ((double)row3 / total_trans) * h3;

        cout << "\n--- S2 (4n+2) Gateway Empirical First-Order Diagnostics ---\n";
        cout << "Encoding : S1=0, S3=1\n";
        cout << "Gateway transitions : " << total_trans << "\n";
        cout << "Initial odd-state discrepancy : " << ((long long)oS_cnt - (long long)total_trans > 0 ? "+" : "") << ((long long)oS_cnt - (long long)total_trans) << " (Endpoint effect)\n";
        cout << "Transition counts:\n";
        cout << "  S1 -> S1 : " << res.trans_11 << "\n";
        cout << "  S1 -> S3 : " << res.trans_13 << "\n";
        cout << "  S3 -> S1 : " << res.trans_31 << "\n";
        cout << "  S3 -> S3 : " << res.trans_33 << "\n";
        cout << "Lag-1 correlation (R1) : " << (r1 >= 0 ? "+" : "") << fixed << setprecision(9) << r1 << "\n";
        cout << "Conditional entropy    : " << fixed << setprecision(9) << cond_entropy << " bits\n";
        cout << "Independent 1/2 benchmark : 1.000000000 bits\n";
        cout << "[!] Interpretation: Finite-sample first-order diagnostics only. No claim of independence or memory erasure.\n";
    }

    cout << "\nLifecycle samples: Digit count at floor(q * total_steps), q = 0.1,...,0.9.";
    printDynastyReport(res.digit_history, getExactDigits(mpz_class(res.final_val_str)), tS, res.peak_step, res.peak_digits, res.nadir_step, res.nadir_digits);

    if (res.loop_detected) {
        cout << "\n=====================================================================" << endl;
        cout << "   [C] CANONICAL CYCLE CERTIFICATE" << endl;
        cout << "=====================================================================" << endl;
        cout << " - Cycle Length     : " << res.cycle_data.cycle_length << " steps\n";
        cout << " - anchor(min_abs)  : " << formatBigNumber(res.cycle_data.cycle_min_abs) << "\n";
        cout << " - min_signed_val   : " << formatBigNumber(res.cycle_data.cycle_min_signed) << "\n";
        cout << " - max_signed_val   : " << formatBigNumber(res.cycle_data.cycle_max_signed) << "\n";
        cout << " - Raw Witness Preview: \n" << format_witness(res.cycle_data.raw_witness, "         ") << "\n";
        cout << " - Cycle-Seq Hash   : " << res.cycle_data.sequence_hash << "\n";
        cout << " - Full System Hash : " << res.cycle_data.full_system_hash << "\n";
        cout << "   [!] Hash Specification (For Third-Party Verification):\n";
        cout << "       1. Canonical anchor: Element with smallest absolute value (if tied, smallest signed value).\n";
        cout << "       2. Sequence: Forward iteration starting from anchor.\n";
        cout << "       3. Format: Signed base-10 ASCII (positive integers carry explicit '+'), comma-delimited, no spaces.\n";
        cout << "       4. Length: Exact 'Cycle Length' elements (closing repeated anchor is not included in hash sequence).\n";
        cout << "       5. Full System str format: 'N1=a,p1=b,N2=c,p2=d,Len=L;Seq=S'\n";
        cout << "          (where S is the canonical sequence, inserted without literal square brackets)\n";
        cout << "=====================================================================\n";
        cout << "\nShow Loop cycle (y/n)? ";
        if (getYesNoPrompt("")) {
            int l_disp = 0;
            cout << "Display:\n  0: None\n  1: First 'a' and last 'b' steps\n  2: Full sequence\nChoice: ";
            string choice_buf; getline(cin, choice_buf); if (!choice_buf.empty()) { try { l_disp = stoi(choice_buf); } catch(...) { l_disp = 0; } }

            if (l_disp > 0) {
                int l_fa = 0, l_lb = 0;
                if (l_disp == 1) {
                    cout << "  First (a): "; getline(cin, choice_buf); if (!choice_buf.empty()) { try { l_fa = stoi(choice_buf); } catch(...) {} }
                    cout << "  Last (b): "; getline(cin, choice_buf); if (!choice_buf.empty()) { try { l_lb = stoi(choice_buf); } catch(...) {} }
                }
                int sz = (int)res.loop_sequence.size();
                cout << "\n--- Loop Cycle (" << sz << " steps) ---\n";

                // Canonical anchor alignment
                int c_idx = 0;
                mpz_class m_abs = res.loop_sequence[0], m_sgn = res.loop_sequence[0];
                for (int i = 0; i < sz; ++i) {
                    if (res.loop_sequence[i] < m_sgn) m_sgn = res.loop_sequence[i];
                    if (abs(res.loop_sequence[i]) < abs(m_abs) || (abs(res.loop_sequence[i]) == abs(m_abs) && res.loop_sequence[i] < m_abs)) {
                        m_abs = res.loop_sequence[i]; c_idx = i;
                    }
                }

                if (l_disp == 2) {
                    for (int i = 0; i < sz; ++i) cout << formatBigNumber(res.loop_sequence[(c_idx + i) % sz]) << " -> ";
                    cout << formatBigNumber(res.loop_sequence[c_idx]) << " (Loop closes)\n";
                } else if (l_disp == 1) {
                    for (int i = 0; i < min(l_fa, sz); ++i) cout << formatBigNumber(res.loop_sequence[(c_idx + i) % sz]) << " -> ";
                    if (l_fa + l_lb < sz) cout << "... -> ";
                    for (int i = max(l_fa, sz - l_lb); i < sz; ++i) cout << formatBigNumber(res.loop_sequence[(c_idx + i) % sz]) << " -> ";
                    cout << formatBigNumber(res.loop_sequence[c_idx]) << " (Loop closes)\n";
                }
            }
        }

    } else if (res.status == RunStatus::SINGULAR_ZERO_REACHED) {
        cout << "\n=====================================================================" << endl;
        cout << "   [Z] TERMINAL ZERO-ABSORPTION WITNESS" << endl;
        cout << "=====================================================================" << endl;
        cout << " - System Absorbed  : " << sys_label << "\n";
        cout << " - Hitting Step     : " << res.cycle_data.steps_to_collision << "\n";
        cout << " - Raw Witness Preview: \n" << format_witness(res.cycle_data.raw_witness, "         ") << "\n";
        cout << " - Witness Hash     : " << res.cycle_data.full_system_hash << "\n";
        cout << "   [!] Witness Specification (For Third-Party Verification):\n";
        cout << "       1. String format: 'N1=a,p1=b,N2=c,p2=d;step=S;predecessor=P;successor=0'\n";
        cout << "       2. Encoding: UTF-8/ASCII bytes, no BOM, no terminal newline.\n";
        cout << "=====================================================================\n";
    } else if (res.status == RunStatus::STEP_LIMIT_REACHED || res.status == RunStatus::MAGNITUDE_CUTOFF_EXCEEDED) {
        cout << "\n=====================================================================" << endl;
        cout << "   [U] FINITE-HORIZON UNRESOLVED RECORD" << endl;
        cout << "=====================================================================" << endl;
        cout << " - System Topology   : " << sys_label << "\n";
        cout << " - Theoretical Drift : " << (p_delta >= 0 ? "+" : "") << fixed << setprecision(12) << p_delta << (p_delta > 0 ? " (Positive)" : " (Negative)") << "\n";
        cout << " - Executed Steps    : " << tS << "\n";
        cout << " - Terminal State    : " << formatBigNumber(mpz_class(res.final_val_str)) << "\n";
        cout << " - Terminal Magnitude: " << getExactDigits(mpz_class(res.final_val_str)) << " decimal digits\n";
        cout << " - Observed Drift (I_m - E/O): " << (empirical_delta >= 0 ? "+" : "") << fixed << setprecision(12) << empirical_delta << "\n";
        cout << " - Outcome Status    : UNRESOLVED AT FINITE HORIZON\n\n";

        cout << "   [Scientific Interpretation]\n";
        if (p_delta > 0) {
            uint32_t start_digits = getExactDigits(mpz_class(seed_str));
            uint32_t end_digits = getExactDigits(mpz_class(res.final_val_str));
            cout << "   The computed trajectory exhibits sustained finite-horizon growth\n";
            cout << "   consistent with the positive stationary-drift prediction. It grew\n";
            cout << "   from " << start_digits << " to " << end_digits << " decimal digits during " << tS << " iterations.\n\n";
            cout << "   This finite computation does not prove that the orbit diverges to\n";
            cout << "   infinity, nor does it exclude later contraction, zero absorption,\n";
            cout << "   or eventual periodicity.\n";
        } else {
            cout << "   The trajectory reached the computational horizon without closure.\n";
            cout << "   While Delta* < 0 implies unconditional almost-all contraction, this specific\n";
            cout << "   transient exceeds the current step limit. Horizon Escalation is recommended.\n";
        }
        cout << " - Raw Record Preview: \n" << format_witness(res.cycle_data.raw_witness, "         ") << "\n";
        cout << " - Record Hash       : " << res.cycle_data.full_system_hash << "\n";
        cout << "=====================================================================\n";
    }
}

// =====================================================================
// [ MAIN SYSTEM MENU ]
// =====================================================================

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    std::signal(SIGINT, handle_sigint);

    while (true) {
        cout << "=====================================================================" << endl;
        cout << "   AACC TOPODYNAMIC CRUCIBLE VERIFIER - ACADEMIC EDITION [v6.10-TH]" << endl;
        cout << "   (Strict Archival Release: Tri-State Finite-Horizon Certificates)" << endl;
        cout << "=====================================================================" << endl;
        cout << " [1] Mode 1: AACC Stratified Boundary Sweep (Random Negative-Drift)" << endl;
        cout << " [2] Mode 2: Complete First-Quadrant 4096-Cell Bounding Matrix" << endl;
        cout << " [3] Mode 3: ACT Trajectory Anatomy (Custom Surgical Trace)" << endl;
        cout << " [4] Exit" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        int mode = 0; string input_buf;
        while (true) {
            cout << "Enter deployment mode (1-4): "; getline(cin, input_buf);
            if (!input_buf.empty()) { try { mode = stoi(input_buf); if(mode>=1 && mode<=4) break; } catch(...) {} }
            cout << "  [Error] Please enter 1, 2, 3, or 4.\n";
        }
        if (mode == 4) break;

        if (mode == 1) {
            cout << "\n=====================================================================" << endl;
            cout << "   [ENGINE 1] AACC STRATIFIED BOUNDARY SWEEP" << endl;
            cout << "=====================================================================" << endl;

            int target_configs = 30;
            cout << "[?] Enter Number of Configs to test (default 30): ";
            getline(cin, input_buf); if (!input_buf.empty()) { try { target_configs = stoi(input_buf); } catch(...) {} }

            string shared_seed = unified_seed_input(); if (shared_seed.empty()) continue;
            vector<FuzzConfig> configs = generate_stratified_configs(target_configs);
            HorizonEstimate h_est = calculate_heuristic_baseline_horizon(shared_seed, configs);
            long long phase1_steps = h_est.buffered_horizon;

            cout << "\n[*] Theoretical Boundary Evaluation: \n";
            cout << "    - Target configs : " << target_configs << " (Delta* < 0, Stratified across rho in {1, 2, 3})\n";
            cout << "    - Worst-Case Evaporation Scale (1x T_evap) : " << h_est.expected_evap << " steps\n";
            cout << "    - Safety-Buffered Horizon (2x T_evap)      : " << phase1_steps << " steps [2x margin for transients & cycle closure]\n";

            cout << "[?] Enter Max Steps (0 to use Safety-Buffered Horizon): ";
            getline(cin, input_buf);
            if (!input_buf.empty()) { try { long long u_steps = stoll(input_buf); if (u_steps > 0) phase1_steps = u_steps; } catch(...) {} }

            cout << "\n=====================================================================" << endl;
            cout << "   STRATIFIED ECF(A,B) CONFIGURATIONS (" << configs.size() << " SYSTEMS)" << endl;
            cout << "=====================================================================" << endl;
            for (size_t i = 0; i < configs.size(); ++i) {
                cout << "   [" << right << setw(3) << setfill(' ') << i+1 << "] " << setw(26) << left << format_ecf(configs[i].n1, configs[i].p1, configs[i].n2, configs[i].p2)
                     << " | Delta*= " << fixed << setprecision(5) << configs[i].delta << "\n";
            }

            g_interrupt_flag = 0;
            cout << "\n=====================================================================" << endl;
            cout << "   [PHASE 1] HIGH-SPEED MACROSCOPIC SWEEP (" << phase1_steps << " STEPS) " << endl;
            cout << "=====================================================================" << endl;

            atomic<int> config_index(0);
            unique_ptr<char[]> emp_results(new char[configs.size()]);
            unique_ptr<CycleInfo[]> info_results(new CycleInfo[configs.size()]);
            unique_ptr<atomic<bool>[]> ready_flags(new atomic<bool>[configs.size()]);
            for(size_t i=0; i<configs.size(); ++i) ready_flags[i].store(false);

            vector<thread> worker_threads;
            for (int i = 0; i < 8; ++i) worker_threads.emplace_back(matrix_sweep_worker, cref(configs), ref(config_index), emp_results.get(), info_results.get(), ready_flags.get(), cref(shared_seed), phase1_steps);

            int p1_cleared = 0;
            vector<FuzzConfig> unresolved_list;
            for (size_t i = 0; i < configs.size(); ++i) {
                while (!ready_flags[i].load() && !g_interrupt_flag) this_thread::sleep_for(chrono::milliseconds(20));
                if (g_interrupt_flag) break;

                const FuzzConfig& cfg = configs[i];
                const CycleInfo& info = info_results[i];
                cout << "[+] P1 [" << right << setw(3) << setfill(' ') << cfg.original_id << "/" << configs.size() << "] " << setw(23) << left << format_ecf(cfg.n1, cfg.p1, cfg.n2, cfg.p2) << " | Delta*=" << fixed << setprecision(5) << cfg.delta;

                if (info.status == RunStatus::CYCLE_DETECTED || info.status == RunStatus::SINGULAR_ZERO_REACHED) {
                    cout << " --> [" << statusToString(info.status) << ": Len " << info.cycle_length << ", anchor(min_abs)=" << formatBigNumber(info.cycle_min_abs) << "]\n";
                    p1_cleared++;
                } else {
                    cout << " --> [UNRESOLVED (Timeout)]\n";
                    unresolved_list.push_back(cfg);
                }
            }
            for (auto& t : worker_threads) { if (t.joinable()) t.join(); }

            // Phase 1.5 Escalation for timeouts
            if (!unresolved_list.empty() && !g_interrupt_flag) {
                int escalation_level = 0;
                long long current_deep_steps = phase1_steps;
                cout << "\n=====================================================================" << endl;
                cout << "   [PHASE 1.5] HORIZON ESCALATION FOR AACC ANOMALIES" << endl;
                cout << "=====================================================================" << endl;
                while (!unresolved_list.empty() && !g_interrupt_flag && escalation_level < 10) {
                    current_deep_steps *= 2; escalation_level++;
                    cout << "\n   >>> [ESCALATION LEVEL " << escalation_level << " | x" << (1 << escalation_level) << " MULTIPLIER ] -> " << current_deep_steps << " steps" << endl;
                    vector<FuzzConfig> next_unresolved;
                    for (size_t u_idx = 0; u_idx < unresolved_list.size(); ++u_idx) {
                        if (g_interrupt_flag) { next_unresolved.push_back(unresolved_list[u_idx]); continue; }
                        const auto& cfg = unresolved_list[u_idx];
                        cout << "   [*] Resolving [ID " << right << setw(3) << setfill('0') << cfg.original_id << "] " << left << format_ecf(cfg.n1, cfg.p1, cfg.n2, cfg.p2) << " ... " << flush;
                        CycleInfo deep_info = simulate_ecf(cfg, shared_seed, current_deep_steps);
                        if (deep_info.status == RunStatus::CYCLE_DETECTED) {
                            cout << "[RESOLVED -> BOUNDED (Cycle): Len " << deep_info.cycle_length << ", anchor(min_abs)=" << formatBigNumber(deep_info.cycle_min_abs) << "]\n";
                            p1_cleared++;
                        } else if (deep_info.status == RunStatus::SINGULAR_ZERO_REACHED) {
                            cout << "[RESOLVED -> BOUNDED (Zero Absorption)]\n";
                            p1_cleared++;
                        } else {
                            cout << "[STILL UNRESOLVED (Timeout)]\n";
                            next_unresolved.push_back(cfg);
                        }
                    }
                    unresolved_list = next_unresolved;
                }
            }

            if (!g_interrupt_flag) {
                cout << "\n=====================================================================" << endl;
                cout << "   FINAL VERIFICATION REPORT: " << p1_cleared << " / " << target_configs << " CONCORDANCE" << endl;
                cout << "=====================================================================" << endl;
            }

        } else if (mode == 2) {
            cout << "\n=====================================================================" << endl;
            cout << "   [ENGINE 2] COMPLETE FIRST-QUADRANT BOUNDING MATRIX (4096-CELL)" << endl;
            cout << "=====================================================================" << endl;

            cout << "   [ SCIENTIFIC PREMISE ]" << endl;
            cout << "   For positive odd multipliers, rho <= 3 implies that any negative" << endl;
            cout << "   stationary-drift system must satisfy N1*N2 < 64 (i.e., N1*N2 <= 63)." << endl;
            cout << "   This 4096-cell bounding matrix exhaustively maps all 131 possible" << endl;
            cout << "   negative-drift multiplier-signature configurations in the 1st quadrant." << endl;
            cout << "---------------------------------------------------------------------" << endl;

            // Generate full range up to N=63 for 4096 cells
            vector<long long> base_N; vector<long long> base_p;
            for (long long n = 1; n <= 63; n += 2) {
                base_N.push_back(n); base_p.push_back(1);
                base_N.push_back(n); base_p.push_back(-1);
            }
            int NUM_CONFIGS = base_N.size() * base_N.size();

            cout << "   Multipliers (N) : {1, 3, 5, ..., 63} (All Delta*<0 theoretical bounds)" << endl;
            cout << "   Base Constants (p): {+1, -1}" << endl;
            cout << "   Lattice Expansions: p1 = (p_base) + 4u, p2 = (p_base) + 4v" << endl;
            cout << "   Total Combinations: 64 x 64 = " << NUM_CONFIGS << " Configurations" << endl;
            cout << "---------------------------------------------------------------------" << endl;

            string seed_str = unified_seed_input(); if (seed_str.empty()) continue;

            long long u = 0, v = 0;
            cout << "\n--- Modular Lattice Expansion Configuration (u,v Range: -250000 to 250000) ---\n";
            while(true) { cout << "Enter lattice displacement u for p1 (p1 = sign*1 + 4*u): "; getline(cin, input_buf); try { u = stoll(input_buf); break; } catch(...) {} }
            while(true) { cout << "Enter lattice displacement v for p2 (p2 = sign*1 + 4*v): "; getline(cin, input_buf); try { v = stoll(input_buf); break; } catch(...) {} }

            vector<FuzzConfig> flat_configs; vector<char> flat_blueprints;
            for (size_t r = 0; r < base_N.size(); ++r) {
                for (size_t c = 0; c < base_N.size(); ++c) {
                    long long n1 = base_N[r], p1 = base_p[r] + 4 * u, n2 = base_N[c], p2 = base_p[c] + 4 * v;
                    int m1 = (int)((n1 + p1) % 4); if (m1 < 0) m1 += 4;
                    int m2 = (int)((n2 + p2) % 4); if (m2 < 0) m2 += 4;
                    int actual_rho = -1;
                    if (m1 == 2 && m2 == 0) actual_rho = 1; else if ((m1 == 2 && m2 == 2) || (m1 == 0 && m2 == 0)) actual_rho = 2; else if (m1 == 0 && m2 == 2) actual_rho = 3;
                    double delta = compute_delta_prime(n1, n2, actual_rho);
                    flat_blueprints.push_back((delta < 0) ? 'N' : 'P');
                    flat_configs.push_back({(int)flat_configs.size() + 1, n1, n2, p1, p2, actual_rho, delta});
                }
            }

            HorizonEstimate h_est = calculate_heuristic_baseline_horizon(seed_str, flat_configs);
            long long sweep_max_steps = h_est.buffered_horizon;
            cout << "\n[*] Theoretical Boundary Evaluation:\n";
            cout << "    - Seed Magnitude : " << getExactDigits(mpz_class(seed_str)) << " digits\n";
            cout << "    - Worst-Case Evaporation Scale (1x T_evap) : " << h_est.expected_evap << " steps\n";
            cout << "    - Safety-Buffered Horizon (2x T_evap)      : " << sweep_max_steps << " steps [2x margin for transients & cycle closure]\n";

            cout << "[?] Enter Max Steps for Empirical Sweep (0 to use Safety-Buffered Horizon): ";
            getline(cin, input_buf); if (!input_buf.empty()) { try { long long user_steps = stoll(input_buf); if (user_steps > 0) sweep_max_steps = user_steps; } catch(...) {} }

            int p1_disp = 1, p1_fa = 10, p1_lb = 10;
            cout << "\n[?] Phase 1 Matrix Display: [1] Truncated Fold (First A, Last B) [2] Full (" << NUM_CONFIGS << " rows)\nChoice [Default 1]: ";
            getline(cin, input_buf); if (!input_buf.empty()) { try { p1_disp = stoi(input_buf); } catch(...) {} }
            if (p1_disp == 1) {
                cout << "    First (A) [Default 10]: "; getline(cin, input_buf); if (!input_buf.empty()) { try { p1_fa = stoi(input_buf); } catch(...) {} }
                cout << "    Last  (B) [Default 10]: "; getline(cin, input_buf); if (!input_buf.empty()) { try { p1_lb = stoi(input_buf); } catch(...) {} }
                if (p1_fa < 0) p1_fa = 0; if (p1_lb < 0) p1_lb = 0;
            }

            cout << "\n=====================================================================" << endl;
            cout << "   [ PHASE 1: A PRIORI TOPOLOGICAL PREDICTIONS (O(1) Time) ]" << endl;
            cout << "=====================================================================" << endl;
            cout << "   [N] Negative stationary drift (Delta* < 0)" << endl;
            cout << "       AACC predicts eventual periodicity or zero absorption." << endl;
            cout << "   [P] Positive stationary drift (Delta* > 0)" << endl;
            cout << "       Not executed in this negative-drift-focused experiment." << endl;
            cout << "---------------------------------------------------------------------------------" << endl;

            for (size_t i = 0; i < flat_configs.size(); ++i) {
                if (p1_disp == 1 && (p1_fa + p1_lb < (int)flat_configs.size())) {
                    if (i >= (size_t)p1_fa && i < flat_configs.size() - (size_t)p1_lb) {
                        if (i == (size_t)p1_fa) cout << " ... [ " << flat_configs.size() - p1_fa - p1_lb << " intermediate configurations visually omitted ] ...\n";
                        continue;
                    }
                }
                cout << " [" << right << setw(4) << setfill('0') << flat_configs[i].original_id << "] | "
                     << setw(35) << setfill(' ') << left << format_ecf(flat_configs[i].n1, flat_configs[i].p1, flat_configs[i].n2, flat_configs[i].p2)
                     << " | " << setw(10) << right << fixed << setprecision(5) << showpos << flat_configs[i].delta << noshowpos
                     << " |     " << flat_blueprints[i] << "\n";
            }

            g_interrupt_flag = 0;
            unique_ptr<char[]> emp_results(new char[NUM_CONFIGS]);
            unique_ptr<CycleInfo[]> info_results(new CycleInfo[NUM_CONFIGS]);
            unique_ptr<atomic<bool>[]> ready_flags(new atomic<bool>[NUM_CONFIGS]);
            for(int i=0; i<NUM_CONFIGS; ++i) ready_flags[i].store(false);

            cout << "\n=====================================================================" << endl;
            cout << "   [ PHASE 2: MULTI-THREADED ASYMMETRIC CRUCIBLE ]" << endl;
            cout << "=====================================================================" << endl;
            cout << "   [*] FOCUSED OUTPUT MODE: Only displaying Delta* < 0 valid targets.\n";
            cout << "   [*] Positive-Drift systems are strictly exempted from execution.\n";
            cout << "---------------------------------------------------------------------------------" << endl;

            atomic<int> index_counter(0); vector<thread> worker_threads;
            for (int i = 0; i < 8; ++i) worker_threads.emplace_back(matrix_sweep_worker, cref(flat_configs), ref(index_counter), emp_results.get(), info_results.get(), ready_flags.get(), cref(seed_str), sweep_max_steps);

            int count_Z = 0, count_C = 0, count_U = 0, total_neg = 0, count_P = 0;
            long long max_resolved_step = 0;
            vector<pair<FuzzConfig, CycleInfo>> certificate_log;
            vector<FuzzConfig> unresolved_list;

            for (int i = 0; i < NUM_CONFIGS; ++i) {
                while (!ready_flags[i].load() && !g_interrupt_flag) this_thread::sleep_for(chrono::milliseconds(20));
                if (g_interrupt_flag) break;

                auto& cfg = flat_configs[i]; char emp = emp_results[i]; const CycleInfo& info = info_results[i];
                string status_str;

                if (cfg.delta < 0) {
                    total_neg++;
                    if (emp == 'Z') {
                        count_Z++; status_str = "BOUNDED -> Zero Absorption [Step " + to_string(info.steps_to_cycle_start) + "]";
                        if (info.steps_to_cycle_start > max_resolved_step) max_resolved_step = info.steps_to_cycle_start;
                    }
                    else if (emp == 'C') {
                        count_C++; status_str = "BOUNDED -> Cycle [Step " + to_string(info.steps_to_cycle_start) + " (Len " + to_string(info.cycle_length) + "), anchor(min_abs)=" + formatBigNumber(info.cycle_min_abs) + "]";
                        if (info.steps_to_cycle_start > max_resolved_step) max_resolved_step = info.steps_to_cycle_start;
                    }
                    else { count_U++; status_str = "UNRESOLVED (Timeout)"; unresolved_list.push_back(cfg); }

                    if (emp == 'C' || emp == 'Z') certificate_log.push_back({cfg, info});

                    cout << " [" << right << setw(4) << setfill('0') << cfg.original_id << "] | " << setw(35) << setfill(' ') << left << format_ecf(cfg.n1, cfg.p1, cfg.n2, cfg.p2) << " | " << string(1, emp) << " | " << status_str << "\n" << flush;
                } else {
                    count_P++;
                }
            }
            for (auto& t : worker_threads) { if (t.joinable()) t.join(); }

            // === PHASE 2.5: HORIZON ESCALATION ===
            if (!unresolved_list.empty() && !g_interrupt_flag) {
                int escalation_level = 0;
                long long current_deep_steps = sweep_max_steps;
                cout << "\n=====================================================================" << endl;
                cout << "   [PHASE 2.5] HORIZON ESCALATION FOR UNRESOLVED TARGET" << endl;
                cout << "=====================================================================" << endl;
                cout << "   [*] " << unresolved_list.size() << " Negative-Drift systems reached Horizon without locking into a cycle." << endl;
                cout << "   [*] Initiating Doubling Pursuit to resolve finite-horizon closure..." << endl;

                while (!unresolved_list.empty() && !g_interrupt_flag && escalation_level < 10) {
                    current_deep_steps *= 2;
                    escalation_level++;
                    cout << "\n   >>> [ESCALATION LEVEL " << escalation_level << " | x" << (1 << escalation_level) << " MULTIPLIER ] -> " << current_deep_steps << " steps" << endl;

                    vector<FuzzConfig> next_unresolved;
                    for (size_t u_idx = 0; u_idx < unresolved_list.size(); ++u_idx) {
                        if (g_interrupt_flag) { next_unresolved.push_back(unresolved_list[u_idx]); continue; }
                        const auto& cfg = unresolved_list[u_idx];
                        cout << "   [*] Resolving [ID " << right << setw(4) << setfill('0') << cfg.original_id << "] " << setw(26) << setfill(' ') << left << format_ecf(cfg.n1, cfg.p1, cfg.n2, cfg.p2) << " ... " << flush;
                        CycleInfo deep_info = simulate_ecf(cfg, seed_str, current_deep_steps);

                        if (g_interrupt_flag) { next_unresolved.push_back(cfg); continue; }

                        if (deep_info.status == RunStatus::CYCLE_DETECTED) {
                            cout << "[RESOLVED -> BOUNDED (Cycle): Step " << deep_info.steps_to_cycle_start << " (Len " << deep_info.cycle_length << "), anchor(min_abs)=" << formatBigNumber(deep_info.cycle_min_abs) << "]\n";
                            count_C++; count_U--; emp_results[cfg.original_id - 1] = 'C'; info_results[cfg.original_id - 1] = deep_info; certificate_log.push_back({cfg, deep_info});
                            if (deep_info.steps_to_cycle_start > max_resolved_step) max_resolved_step = deep_info.steps_to_cycle_start;
                        } else if (deep_info.status == RunStatus::SINGULAR_ZERO_REACHED) {
                            cout << "[RESOLVED -> BOUNDED (Zero Absorption)]: Step " << deep_info.steps_to_cycle_start << "]\n";
                            count_Z++; count_U--; emp_results[cfg.original_id - 1] = 'Z'; info_results[cfg.original_id - 1] = deep_info; certificate_log.push_back({cfg, deep_info});
                            if (deep_info.steps_to_cycle_start > max_resolved_step) max_resolved_step = deep_info.steps_to_cycle_start;
                        } else {
                            cout << "[STILL UNRESOLVED (Timeout)]\n";
                            next_unresolved.push_back(cfg);
                        }
                    }
                    unresolved_list = next_unresolved;
                }
            }

            if (!g_interrupt_flag) {
                cout << "\n=====================================================================" << endl;
                cout << "   FINITE-HORIZON COMPUTATIONAL SUMMARY" << endl;
                cout << "=====================================================================" << endl;
                cout << " - Total Configurations Mapped              : " << NUM_CONFIGS << "\n";
                cout << " - Positive-Drift Systems (Not Executed)    : " << count_P << "\n";
                cout << " - Negative-Drift Systems (Delta* < 0)      : " << total_neg << "\n\n";
                cout << " Resolved (Negative-drift):\n";
                cout << "   Zero absorption (Z)                      : " << count_Z << "\n";
                cout << "   Finite cycle detected (C)                : " << count_C << "\n\n";
                cout << " Unresolved (Negative-drift):\n";
                cout << "   Step limit reached (U)                   : " << count_U << "\n";
                cout << "---------------------------------------------------------------------\n";
                cout << " Maximum resolved step  : " << max_resolved_step << "\n";
                if (sweep_max_steps > 0) cout << " Horizon utilization    : " << fixed << setprecision(2) << ((double)max_resolved_step / sweep_max_steps) * 100.0 << "%\n";
                cout << "---------------------------------------------------------------------\n";
                cout << " [ FORMAL CONCLUSION ]\n";
                cout << " The 4096-cell bounding matrix completely covers the " << total_neg << "-configuration\n";
                cout << " negative-drift region for positive odd multipliers. For the given\n";
                cout << " seed and lattice displacement, " << (count_Z + count_C) << " / " << total_neg << " configurations resolved to\n";
                cout << " zero or a detected finite cycle within the finite horizon.\n";
                if (count_U == 0) cout << " No counterexample was found among the " << total_neg << " negative-drift configurations.\n";
                cout << "\n * Note: This experiment provides finite computational support for the\n";
                cout << "   AACC negative-drift prediction. It does not establish the universal\n";
                cout << "   conjecture over all parameter quadruples and all integer seeds.\n";
                cout << "=====================================================================\n";

                if (!certificate_log.empty()) {
                    cout << "\n[?] Generate Cryptographic Cycle Certificates for this run? (y/n): ";
                    if (getYesNoPrompt("")) {
                        cout << "\n=====================================================================" << endl;
                        cout << "   [ PHASE 3: CRYPTOGRAPHIC OUTCOME CERTIFICATES ]" << endl;
                        cout << "=====================================================================" << endl;
                        for (const auto& log : certificate_log) {
                            if (log.second.status == RunStatus::CYCLE_DETECTED) {
                                cout << " [C] Canonical Cycle Certificate | ID " << right << setw(4) << setfill('0') << log.first.original_id << " | " << left << format_ecf(log.first.n1, log.first.p1, log.first.n2, log.first.p2) << "\n";
                                cout << "     Len: " << log.second.cycle_length << " | anchor(min_abs): " << formatBigNumber(log.second.cycle_min_abs) << "\n";
                                cout << "     min_signed: " << formatBigNumber(log.second.cycle_min_signed) << " | max_signed: " << formatBigNumber(log.second.cycle_max_signed) << "\n";
                                cout << "     Raw Witness Preview: \n" << format_witness(log.second.raw_witness, "         ") << "\n";
                                cout << "     Cycle-Seq Hash   : " << log.second.sequence_hash << "\n";
                                cout << "     Full System Hash : " << log.second.full_system_hash << "\n\n";
                            } else {
                                cout << " [Z] Terminal Zero-Absorption Witness | ID " << right << setw(4) << setfill('0') << log.first.original_id << " | " << left << format_ecf(log.first.n1, log.first.p1, log.first.n2, log.first.p2) << "\n";
                                cout << "     Hitting Step    : " << log.second.steps_to_cycle_start << "\n";
                                cout << "     Raw Witness Preview: \n" << format_witness(log.second.raw_witness, "         ") << "\n";
                                cout << "     Witness Hash    : " << log.second.full_system_hash << "\n\n";
                            }
                        }
                        cout << "   [!] Hash Specification (For Third-Party Verification):\n";
                        cout << "       1. Canonical anchor: Element with smallest absolute value\n";
                        cout << "          (if tied, smallest signed value).\n";
                        cout << "       2. Sequence: Forward iteration starting from anchor.\n";
                        cout << "       3. Format: Signed base-10 ASCII, comma-delimited, no spaces.\n";
                        cout << "       4. Length: Exact 'Cycle Length' elements (no trailing comma).\n";
                        cout << "       5. Encoding: UTF-8/ASCII bytes, no BOM, no terminal newline.\n";
                        cout << "       6. Full System str format: 'N1=a,p1=b,N2=c,p2=d,Len=L;Seq=S'\n";
                        cout << "          (where S is the canonical sequence, inserted without literal square brackets)\n";
                        cout << "       7. Terminal Witness format: 'N1=a,p1=b,N2=c,p2=d;step=S;predecessor=P;successor=0'\n";
                        cout << "=====================================================================\n";
                    }
                }

                while (true) {
                    cout << "\n[?] Enter Configuration ID Number (1-" << NUM_CONFIGS << ") for Deep Anatomy Trace, or 0 to return to Main Menu: ";
                    getline(cin, input_buf);
                    if (input_buf.empty()) continue;
                    int target_id;
                    try { target_id = stoi(input_buf); } catch(...) { cout << "  [Error] Invalid Input.\n"; continue; }
                    if (target_id == 0) break;
                    if (target_id > 0 && target_id <= NUM_CONFIGS) {
                        auto& cfg = flat_configs[target_id - 1];
                        run_anatomy_trace(seed_str, cfg.n1, mpz_class(to_string(cfg.p1)), cfg.n2, mpz_class(to_string(cfg.p2)));
                    } else {
                        cout << "  [Error] Invalid Configuration Number.\n";
                    }
                }
            }
        } else if (mode == 3) {
            cout << "\n=====================================================================" << endl;
            cout << "   [ENGINE 3] ACT TRAJECTORY ANATOMY TRACE" << endl;
            cout << "=====================================================================" << endl;

            string seed_str = unified_seed_input(); if (seed_str.empty()) continue;
            long long N1, N2; mpz_class p1, p2;

            cout << "\n=====================================================================" << endl;
            cout << "   ACT CONFIGURATION MODE" << endl;
            cout << "=====================================================================" << endl;
            cout << "  [1] Manual Input (Custom N and p)" << endl;
            cout << "  [2] Auto-Generate Edge Case for Negative Drift (Delta* < 0)" << endl;
            cout << "  [3] Auto-Generate Edge Case for Positive Drift (Delta* > 0)" << endl;
            cout << "---------------------------------------------------------------------" << endl;

            int cfg_mode = 1;
            while (true) { cout << "Choice: "; getline(cin, input_buf); if (!input_buf.empty()) { try { cfg_mode = stoi(input_buf); if (cfg_mode >= 1 && cfg_mode <= 3) break; } catch(...) {} } }

            if (cfg_mode == 1) {
                N1 = getValidOddInput("Enter N1 (odd, [-99, 99]): ", false, "-99", "99").get_si();
                p1 = getValidOddInput("Enter p1 (odd, [-1000000001, 1000000001]): ", false, "-1000000001", "1000000001");
                N2 = getValidOddInput("Enter N2 (odd, [-99, 99]): ", false, "-99", "99").get_si();
                p2 = getValidOddInput("Enter p2 (odd, [-1000000001, 1000000001]): ", false, "-1000000001", "1000000001");
                string ignore_buf; getline(cin, ignore_buf);
            } else {
                mt19937 gen(g_rng_seed == 0 ? random_device{}() : g_rng_seed);
                uniform_int_distribution<int> sign_dist(0, 1);
                uniform_int_distribution<long long> p_offset_dist(-25000000, 25000000);
                uniform_int_distribution<int> rho_dist(1, 3);
                int target_rho = rho_dist(gen); long long abs_N1 = 0, abs_N2 = 0;
                if (cfg_mode == 2) {
                    if (target_rho == 1) { abs_N1 = 1; abs_N2 = 3; } else if (target_rho == 2) { abs_N1 = 3; abs_N2 = 5; } else { abs_N1 = 7; abs_N2 = 9; }
                } else {
                    if (target_rho == 1) { abs_N1 = 1; abs_N2 = 5; } else if (target_rho == 2) { abs_N1 = 3; abs_N2 = 7; } else { abs_N1 = 7; abs_N2 = 11; }
                }
                if (sign_dist(gen)) swap(abs_N1, abs_N2);
                N1 = abs_N1 * (sign_dist(gen) ? 1 : -1); N2 = abs_N2 * (sign_dist(gen) ? 1 : -1);
                int c1_target, c2_target;
                if (target_rho == 1) { c1_target = 2; c2_target = 0; } else if (target_rho == 3) { c1_target = 0; c2_target = 2; } else { if (sign_dist(gen)) { c1_target = 2; c2_target = 2; } else { c1_target = 0; c2_target = 0; } }
                long long m_N1 = (N1 % 4); if (m_N1 < 0) m_N1 += 4; long long m_N2 = (N2 % 4); if (m_N2 < 0) m_N2 += 4;
                long long base_p1 = (c1_target - m_N1) % 4; if (base_p1 < 0) base_p1 += 4;
                long long base_p2 = (c2_target - m_N2) % 4; if (base_p2 < 0) base_p2 += 4;
                p1 = mpz_class(to_string(base_p1)) + mpz_class(to_string(4 * p_offset_dist(gen)));
                p2 = mpz_class(to_string(base_p2)) + mpz_class(to_string(4 * p_offset_dist(gen)));
            }
            run_anatomy_trace(seed_str, N1, p1, N2, p2);
        }
    }
    return 0;
}

