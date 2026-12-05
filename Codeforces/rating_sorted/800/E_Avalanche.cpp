    /*
    author:  Arnav M
    */
    // ================== LIMITS REFERENCE ==================
    // INT_MAX        // int
    // INT_MIN
    //
    // LONG_MAX       // long
    // LONG_MIN
    //
    // LLONG_MAX      // long long
    // LLONG_MIN
    //
    // UINT_MAX       // unsigned int
    // ULONG_MAX      // unsigned long
    // ULLONG_MAX     // unsigned long long
    // ======================================================

    #include <bits/stdc++.h>
    #include <ext/pb_ds/assoc_container.hpp>
    #include <ext/pb_ds/tree_policy.hpp>

    using namespace std;
    using namespace __gnu_pbds;

    // ----- TYPEDEFS -----
    using ll = int64_t;
    using vi = vector<ll>;
    using vll = vector<ll>;
    using viiii = vector<vector<ll>>;
    using i128 = __int128_t;

    // ----- MACROS -----
    #define int int64_t
    #define rep(i,a,b) for(int i=(a); i<(b); i++)
    #define per(i,a,b) for(int i=(a); i>=(b); i--)
    #define all(x) (x).begin(), (x).end()
    #define rall(x) (x).rbegin(), (x).rend()
    #define sz(x) ((int)(x).size())
    #define pb push_back
    #define ff first
    #define ss second
    #define adder(v) accumulate(all(v), 0LL)

    // ----- CUSTOM HASH -----
    struct custom_hash {
        static uint64_t splitmix64(uint64_t x) {
            x += 0x9e3779b97f4a7c15;
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
            x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
            return x ^ (x >> 31);
        }

        size_t operator()(uint64_t x) const {
            static const uint64_t FIXED_RANDOM =
                chrono::steady_clock::now().time_since_epoch().count();

            return splitmix64(x + FIXED_RANDOM);
        }
    };

    // Fast Hash Map
    template<typename K, typename V>
    using fast_u_map = gp_hash_table<K, V, custom_hash>;

    // ----- PBDS -----
    typedef tree<
        int,
        null_type,
        less<int>,
        rb_tree_tag,
        tree_order_statistics_node_update
    > ordered_set;

    // find_by_order(k)
    // order_of_key(x)

    // ================== SIEVE OF ERATOSTHENES ==================

    // ----- BASIC SIEVE -----
    // TC: O(n log log n)
    // const int N = 1e7 + 10;
    // vector<bool> is_prime(N, true);

    // void sieve_basic() {
    //     is_prime[0] = is_prime[1] = false;
    //
    //     for (int i = 2; i <= N - 1; i++) {
    //         if (is_prime[i]) {
    //             for (int j = 2 * i; j <= N - 1; j += i) {
    //                 is_prime[j] = false;
    //             }
    //         }
    //     }
    // }


    // ----- OPTIMIZED SIEVE -----
    // TC: O(n log log n)
    // const int N = 1e7 + 10;
    // vector<bool> is_prime(N, true);
    //
    // void sieve() {
    //     is_prime[0] = is_prime[1] = false;
    //
    //     for (int i = 2; i * i < N; i++) { // or i*i <= N-1
    //         if (is_prime[i]) {
    //             for (int j = i * i; j < N; j += i) { // or j <= N-1
    //                 is_prime[j] = false;
    //             }
    //         }
    //     }
    // }

    // ----- SEGMENTED SIEVE -----
    // TC: O(sqrt(R) log log sqrt(R) + (R-L+1) log log R)
    // SC: O(sqrt(R) + R-L+1)
    //
    // const int N = 1e7 + 10;
    // vector<bool> is_prime(N, true);
    // vector<int> primes;
    // vector<bool> segment;
    //
    // void sieve() {
    //     is_prime[0] = is_prime[1] = false;
    //
    //     for (int i = 2; i * i < N; i++) {
    //         if (is_prime[i]) {
    //             for (int j = i * i; j < N; j += i) {
    //                 is_prime[j] = false;
    //             }
    //         }
    //     }
    //
    //     for (int i = 2; i < N; i++) {
    //         if (is_prime[i]) {
    //             primes.pb(i);
    //         }
    //     }
    // }
    //
    // void segmented_sieve(int L, int R) {
    //     segment.assign(R - L + 1, true);
    //
    //     for (int p : primes) {
    //         if (p * p > R) break;
    //
    //         int start = max(p * p, ((L + p - 1) / p) * p);
    //
    //         for (int j = start; j <= R; j += p) {
    //             segment[j - L] = false;
    //         }
    //     }
    //
    //     if (L == 1) {
    //         segment[0] = false;
    //     }
    // }

    // Fast I/O
    void fast_io() {
        ios::sync_with_stdio(false);
        cin.tie(nullptr);
    }

    int binexp(int a, int b, int mod) //if mod is 10^18 then binmul
    {
        a %= mod;
        int res = 1;
        while(b)
        {
            if(b & 1)
            {
                res = (res * a) % mod;//if mod~10^18: res=binmul(res,a,mod);
            }
            b >>= 1;
            a = (a * a) % mod; //if mod~10^18: a=binmul(a,a,mod);
        }
        return res;
    }

    int binmul(int a, int b, int mod) //if mod is 10^18 then binmul
    {
        a %= mod;
        int res = 0;
        while(b)
        {
            if(b & 1)
            {
                res = (res + a) % mod;
            }
            b >>= 1;
            a = (a + a) % mod;
        }
        return res;
    }
    int mex(vi &a)
    {
    int n=a.size();
    vector<int> freq(n+1,0);
    for(int x:a)
    {
        freq[x]++;
    }
    rep(i,0,a.size())
    {
        if(freq[i]==0) return i;
    }
    return n;
    }
    // ----- INTERACTIVE QUERY -----
    int ask(int a, int b) {
        cout << "? " << a << " " << b << endl;
        int res;
        cin >> res;
        return res;
    }

    // ================== DISJOINT SET UNION (DSU) ==================
    // TC: O(alpha(n)) amortized per operation ≈ O(1)
    // SC: O(n)
    //
    // Path Compression + Union by Size

    struct DSU
    {
        vi parent,size;
        DSU(int n)
        {
            parent.resize(n+1);
            iota(all(parent),0);
            size.assign(n+1,1);
        }
        int find(int x)
        {
            if(parent[x]==x) return x;
            return parent[x]=find(parent[x]);
        }
        bool unite(int a,int b)
        {
            a=find(a);
            b=find(b);
            if(a==b) return 0;
            if(size[a]<size[b]) swap(a,b);
            parent[b]=a;
            size[a]+=size[b];
            return 1;
        }
    };

    void solve() {
        int n,k;cin>>n>>k;
        vi a(n);rep(i,0,n) cin>>a[i];
        int sum=0;
        for(int i=n-1;i>=0;i--)
        {
            a[i]+=sum;
            sum+=a[i];
            if(i+k<n) sum-=a[i+k];
        }
        if(adder((a)) &1) cout<<"Alice"<<endl;
        else cout<<"Bob"<<endl;
    }

    int32_t main() {
        fast_io();

        auto start = chrono::high_resolution_clock::now();

        int t = 1;
        cin >> t;

        while (t--) {
            solve();
        }

        auto end = chrono::high_resolution_clock::now();

        cerr << "Time: "
            << chrono::duration<double, milli>(end - start).count()
            << " ms\n";

        return 0;
    }