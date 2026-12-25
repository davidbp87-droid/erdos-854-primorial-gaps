/* Independent verifier for Erdős #854 witnesses.
 * Reads witnesses.txt lines:  k gap p1:r1 p2:r2 ...
 * Checks, directly from residues (no CRT, no big integers):
 *  - exactly k-1 odd primes, in increasing order;
 *  - endpoint residues: r != 0 and r+gap != 0 (mod p) for every p;
 *  - every even interior offset i (2..gap-2) is covered: (r+i)%p==0 for some p.
 * Odd interior offsets give even integers x+i (x is odd by the CRT
 * construction checked in verify.py), hence share the factor 2.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    const char *path = argc > 1 ? argv[1] : "witnesses.txt";
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); return 1; }
    char line[8192];
    int total = 0;
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '\n' || line[0] == '#') continue;
        char *save = NULL;
        char *tok = strtok_r(line, " \t\n", &save);
        if (!tok) continue;
        int k = atoi(tok);
        tok = strtok_r(NULL, " \t\n", &save);
        int gap = atoi(tok);
        int primes[128], res[128], np = 0;
        while ((tok = strtok_r(NULL, " \t\n", &save)) != NULL) {
            int p, r;
            if (sscanf(tok, "%d:%d", &p, &r) != 2) {
                fprintf(stderr, "bad token %s\n", tok); return 1;
            }
            primes[np] = p; res[np] = r; np++;
        }
        if (np != k - 1) {
            fprintf(stderr, "k=%d gap=%d: %d primes, expected %d\n", k, gap, np, k - 1);
            return 1;
        }
        for (int i = 0; i < np; i++) {
            if (i && primes[i] <= primes[i - 1]) {
                fprintf(stderr, "primes not increasing\n"); return 1;
            }
            if (res[i] % primes[i] == 0 || (res[i] + gap) % primes[i] == 0) {
                fprintf(stderr, "k=%d gap=%d: endpoint divisible by %d\n", k, gap, primes[i]);
                return 1;
            }
        }
        for (int off = 2; off <= gap - 2; off += 2) {
            int covered = 0;
            for (int i = 0; i < np; i++)
                if ((res[i] + off) % primes[i] == 0) { covered = 1; break; }
            if (!covered) {
                fprintf(stderr, "k=%d gap=%d: offset %d uncovered\n", k, gap, off);
                return 1;
            }
        }
        printf("OK k=%d gap=%d primes=%d maxprime=%d\n", k, gap, np, primes[np - 1]);
        total++;
    }
    fclose(f);
    printf("ALL %d WITNESSES VERIFIED (residue check)\n", total);
    return total > 0 ? 0 : 1;
}
