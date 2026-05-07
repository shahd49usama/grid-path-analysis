#include <stdio.h>
#include <stdlib.h>

// Structure to represent a point on the grid
typedef struct {
    int x, y;
} Point;

// Function to calculate nCr optimized to avoid overflow
long long combination(int n, int r) {
    if (r < 0 || r > n) return 0;
    if (r == 0 || r == n) return 1;
    if (r > n / 2) r = n - r; 

    long long res = 1;
    for (int i = 1; i <= r; i++) {
        res = res * (n - i + 1) / i;
    }
    return res;
}

// Function to calculate total monotonic paths (Right and Up only)
long long count_paths(int x1, int y1, int x2, int y2) {
    if (x2 < x1 || y2 < y1) return 0;
    int dx = x2 - x1;
    int dy = y2 - y1;
    return combination(dx + dy, dx);
}

// Function to calculate paths between two points avoiding forbidden point F
long long safe_paths(int x1, int y1, int x2, int y2, int fx, int fy) {
    long long total = count_paths(x1, y1, x2, y2);
    // Paths through F: (P_start -> F) * (F -> P_end)
    long long through_f = count_paths(x1, y1, fx, fy) * count_paths(fx, fy, x2, y2);
    return total - through_f;
}

// Sorting points in monotonic order (ascending X, then ascending Y)
void sort_points(Point p[]) {
    for (int i = 0; i < 2; i++) {
        for (int j = i + 1; j < 3; j++) {
            if (p[i].x > p[j].x || (p[i].x == p[j].x && p[i].y > p[j].y)) {
                Point temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }
}

int main() {
    int N;
    Point A, B, C, F;
    Point S = {0, 0}; 

    printf("Enter Grid Size N (for N x N): ");
    if (scanf("%d", &N) != 1) return 1;
    Point T = {N - 1, N - 1};

    printf("Enter Point A (x y): ");
    scanf("%d %d", &A.x, &A.y);
    printf("Enter Point B (x y): ");
    scanf("%d %d", &B.x, &B.y);
    printf("Enter Point C (x y): ");
    scanf("%d %d", &C.x, &C.y);
    printf("Enter Forbidden Point F (x y): ");
    scanf("%d %d", &F.x, &F.y);

    // Sorting special points
    Point P[3] = {A, B, C};
    sort_points(P);
    Point P1 = P[0], P2 = P[1], P3 = P[2];

    printf("\n--- Monotonic Order of Points ---\n");
    printf("P1: (%d,%d) | P2: (%d,%d) | P3: (%d,%d)\n", P1.x, P1.y, P2.x, P2.y, P3.x, P3.y);

    // 1. Calculate N_all: (S -> P1 -> P2 -> P3 -> T)
    long long n_all = safe_paths(S.x, S.y, P1.x, P1.y, F.x, F.y) *
                     safe_paths(P1.x, P1.y, P2.x, P2.y, F.x, F.y) *
                     safe_paths(P2.x, P2.y, P3.x, P3.y, F.x, F.y) *
                     safe_paths(P3.x, P3.y, T.x, T.y, F.x, F.y);

    // 2. Calculate Individual Cases
    // Case P1 & P2 only: (S -> P1 -> P2 -> T) - N_all
    long long case_12 = (safe_paths(S.x, S.y, P1.x, P1.y, F.x, F.y) *
                        safe_paths(P1.x, P1.y, P2.x, P2.y, F.x, F.y) *
                        safe_paths(P2.x, P2.y, T.x, T.y, F.x, F.y)) - n_all;

    // Case P2 & P3 only: (S -> P2 -> P3 -> T) - N_all
    long long case_23 = (safe_paths(S.x, S.y, P2.x, P2.y, F.x, F.y) *
                        safe_paths(P2.x, P2.y, P3.x, P3.y, F.x, F.y) *
                        safe_paths(P3.x, P3.y, T.x, T.y, F.x, F.y)) - n_all;

    // Case P1 & P3 only: (S -> P1 -> P3 -> T) - N_all
    long long case_13 = (safe_paths(S.x, S.y, P1.x, P1.y, F.x, F.y) *
                        safe_paths(P1.x, P1.y, P3.x, P3.y, F.x, F.y) *
                        safe_paths(P3.x, P3.y, T.x, T.y, F.x, F.y)) - n_all;

    // Output detailed cases
    printf("\n--- Breakdown of Exactly Two Rule ---\n");
    printf("Paths through P1 and P2 ONLY: %lld\n", case_12);
    printf("Paths through P2 and P3 ONLY: %lld\n", case_23);
    printf("Paths through P1 and P3 ONLY: %lld\n", case_13);
    printf("N_all (Paths through all three): %lld\n", n_all);

    // Final Total
    long long total_valid = case_12 + case_23 + case_13;
    printf("\n====================================\n");
    printf("TOTAL VALID PATHS (Exactly Two): %lld\n", total_valid);
    printf("====================================\n");

    return 0;
}
