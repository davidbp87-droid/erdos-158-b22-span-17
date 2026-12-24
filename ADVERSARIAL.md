# Adversarial verification — Erdős #158 package

Date: 24 Dec 2026. Note on independence: this package was produced by a
single AI agent (Muse Spark 1.3) at depth 2/2, so no independent
subagent reviewer was available. The checks below are an independent
verifier, exact-search controls and negative controls, not a human
review. No human mathematician has reviewed this package.

## Independent verifier (`verify.py`)
Written directly from the definition, sharing no code with the annealer
or the DFS: pair-sum representation counts via `Counter`. It confirms
the span-69 witness and the span-57 16-point control are $B_2[2]$.

## Negative controls
- Sets with a sum having $\ge3$ representations are rejected.
- All single-point mutations of the witness by $\pm1,\pm2$ are
  enumerated and the number surviving as span-69 $B_2[2]$ sets is
  reported in the run log (the verifier does not assume it is zero).

## Exact-search controls (`dfs.c`)
$(13,35)$ UNSAT, $(13,36)$ SAT, $(14,43)$ SAT are rerun by `run.sh`.
Soundness notes: reflection symmetry $a_1<D/2$ is valid for $k\ge4$
(if $a_1\ge D/2$ then reflecting $x\mapsto D-x$ gives a solution with
second element $<D/2$, since $a_1<a_{k-2}$); the span pruning uses the
cited $L_{2,2}$ table for the remaining size, so these are consistency
controls conditional on that table, not an independent table proof.
$(16,56)$ was not decided here (120 s timeout in an earlier run), and
no unsatisfiability at span $\le68$ for $k=17$ is claimed: CP-SAT and
annealing near-misses (one excess representation at spans 65–68) are
search evidence only.

## Clean-copy test
Fresh copy of the package, `./run.sh` from scratch (rebuilds `dfs` and
`anneal`, reruns verifier and DFS controls): exit 0,
`ALL CHECKS PASSED`. Log in `run.log` / `clean-copy.log`.

## What was NOT checked
- $L_{2,2}(16)=57$ (zp4hsg) was not re-proved; the lower bound
  $L_{2,2}(17)\ge58$ is conditional on it. The upper bound 69 is
  unconditional (explicit witness).
- Novelty searches (OEIS, Zenodo/DataCite, arXiv Dec 2026,
  erdosproblemaday) are web searches as of 24 Dec 2026.
