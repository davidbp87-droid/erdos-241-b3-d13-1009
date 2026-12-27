# Submission — Erdős #241 (finite partial, $100 problem)

Claim: D(13) ≤ 1009. Witness
A = {0, 13, 30, 123, 224, 291, 383, 658, 864, 941, 968, 989, 1009},
all 455 triple sums a+b+c (a≤b≤c) distinct; equivalently f(1010) ≥ 13.

Repository: https://github.com/davidbp87-droid/erdos-241-b3-d13-1009

This improves the best bound we located, D(13) ≤ 1013 (O'Bryant,
arXiv:2308.12406, Table 2, Singer q=13; OEIS A227358 stops at D(11)=445;
EPAD #41 review 09yozk gives 1110 via Bose–Chowla; Zenodo Dec-2026 #241
records have no finite diameter record; novelty search 2026-12-27,
dated evidence not priority proof). Found by exact Hamming-neighbourhood
search around the Singer seed (shares 7 elements); r≤5 neighbourhoods
exhaustively empty below 1013, r=6 not exhaustively closed, optimality
not claimed. Finite partial only: f(N) ~ N^(1/3) remains open, no prize
eligibility claimed.

Verify: ./run.sh (stdlib, two routes, negative controls).

Signed: David Balsa <davidbp87@gmail.com>
Consent to publish: yes.
AI disclosure: Muse (Meta) Spark 1.3 produced the search, code and text
at David Balsa's direction; he authorised submission and publication but
did not personally check the mathematics. Not peer reviewed.
