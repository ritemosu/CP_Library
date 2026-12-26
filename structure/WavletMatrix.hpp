#pragma once
// GitHub Link
// https://github.com/ritemosu/CP_Library/blob/main/structure/WavletMatrix.hpp

#include <bits/stdc++.h>
using namespace std;

using u64 = uint64_t;

struct BitVector {
    int n;
    // bit列
    vector<u64> A;
    // bit列popcntの累積和
    vector<u64> rank64;
    BitVector() {}
    BitVector(int N) {
        n = (N+63) / 64;
        A.resize(n+1); rank64.resize(n+1);
    }   

    int popcnt(u64 x) {return __builtin_popcountll(x);}
    void set(int i) { A[i/64] |= 1ull << (i & 63); } // i/64のbit列のi%64部分に+1
    void build() {
        for (int i=0; i<n; ++i) rank64[i+1] = rank64[i] + popcnt(A[i]);
    }
    int rank(int i) {
        return rank64[i / 64] + popcnt(A[i/64] & ((u64(1) << (i&63)) - 1));
    }
};

struct WaveletMatrix {

    int H,N;
    vector<BitVector> dat;
    vector<vector<long long>> sums;
    
    WaveletMatrix(vector<int> A) : N(A.size()) {
        int mx = A.empty() ? 0 : *max_element(A.begin(), A.end());
        H = max(1, (int)bit_width((unsigned)mx));
        dat.resize(H);
        sums.resize(H+1);
        sums[H].resize(N+1);
        for (int i=0; i<N; i++) sums[H][i+1] = sums[H][i] + A[i];
        vector<int> nxt(N);
        for (int h=H-1; h >= 0; --h) {
            BitVector bv(N);
            sums[h].resize(N+1);
            for (int i=0; i<N; i++) if ((A[i] >> h) & 1) bv.set(i);
            bv.build();
            dat[h] = std::move(bv);
            int p0 = 0, p1 = N - dat[h].rank(N);
            for (int i=0; i < N; i++) {
                if (A[i] >> h & 1) nxt[p1++] = A[i];
                else               nxt[p0++] = A[i];
            }
            swap(A,nxt);
            for (int i=0; i<N; i++) sums[h][i+1] = sums[h][i] + A[i];
        }
    }

    tuple<int,int,int,int> get_subtree_range(int h, int l, int r) {
        int a0 = l - dat[h].rank(l), a1 = dat[h].rank(l);
        int b0 = r - dat[h].rank(r), b1 = dat[h].rank(r);
        int c0 = N - dat[h].rank(N);
        return make_tuple(a0, b0, c0 + a1, c0 + b1);
    }

    // [l, r) で k 番目 (0-indexed) に小さい値
    int kth_smallest(int l, int r, int k) {
        assert(0 <= l && l <= r && r <= N && 0 <= k && k < r - l);
        return kth_smallest_rec(H, l, r, k); 
    }

    // [l, r) で k 番目 (0-indexed) に大きい値
    int kth_largest(int l, int r, int k) {
        assert(0 <= l && l <= r && r <= N && 0 <= k && k < r - l);
        return kth_smallest_rec(H, l, r, r-l-1-k);
    }

    // [l, r) に含まれる x 未満の値の個数
    int count_less(int l, int r, int x) {
        assert(0 <= l && l <= r && r <= N);
        if (x >= (1LL << H)) return r - l;
        if (x <= 0) return 0;
        return count_rec(H, l, r, x);
    }

    // [l, r) に含まれる upper 未満の最大値（なければ nullopt）
    optional<int> prev_value(int l, int r, int upper) {
        int c = count_less(l, r, upper);
        if (c == 0) return nullopt;
        return kth_smallest(l, r, c-1);
    }

    // [l, r) に含まれる lower 以上の最小値（なければ nullopt）
    optional<int> next_value(int l, int r, int lower) {
        int c = count_less(l, r, lower);
        if (c == r - l) return nullopt;
        return kth_smallest(l,r,c);
    }

    // [l, r) に含まれる lower 以上 upper 未満の値の個数
    int range_freq(int l, int r, int lower, int upper) {
        assert(0 <= l && l <= r && r <= N);
        return count_less(l,r,upper) - count_less(l,r,lower);
    }

    int kth_smallest_rec(int h, int l, int r, int k) {
        if (h == 0) return 0;
        auto [l0, r0, l1, r1] = get_subtree_range(h - 1, l, r);
        int left_size = r0 - l0;
        if (k < left_size) {
            return kth_smallest_rec(h-1, l0, r0, k);
        } else {
            return (1 << (h-1)) + kth_smallest_rec(h-1, l1, r1, k - left_size);
        }
    }

    int count_rec(int h, int l, int r, int k) {
        if (h == 0) return 0;
        auto [l0, r0, l1, r1] = get_subtree_range(h-1, l, r);
        int left_size = r0-l0;
        int i = k >> (h-1);
        if (i&1) {
            return left_size + count_rec(h-1, l1, r1, k);
        } else {
            return count_rec(h-1, l0, r0, k);
        }
    }

    // [l, r) に含まれる k 未満の値の総和
    long long sum(int l, int r, int k) {
        if (k <= 0) return 0;
        if (k >= (1LL << H)) return sums[H][r] - sums[H][l];
        return sum_rec(H, l, r, k);
    }

    long long sum_rec(int h, int l, int r, int k) {
        if (h == 0) return 0;
        auto [l0, r0, l1, r1] = get_subtree_range(h-1, l,r);
        int i = k >> (h-1);
        if (i&1) return sums[h-1][r0] - sums[h-1][l0] + sum_rec(h-1,l1,r1,k);
        else return sum_rec(h-1,l0,r0,k);
    }

};
