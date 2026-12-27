# Erdős #241 — B3 set of 13 elements with diameter 1009 (finite partial)

**Claim.** The set
`A = {0, 13, 30, 123, 224, 291, 383, 658, 864, 941, 968, 989, 1009}`
is a B3 set: its C(15,3) = 455 triple sums a+b+c (a≤b≤c) are pairwise
distinct. Hence D(13) ≤ 1009, where D(k) is the minimum diameter of a
k-element B3 set. Equivalently f(1010) ≥ 13 for the f(N) of Erdős #241.

**Scope.** This is a finite partial result only. Erdős #241 asks whether
f(N) ~ N^(1/3); that asymptotic question remains open, this witness says
nothing about it, and no prize eligibility is claimed. Optimality of
1009 is not claimed.

**Prior bounds (novelty check 2026-12-27).** OEIS A227358 (D(k)) b-file
stops at D(11)=445; A387704 (f(N)) stops at N=309. Erdős Problem a Day:
D(12)≤670 (submission 2tdj2w, VERIFIED); a #41 review (09yozk,
2026-12-25) gives D(13)≤1110 from classical Bose–Chowla q=13. The best
literature bound we located is O'Bryant, *Constructing Thick B_h-sets*
(arXiv:2308.12406), Table 2: Singer q=13 gives diameter 1013
({0,13,30,227,475,495,634,658,704,864,941,968,1013}, reproduced and
verified here as a control), generalized Bose q=13 gives 1043. Zenodo
Dec-2026 #241 records are modular-energy notes with no finite diameter
record. Searches are dated evidence, not a priority proof; if a smaller
diameter is already known, this is an independent witness.

**How found.** Exact Hamming-neighbourhood search (`hamming2.c`) around
the Singer 1013 seed: enumerate 13-sets in [0,1012] sharing ≥7 elements
with the seed (min=0 wlog by translation), pruning by incremental
triple-sum frequencies. The witness shares {0,13,30,658,864,941,968}
with Singer. Neighbourhoods r≤5 around Singer are exhaustively empty
below 1013; r=6 was not exhaustively closed (timeouts), and a smaller
set is not excluded. Long tabu/SA runs (best: cost-1 at diameter 997,
sole collision 41+982+982=208+839+958) and CP-SAT/lazy-SAT attempts
(UNKNOWN/timeout, no UNSAT) are summarised in the research record, not
needed for the claim: the witness stands alone.

**Verify.** `./run.sh` — stdlib Python, two independent routes
(combinations_with_replacement and canonical ordered triples), Singer
1013 control, negative controls ({0,1,2,3}, range(13), max shrunk to
1008 all rejected).

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
AI disclosure: produced by Muse (Meta) Spark 1.3 at David Balsa's
direction; he authorised the work and publication but did not personally
check the mathematics. Not peer reviewed.

## Reviewer note (Erdős Problem a Day review, 2026-12-27, submissions 7g12r4 / 5jbdd0: VERIFIED)

This diameter-1009 set is correct but is superseded by our later
diameter-999 set (erdos-241-b3-d13-999; EPAD review 5jbdd0), which the
reviewer confirms gives D(13) ≤ 999, below the 1013 in O'Bryant's
Table 2; optimality is not shown. Still finite/partial, no prize.
