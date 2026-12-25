/*
 * tools/aircraft/skin.c - the slow parts of make.py: what of a rich model is
 * outside, the edges folded away down to Ace Combat 3's budget, and a plain
 * rasteriser. Built by make.py with the machine's own C compiler.
 */
#include <stdlib.h>
#include <string.h>
#include <math.h>
/* ---- how many of the 26 straight ways out of each cell are free ---- */
void ways(const unsigned char *g, int nx, int ny, int nz, unsigned char *count) {
    long n = (long)nx * ny * nz; unsigned char *f = malloc(n); memset(count, 0, n);
    for (int d = 0; d < 27; ++d) {
        int dx = d / 9 - 1, dy = d / 3 % 3 - 1, dz = d % 3 - 1; if (!dx && !dy && !dz) continue;
        for (int a = 0; a < nx; ++a) { int x = dx > 0 ? a : nx - 1 - a;
        for (int b = 0; b < ny; ++b) { int y = dy > 0 ? b : ny - 1 - b;
        for (int c = 0; c < nz; ++c) { int z = dz > 0 ? c : nz - 1 - c; long k = ((long)x*ny+y)*nz+z; int px = x-dx, py = y-dy, pz = z-dz;
            unsigned char o = px < 0 || py < 0 || pz < 0 || px >= nx || py >= ny || pz >= nz ? 1 : f[((long)px*ny+py)*nz+pz];
            f[k] = o && !g[k]; count[k] += f[k]; } } }
    }
    free(f);
}
/* ---- edges folded away, the cheapest first (quadrics); points of kind 1 stay on the plane z = 0 ---- */
typedef struct { double a[10]; } Q;
typedef struct { double cost, p[3]; int u, v, su, sv; } E;
static int nv, nf; static double (*V)[3]; static int (*F)[3]; static Q *q; static int *stamp, *kind; static char *dead;
static int **adj, *na, *ca; static E *heap; static long nh, ch;
static void qplane(Q *o, double a, double b, double c, double d, double w) { double p[4] = { a, b, c, d }; int k = 0; for (int i = 0; i < 4; ++i) for (int j = i; j < 4; ++j) o->a[k++] += w * p[i] * p[j]; }
static double qat(const Q *o, const double *p) { const double *a = o->a, x = p[0], y = p[1], z = p[2];
    return a[0]*x*x + 2*a[1]*x*y + 2*a[2]*x*z + 2*a[3]*x + a[4]*y*y + 2*a[5]*y*z + 2*a[6]*y + a[7]*z*z + 2*a[8]*z + a[9]; }
static void push(E e) { if (nh == ch) heap = realloc(heap, (ch = ch ? 2*ch : 1 << 16) * sizeof(E)); long i = nh++; while (i && heap[(i-1)/2].cost > e.cost) { heap[i] = heap[(i-1)/2]; i = (i-1)/2; } heap[i] = e; }
static E pop(void) { E r = heap[0], e = heap[--nh]; long i = 0; for (;;) { long c = 2*i+1; if (c >= nh) break; if (c+1 < nh && heap[c+1].cost < heap[c].cost) ++c; if (heap[c].cost >= e.cost) break; heap[i] = heap[c]; i = c; } heap[i] = e; return r; }
static void link_(int v, int f) { if (na[v] == ca[v]) adj[v] = realloc(adj[v], (ca[v] = ca[v] ? 2*ca[v] : 8) * sizeof(int)); adj[v][na[v]++] = f; }
static void edge(int u, int v) {
    if (u == v) return;
    Q s; for (int i = 0; i < 10; ++i) s.a[i] = q[u].a[i] + q[v].a[i];
    E e = { 1e300, { 0, 0, 0 }, u, v, stamp[u], stamp[v] }; const int mid = kind[u] | kind[v];
    double c[4][3]; int n = 0; for (int i = 0; i < 3; ++i) { c[0][i] = V[u][i]; c[1][i] = V[v][i]; c[2][i] = (V[u][i]+V[v][i])/2; } n = 3;
    const double *a = s.a;
    if (mid) { double D = a[0]*a[4]-a[1]*a[1]; if (fabs(D) > 1e-6 * (a[0]+a[4]) * (a[0]+a[4])) { c[3][0] = (-a[3]*a[4]+a[6]*a[1])/D; c[3][1] = (-a[0]*a[6]+a[1]*a[3])/D; c[3][2] = 0; n = 4; } }
    else { double D = a[0]*(a[4]*a[7]-a[5]*a[5]) - a[1]*(a[1]*a[7]-a[5]*a[2]) + a[2]*(a[1]*a[5]-a[4]*a[2]), t = a[0]+a[4]+a[7];
        if (fabs(D) > 1e-5 * t*t*t) { double b0 = -a[3], b1 = -a[6], b2 = -a[8];
            c[3][0] = (b0*(a[4]*a[7]-a[5]*a[5]) - a[1]*(b1*a[7]-a[5]*b2) + a[2]*(b1*a[5]-a[4]*b2))/D;
            c[3][1] = (a[0]*(b1*a[7]-b2*a[5]) - b0*(a[1]*a[7]-a[5]*a[2]) + a[2]*(a[1]*b2-b1*a[2]))/D;
            c[3][2] = (a[0]*(a[4]*b2-a[5]*b1) - a[1]*(a[1]*b2-b1*a[2]) + b0*(a[1]*a[5]-a[4]*a[2]))/D; n = 4; } }
    double len = 0; for (int i = 0; i < 3; ++i) len += (V[u][i]-V[v][i])*(V[u][i]-V[v][i]);
    for (int k = n - 1; k >= 0; --k) { if (mid) c[k][2] = 0; double far = 0; for (int i = 0; i < 3; ++i) far += (c[k][i]-c[2][i])*(c[k][i]-c[2][i]); if (far > 4 * len) continue;
        double w = qat(&s, c[k]); if (w < 0) w = 0; w += 1e-7 * len; if (w < e.cost) { e.cost = w; memcpy(e.p, c[k], sizeof e.p); } }
    push(e);
}
static int turns(int v, int other, const double *p) {     /* a face of v would turn over */
    for (int i = 0; i < na[v]; ++i) { int f = adj[v][i]; if (dead[f]) continue; int *t = F[f]; if (t[0]==other||t[1]==other||t[2]==other) continue;
        double a[2][3][3]; for (int k = 0; k < 3; ++k) for (int j = 0; j < 3; ++j) { a[0][k][j] = V[t[k]][j]; a[1][k][j] = t[k] == v ? p[j] : V[t[k]][j]; }
        double n[2][3], l[2]; for (int s = 0; s < 2; ++s) { double x[3], y[3]; for (int j = 0; j < 3; ++j) { x[j] = a[s][1][j]-a[s][0][j]; y[j] = a[s][2][j]-a[s][0][j]; }
            n[s][0] = x[1]*y[2]-x[2]*y[1]; n[s][1] = x[2]*y[0]-x[0]*y[2]; n[s][2] = x[0]*y[1]-x[1]*y[0]; l[s] = sqrt(n[s][0]*n[s][0]+n[s][1]*n[s][1]+n[s][2]*n[s][2]); }
        if (l[0] < 1e-12) continue;
        if (n[0][0]*n[1][0]+n[0][1]*n[1][1]+n[0][2]*n[1][2] < .1 * l[0]*l[1]) return 1; }
    return 0;
}
static int bad_link(int u, int v) {     /* more than the edge's own two (one) common neighbours */
    int faces = 0, common = 0; static int *mark, tick, size; if (size < nv) { mark = realloc(mark, nv * sizeof(int)); memset(mark, 0, nv * sizeof(int)); size = nv; } ++tick;
    for (int i = 0; i < na[u]; ++i) { int f = adj[u][i]; if (dead[f]) continue; int has = 0; for (int k = 0; k < 3; ++k) { if (F[f][k] == v) has = 1; mark[F[f][k]] = tick; } faces += has; }
    mark[u] = 0; mark[v] = 0;
    for (int i = 0; i < na[v]; ++i) { int f = adj[v][i]; if (dead[f]) continue; for (int k = 0; k < 3; ++k) if (mark[F[f][k]] == tick) { ++common; mark[F[f][k]] = 0; } }
    if (kind[u] && kind[v] && faces != 1) return 1;         /* (two rims pinched) */
    return common != faces;
}
/* v (n,3), f (m,3), kind (n), per-face weight; stops at `want` faces counted twice and `points` of the whole. Returns faces; writes back in place */
int fold(double *v, int n, int *f, int m, const int *kin, const double *weight, int tris, int points, int *outv) {
    nv = n; nf = m; V = (void *)v; F = (void *)f; q = calloc(n, sizeof(Q)); stamp = calloc(n, sizeof(int)); kind = malloc(n*sizeof(int)); memcpy(kind, kin, n*sizeof(int)); dead = calloc(m, 1);
    adj = calloc(n, sizeof(int*)); na = calloc(n, sizeof(int)); ca = calloc(n, sizeof(int)); nh = 0;
    for (int i = 0; i < m; ++i) { double x[3], y[3], c[3]; for (int j = 0; j < 3; ++j) { x[j] = V[F[i][1]][j]-V[F[i][0]][j]; y[j] = V[F[i][2]][j]-V[F[i][0]][j]; }
        c[0] = x[1]*y[2]-x[2]*y[1]; c[1] = x[2]*y[0]-x[0]*y[2]; c[2] = x[0]*y[1]-x[1]*y[0]; double l = sqrt(c[0]*c[0]+c[1]*c[1]+c[2]*c[2]);
        for (int k = 0; k < 3; ++k) link_(F[i][k], i);
        if (l > 1e-15) { for (int j = 0; j < 3; ++j) c[j] /= l; double d = -(c[0]*V[F[i][0]][0]+c[1]*V[F[i][0]][1]+c[2]*V[F[i][0]][2]); for (int k = 0; k < 3; ++k) qplane(&q[F[i][k]], c[0], c[1], c[2], d, l * weight[i]); } }
    int alive = m, pts = 0, mids = 0; for (int i = 0; i < n; ++i) if (na[i]) { ++pts; mids += kind[i]; }
    for (int i = 0; i < m; ++i) for (int k = 0; k < 3; ++k) { int a = F[i][k], b = F[i][(k+1)%3]; if (a < b || (kind[a] && kind[b])) edge(a, b); }
    while (nh && (2 * alive > tris || 2 * pts - mids > points)) {
        E e = pop(); int u = e.u, w = e.v; if (stamp[u] != e.su || stamp[w] != e.sv || stamp[u] < 0 || stamp[w] < 0) continue;
        if (bad_link(u, w) || turns(u, w, e.p) || turns(w, u, e.p)) continue;
        for (int i = 0; i < 3; ++i) V[u][i] = e.p[i]; for (int i = 0; i < 10; ++i) q[u].a[i] += q[w].a[i];
        for (int i = 0; i < na[w]; ++i) { int t = adj[w][i]; if (dead[t]) continue; int *g = F[t]; if (g[0]==u||g[1]==u||g[2]==u) { dead[t] = 1; --alive; continue; } for (int k = 0; k < 3; ++k) if (g[k] == w) g[k] = u; link_(u, t); }
        --pts; if (kind[u] && kind[w]) --mids; kind[u] |= kind[w]; stamp[w] = -1; ++stamp[u];
        int o = 0; for (int i = 0; i < na[u]; ++i) if (!dead[adj[u][i]]) adj[u][o++] = adj[u][i]; na[u] = o;
        for (int i = 0; i < na[u]; ++i) { int *g = F[adj[u][i]]; for (int k = 0; k < 3; ++k) if (g[k] != u) edge(u, g[k]); }
    }
    int o = 0; for (int i = 0; i < m; ++i) if (!dead[i]) { memmove(F[o], F[i], 3*sizeof(int)); ++o; }
    memcpy(outv, kind, n*sizeof(int)); for (int i = 0; i < n; ++i) free(adj[i]); free(adj); free(na); free(ca); free(q); free(stamp); free(kind); free(dead); return o;
}


/* ---- pictures ---- */
/* triangles (n,3,3: x, y in pixels, z the nearer the bigger) -> nearest triangle, its depth, its two barycentrics */
void zbuf(const float *t, int n, int w, int h, int *id, float *z, float *b1, float *b2) {
    for (int i = 0; i < w * h; ++i) { id[i] = -1; z[i] = -1e30f; }
    for (int i = 0; i < n; ++i, t += 9) {
        float x0 = t[0], y0 = t[1], x1 = t[3], y1 = t[4], x2 = t[6], y2 = t[7], a = (x1-x0)*(y2-y0)-(x2-x0)*(y1-y0);
        if (fabsf(a) < 1e-9f) continue;
        int xa = (int)fmaxf(0, floorf(fminf(x0, fminf(x1, x2)))), xb = (int)fminf(w - 1, ceilf(fmaxf(x0, fmaxf(x1, x2))));
        int ya = (int)fmaxf(0, floorf(fminf(y0, fminf(y1, y2)))), yb = (int)fminf(h - 1, ceilf(fmaxf(y0, fmaxf(y1, y2))));
        for (int y = ya; y <= yb; ++y) for (int x = xa; x <= xb; ++x) {
            float px = x + .5f, py = y + .5f, u = ((px-x0)*(y2-y0)-(x2-x0)*(py-y0))/a, v = ((x1-x0)*(py-y0)-(px-x0)*(y1-y0))/a;
            if (u < -1e-4f || v < -1e-4f || u + v > 1.0001f) continue;
            float d = t[2] + u*(t[5]-t[2]) + v*(t[8]-t[2]); int k = y*w+x;
            if (d > z[k]) { z[k] = d; id[k] = i; b1[k] = u; b2[k] = v; }
        }
    }
}

/* the surface's cells: every triangle stepped finely */
void voxels(const float *t, int n, int nx, int ny, int nz, unsigned char *g) {
    for (int i = 0; i < n; ++i, t += 9) {
        float e1 = 0, e2 = 0; for (int k = 0; k < 3; ++k) { float a = t[3+k]-t[k], b = t[6+k]-t[k]; e1 += a*a; e2 += b*b; }
        int m = (int)(2.2f * sqrtf(fmaxf(e1, e2))) + 2;
        for (int a = 0; a <= m; ++a) for (int b = 0; b <= m - a; ++b) {
            float u = (float)a / m, v = (float)b / m; int c[3];
            for (int k = 0; k < 3; ++k) c[k] = (int)floorf(t[k] + u*(t[3+k]-t[k]) + v*(t[6+k]-t[k]));
            if (c[0] >= 0 && c[1] >= 0 && c[2] >= 0 && c[0] < nx && c[1] < ny && c[2] < nz) g[(c[0]*ny + c[1])*nz + c[2]] = 1;
        }
    }
}
