
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 20;

int a[1 << MAXN];
int temp[1 << MAXN];

long long greaterCnt[MAXN + 1];
long long lessCnt[MAXN + 1];

struct SegmentTree {
    long long normal[4 * MAXN + 10];
    long long flipped[4 * MAXN + 10];
    bool lazy[4 * MAXN + 10];

    void build(int node, int l, int r) {
        if (l == r) {
            normal[node] = greaterCnt[l];
            flipped[node] = lessCnt[l];
            return;
        }

        int mid = (l + r) / 2;

        build(node * 2, l, mid);
        build(node * 2 + 1, mid + 1, r);

        normal[node] =
            normal[node * 2] + normal[node * 2 + 1];

        flipped[node] =
            flipped[node * 2] + flipped[node * 2 + 1];
    }

    void push(int node) {
        if (!lazy[node])
            return;

        swap(normal[node * 2], flipped[node * 2]);
        swap(normal[node * 2 + 1], flipped[node * 2 + 1]);

        lazy[node * 2] ^= 1;
        lazy[node * 2 + 1] ^= 1;

        lazy[node] = false;
    }

    void update(int node, int l, int r, int ql, int qr) {
        if (ql > r || qr < l)
            return;

        if (ql <= l && r <= qr) {
            swap(normal[node], flipped[node]);
            lazy[node] ^= 1;
            return;
        }

        push(node);

        int mid = (l + r) / 2;

        update(node * 2, l, mid, ql, qr);
        update(node * 2 + 1, mid + 1, r, ql, qr);

        normal[node] =
            normal[node * 2] + normal[node * 2 + 1];

        flipped[node] =
            flipped[node * 2] + flipped[node * 2 + 1];
    }

    long long answer() {
        return normal[1];
    }
} st;

void mergeSort(int l, int r, int level) {
    if (l >= r)
        return;

    int mid = (l + r) / 2;

    mergeSort(l, mid, level - 1);
    mergeSort(mid + 1, r, level - 1);

    // Count pairs where left element > right element.
    int j = mid + 1;

    for (int i = l; i <= mid; i++) {
        while (j <= r && a[j] < a[i])
            j++;

        greaterCnt[level] += j - (mid + 1);
    }

    // Count pairs where left element < right element.
    j = mid + 1;

    for (int i = l; i <= mid; i++) {
        while (j <= r && a[j] <= a[i])
            j++;

        lessCnt[level] += r - j + 1;
    }

    // Merge both sorted halves.
    int i = l;
    j = mid + 1;

    int p = l;

    while (i <= mid && j <= r) {
        if (a[i] <= a[j])
            temp[p++] = a[i++];
        else
            temp[p++] = a[j++];
    }

    while (i <= mid)
        temp[p++] = a[i++];

    while (j <= r)
        temp[p++] = a[j++];

    for (int i = l; i <= r; i++)
        a[i] = temp[i];
}

int main() {
    int n;

    scanf("%d", &n);

    int sz = 1 << n;

    for (int i = 0; i < sz; i++)
        scanf("%d", &a[i]);

    if (n > 0)
        mergeSort(0, sz - 1, n);

    if (n > 0)
        st.build(1, 1, n);

    int m;
    scanf("%d", &m);

    while (m--) {
        int q;
        scanf("%d", &q);

        if (q > 0)
            st.update(1, 1, n, 1, q);

        printf("%lld\n", n > 0 ? st.answer() : 0LL);
    }

    return 0;
}
