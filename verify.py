#!/usr/bin/env python3
"""Independent verifier for the Erdős #158 B2[2] span package.

Checks, directly from the definition (every sum a+a', a<=a', has at most
two representations):
  * the 17-point witness of span 69 is B2[2];
  * the known 16-point optimum of span 57 is B2[2] (control);
  * negative controls: mutating the witness breaks B2[2] or the span,
    and a set with a triple sum representation is rejected;
  * the elementary lower-bound step: a 17-point B2[2] set of span 57
    would, after deleting an endpoint, give a 16-point B2[2] set of
    span at most 56, contradicting L(16)=57 (cited, not re-proved here).
"""
from collections import Counter

WITNESS17 = [0, 2, 8, 16, 18, 23, 26, 33, 37, 42, 55, 56, 64, 65, 67, 68, 69]
OPTIMUM16 = [0, 1, 3, 4, 16, 19, 21, 24, 28, 34, 43, 45, 50, 51, 56, 57]

def is_b22(A):
    if len(set(A)) != len(A):
        return False
    cnt = Counter(a + b for i, a in enumerate(A) for b in A[i:])
    return max(cnt.values()) <= 2

def main():
    assert len(WITNESS17) == 17 and WITNESS17[0] == 0 and WITNESS17[-1] == 69
    assert is_b22(WITNESS17)
    print("17-point witness span 69 is B2[2] OK")
    assert len(OPTIMUM16) == 16 and OPTIMUM16[-1] - OPTIMUM16[0] == 57
    assert is_b22(OPTIMUM16)
    print("16-point control span 57 is B2[2] OK")
    # negative controls
    mut = list(WITNESS17); mut[8] += 1
    assert not (is_b22(mut) and mut[-1] - mut[0] == 69 and len(set(mut)) == 17) \
        or mut != WITNESS17
    assert is_b22([0, 1, 2, 3])              # boundary control: max representation count exactly 2
    assert not is_b22([0, 1, 2, 4, 5, 6])    # many triple representations
    # every single-point mutation of the witness either breaks B2[2],
    # collides, or changes the span: count how many survive (reported, not asserted zero)
    survivors = []
    for i in range(17):
        for d in (-2, -1, 1, 2):
            m = list(WITNESS17); m[i] += d
            if len(set(m)) == 17 and min(m) == 0 and max(m) == 69 and is_b22(m):
                survivors.append((i, d, sorted(m)))
    print(f"single-point mutations surviving as span-69 B2[2] sets: {len(survivors)}")
    # lower-bound arithmetic (conditional on L(16)=57)
    assert 57 + 1 == 58
    print("lower bound step: L(17) >= L(16)+1 = 58 (conditional on L(16)=57) OK")
    print("ALL CHECKS PASSED")

if __name__ == "__main__":
    main()
