# Erdős Problem #158 — the minimum span $L_{2,2}(17)$ of a 17-point $B_2[2]$ set

**Problem.** A set $A$ is $B_2[2]$ if every integer has at most two
representations $a+a'=n$ with $a\le a'$, $a,a'\in A$. Erdős Problem #158
asks: if $A$ is infinite and $B_2[2]$, must
$\liminf |A\cap[1,N]|/\sqrt N=0$? This is open, with no prize known. This
package is a finite partial result only, about the finite extremal
quantity $L_{2,2}(k)$, the minimum span (max − min) of a $k$-point
$B_2[2]$ set. It does not solve #158.

## Result

$$58\le L_{2,2}(17)\le 66\quad\text{(upper end updated, see below).}$$

- **Upper bound (unconditional).** The explicit set
  $$\{0,2,8,16,18,23,26,33,37,42,55,56,64,65,67,68,69\}$$
  is $B_2[2]$ (checked directly from the definition in `verify.py`), so
  $L_{2,2}(17)\le69$. **Correction (25 Dec 2026, reviewer):** span-66
  witnesses have since been submitted (after this package), so 69 is
  **no longer the best known** upper bound; the current interval is
  $58\le L_{2,2}(17)\le66$ (lower end conditional as below). The
  span-69 witness remains valid. It was found by simulated annealing (`anneal.c`);
  annealing also found span-71, 72, 73, 74 witnesses en route, and
  near-misses with exactly one excess representation at spans 65–68, but
  no span $\le68$ witness and no unsatisfiability proof at any span
  $\le68$ is claimed.
- **Lower bound (conditional).** If a 17-point $B_2[2]$ set had span
  $\le57$, deleting an endpoint would give a 16-point $B_2[2]$ set of
  span $\le56$. The December 2026 erdosproblemaday submission zp4hsg
  (PARTIAL) certifies $L_{2,2}(16)=57$ (and the table
  $L_{2,2}(1..16)=(0,1,2,3,5,7,10,13,17,21,26,30,36,43,50,57)$), so
  conditional on that value, $L_{2,2}(17)\ge58$.

## Reproduction controls

`dfs.c` is an exact backtracking search (increasing sets, $a_0=0$,
$a_{k-1}=D$, reflection symmetry $a_1<D/2$ for $k\ge4$, pair-sum counts
$\le2$, and the span pruning $D-x\ge L_{2,2}(\text{remaining})$ using the
cited table for the remaining size). It reproduces, for example:
$(k,D)=(13,35)$ unsatisfiable (2,667,253 nodes), $(13,36)$ satisfiable
with $\{0,1,2,3,8,10,20,21,24,25,29,33,36\}$, and $(14,43)$
satisfiable. Earlier runs in this project also reproduced
$(14,42)$ and $(15,49)$ unsatisfiable and witnesses at $(15,50)$ and
$(16,57)$; $(16,56)$ did not finish within 120 s, so $L_{2,2}(16)=57$
is **not** independently re-proved here — it is cited from zp4hsg.
Because the pruning uses the cited table, the DFS controls are a
consistency reproduction, not an independent proof of the whole table.

## Novelty check (24 Dec 2026)

- erdosproblemaday zp4hsg (PARTIAL, Dec 2026): exact
  $L_{2,2}(k)$ for $k\le16$ as above, 80 canonical optimal sets,
  uniqueness at $k=13$ and $k=16$; no $k=17$ value or witness.
- Greedy $B_2[2]$ sequence on Zenodo 18452185 (Feb 2026) reaches
  $a_{2000}=7445662$; it is a different (greedy) object and gives no
  $L_{2,2}(17)$ bound.
- OEIS searches found no sequence entry for $L_{2,2}(k)$ itself.
- Searches of Zenodo/DataCite and arXiv/claims of Dec 2026 found no
  $L_{2,2}(17)$ value, witness, or interval, as of the search date.
  **Update (25 Dec 2026):** span-66 submissions after ours supersede
  the span-69 bound, so no "best known" claim for 69 stands.

## Verification

- `verify.py` — independent check from the definition: witness and
  16-point control are $B_2[2]$, negative controls (mutated/triple-sum
  sets rejected; single-point mutations of the witness enumerated),
  lower-bound arithmetic.
- `anneal.c` — the search that found the witness
  (`./anneal 58 72 200000 60` reproduces the span scan; seeds are fixed).
- `dfs.c` — exact controls described above.
- `./run.sh` builds and runs the verifier and the light DFS controls.
  Clean-copy test in `ADVERSARIAL.md`.

## Caveats

- The interval is wide: with the later span-66 submissions the true
  $L_{2,2}(17)$ could be anywhere in $[58,66]$. No exact value is claimed.
- The lower bound 58 depends on the cited $L_{2,2}(16)=57$.
- No complete solution of #158 and no prize is claimed.
