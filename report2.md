##  Reconstruction

### Floyd (1964) 

 procedure TREESORT3(M, n)            ▷ sorts the array M[1:n] in place
    value n; array M; integer n

    procedure exchange(x, y)         ▷ no value: parameters are passed by name
        real x, y
        begin real t;  t := x;  x := y;  y := t  end

    procedure siftup(i, n)           ▷ "M[i] is moved upward in the subtree of M[1:n] of which it is the root
        value i, n; integer i, n
        begin real copy; integer j
            copy := M[i]
    loop:   j := 2 × i
            if j ≤ n then
                begin
                    if j < n then begin if M[j+1] > M[j] then j := j + 1 end;
                    if M[j] > copy then begin M[i] := M[j]; i := j; go to loop end
                end;
            M[i] := copy
        end

    integer i
    for i := n ÷ 2 step −1 until 2 do siftup(i, n);
    for i := n step −1 until 2 do
        begin
            siftup(1, i);            ▷ paper: "M[j÷2] ≥ M[j] for 1 < j ≤ i"
            exchange(M[1], M[i])     ▷ paper: "M[i:n] is fully sorted"
        end
end TREESORT3

### Williams (1964)

 procedure SWOPHEAP(A, n, in, out)      ▷ adds in, extracts the least into out; heap keeps size n
    value in, n; integer n; real in, out; real array A      ▷ out is NOT value: called by name
    begin integer i, j; real temp, temp1
        if in ≤ A[1] then out := in else
        begin
            i := 1;
            A[n+1] := in;              ▷ paper: "only necessary in case j=n at some stage, or n=0"
            out := A[1];
    scan:   j := i + i;
            if j ≤ n then
            begin
                temp := A[j];
                temp1 := A[j+1];
                if temp1 < temp then begin temp := temp1; j := j + 1 end;
                if temp < in then begin A[i] := temp; i := j; go to scan end
            end;
            A[i] := in
        end
    end SWOPHEAP
 procedure INHEAP(A, n, in)             ▷ paper: "adds the element in to the heap and adjusts n accordingly"
    value in; integer n; real in; real array A              ▷ n is NOT value: the caller's variable changes
    ▷ paper: "The cycle labeled scan may be repeated log2 n times, but on average is repeated twice only"
    begin integer i, j
        i := n := n + 1;
 scan:   if i > 1 then
        begin
            j := i ÷ 2;
            if in < A[j] then begin A[i] := A[j]; i := j; go to scan end
        end;
        A[i] := in
    end INHEAP

 procedure OUTHEAP(A, n, out)           ▷ out := least element; heap shrinks to A[1:n−1]
    integer n; real out; real array A                       ▷ n and out by name
    begin
        SWOPHEAP(A, n − 1, A[n], out); ▷ the last element becomes in
        n := n − 1
    end OUTHEAP

 procedure SETHEAP(A, n)                ▷ arranges A[1:n] as a heap
    value n; integer n; real array A
    begin integer j
        j := 1;
 L:      INHEAP(A, j, A[j+1]);          ▷ INHEAP increments j (call by name): no visible j := j + 1
        if j < n then go to L
    end SETHEAP


### Our reconstruction 
 
 Algorithm 1  HEAPSORT(A, n)                        ▷ shared by both variants
 1: BUILD-MAX-HEAP(A, n)                            ▷ Floyd; BUILD-MAX-HEAP-INSERT(A, n) for the Williams-style variant
 2: for end ← n−1 downto 1 do
 3:     swap A[0] ↔ A[end]                          ▷ move the current maximum to its final place
 4:     SIFT-DOWN(A, 0, end)                        ▷ heap is now A[0..end−1], size = end
 5: end for

 Algorithm 2  SIFT-DOWN(A, i, size)                 ▷ restore the heap below node i (a.k.a. MAX-HEAPIFY)
 1: while 2i+1 < size do
 2:     c ← 2i+1
 3:     if c+1 < size and A[c+1] > A[c] then
 4:         c ← c+1
 5:     end if
 6:     if A[i] ≥ A[c] then
 7:         return
 8:     end if
 9:     swap A[i] ↔ A[c];  i ← c
 10: end while

 Algorithm 3  BUILD-MAX-HEAP(A, n)                  ▷ Floyd's bottom-up build
 1: for i ← ⌊n/2⌋−1 downto 0 do
 2:     SIFT-DOWN(A, i, n)
 3: end for
 
 Algorithm 4  BUILD-MAX-HEAP-INSERT(A, n) and SIFT-UP(A, i)   ▷ Williams-style insertion build
 1: procedure BUILD-MAX-HEAP-INSERT(A, n)
 2:     for i ← 1 to n−1 do
 3:         SIFT-UP(A, i)
 4:     end for
 5: end procedure
 6: procedure SIFT-UP(A, i)
 7:     while i > 0 do
 8:         p ← ⌊(i−1)/2⌋
 9:         if A[p] < A[i] then
 10:            swap A[p] ↔ A[i];  i ← p
 11:        else
 12:            return
 13:        end if
 14:    end while
 15: end procedure


 ### Where each part comes from

| Our step | Floyd 1964 | Williams 1964 |
|---|---|---|
| SIFT-DOWN (Alg. 2) | `siftup(i, n)`, hole `copy`, larger child | the `scan` loop of SWOPHEAP, hole `in`, smaller child (min-heap) |
| SIFT-UP (Alg. 4, lines 6–15) | none | the `scan` loop of INHEAP, hole `in` |
| BUILD-MAX-HEAP (Alg. 3) | first `for` loop plus the first `siftup(1, n)` | none |
| BUILD-MAX-HEAP-INSERT (Alg. 4, lines 1–5) | none | SETHEAP (repeated INHEAP) |
| Sort loop (Alg. 1, lines 2–5) | second `for` loop, `siftup(1, i)` then `exchange` | OUTHEAP (repeated extraction of the least element) |

Both directions of sifting are therefore already in Williams' paper: top-down in SWOPHEAP and bottom-up in INHEAP. In Williams' own words, SWOPHEAP is "essentially the same as the tournament sort described by K. E. Iverson", "a top to bottom method", while INHEAP "resembles TREESORT in being a bottom to top method", so that HEAPSORT "can thus be considered as a marriage of these two methods". Floyd's contribution is to build the heap with the top-down sift alone, applying it to every internal node from the last one back to the root, and to do the whole sort in place.

## Ambiguities and differences 

Each point is labelled with its type: A = ambiguity or open point in the paper, D = difference introduced by us, M = something the paper does not contain that we added.


### Floyd (Algorithm 245, p. 701) 


F1. Name and direction of siftup (D)

Paper: comment "M[i] is moved upward in the subtree of M[1:n] of which it is the root". The saved element actually travels away from the root, while the larger children move up into the vacated place.
Why it matters: modern texts call this operation sift-down / max-heapify, so "up" is reversed.
Our treatment :kept in the transcription above. The C++ function is called sift_down, with a comment explaining the name.    

F2. Test of the children (A)

Paper: nested ifs: if j < n then begin if M[j+1] > M[j] then j := j+1 end.
Why it matters: the ALGOL 60 report does not guarantee short-circuit evaluation of ∧; the nested form guarantees that M[n+1] is never read.
Our treatment:The transcription above keeps the nested form  . In C++, && is guaranteed to short-circuit; the code still nests the test, so that a comparison is counted only when it is performed.

F3. exchange (A)

Paper: a procedure with no value part, so the actual array cells are swapped (call by name).
Why it matters: it is a procedure, not a primitive.
Our treatment: defined in transcription above.C++ uses std::swap; each call counts as one element_swap.

F4. Parameter passing (A)

Paper: value n for TREESORT3; value i, n for siftup.
Why it matters: i := j inside siftup changes only a local copy, so the caller's loop variable is unaffected. siftup's n hides the outer n, which lets the second loop call siftup(1, i) with a smaller size.
Our treatment: C++ passes the index and the size by value.
F5. Loop bounds (D)

Paper: n÷2 step −1 until 2, then n step −1 until 2. The first loop stops at 2; the root is repaired by siftup(1, i) at i = n, just before the first exchange.
Why it matters: a modern build-heap repairs the root inside the build, so reading the paper as "build, then sort" misses this interleaving.
Our treatment: Algorithm 1 repairs the root inside BUILD-MAX-HEAP. A literal run of the transcription above  ,4000 random inputs gives the same output and the same number of comparisons as Algorithm 1.

F6. The variable copy (D)

Paper: copy saves M[i]; larger children move up one at a time; copy is written once at the end.
Why it matters: "hole" is the modern name. A swap per level writes more often but compares identically.
Our treatment: the C++ uses one swap per level ( see Implementation ).

F7. Strict comparisons (A)

Paper: M[j+1] > M[j] and M[j] > copy.
Why it matters: on ties the left child is chosen, and a child equal to copy stops the descent. Equal keys can still be reordered: the sort is not stable.
Our treatment: the same rule in C++: > for the child, stop when A[i] >= A[c].

F8. go to loop (D)

Paper: the inner loop is a label and a jump.
Why it matters: a while loop is easier to read but is not the original form.
Our treatment: The transcription keeps go to; the while loop is ours.

F9. Element type (D)

Paper: copy, t and the parameters of exchange are real.
Why it matters: SortBuffer holds int. The algorithm only compares, so the analysis is unchanged.
Our treatment: imposed by the project interface.

F10. Indexing (D)

Paper: M[1:n]; children 2×i and 2×i+1; "M[j÷2] the father of M[j] for 1 < j ≤ n".
Why it matters: SortBuffer is  0-indexed, with children $`2i+1`$ and $`2i+2`$ and parent $`\lfloor (i-1)/2 \rfloor`$. .
Our treatment: mapping i₀ = i₁ − 1. The build loop runs from ⌊n/2⌋ − 1 down to 0.

F11. Small n (A)

Paper: no special case; for n = 0 and n = 1 both for loops are empty.
Why it matters: n = 0 and n = 1 must not touch memory.
Our treatment: C++ returns immediately when n < 2; tested.

F12. Relation to earlier work (A)

Paper: TREESORT 3 is "a major revision of TREESORT" (Alg. 113, 1962), suggested by HEAPSORT (Williams, Alg. 232), "from which it differs in being an in-place sort"; it is "shorter and probably faster, requiring fewer comparisons and only one division".
Why it matters: the paper does not say which ideas come from Williams and which are new.
Our treatment: discussed in the History section. We do not attribute in-place sorting to Williams (see W15).

F13. "Only one division" (D)

Paper: the only division in the code is n ÷ 2; j := 2 × i is a multiplication.
Why it matters: Williams' INHEAP divides (i ÷ 2) at every level.
Our treatment: our sift_down uses no division (2i+1); our sift_up computes (i−1)/2 at every level.

F14. Stated worst case (A)

Paper: for n = 2^p − 1: "no more than 2 × (2^p − 2) × (p − 1)", "approximately 2 × n × (log₂ n − 1)" comparisons, "and half as many exchanges". No proof is given.
Why it matters: this is the claim our analysis can test.
Our treatment:
Our bounds give exactly the paper's number: for n = 2^p − 1, 

2(n−ν(n))+2F(n−1)=2(2^p −2)(p−1) (algebra, also checked for p ≤ 10).
"Exchanges" must mean the moves M[i] := M[j] inside siftup, not calls of exchange. Their worst case is (2^p − 2)(p − 1), exactly half, reached for n = 3 and n = 7 (exhaustive search).
The comparison bound is not tight: the exhaustive worst case is 3 for n = 3 (bound 4) and 22 for n = 7 (bound 24).

F15. Invariants in comments (A)

Paper: after siftup(1, i): "M[j÷2] ≥ M[j] for 1 < j ≤ i". After the exchange: "M[i:n] is fully sorted".
Why it matters: these are the heap invariant and the sorted-suffix invariant of our HEAPSORT proof (Section 3). The paper states them without proof. A formal proof of TREESORT 3 was published later by R. L. London (Comm. ACM 13(6):371–373, 1970).
Our treatment: cited in the Correctness section.

F16. Cost counters (M)

Paper: no counters; only the bound in F14.
Why it matters: needed for the experiments.
Our treatment: one comparison per key comparison, one element_swap per swap.






### Williams (Algorithm 232, pp. 347–348) 
 
W1. Heap orientation (D)

Paper: "A[1] is always the least element of the heap"; INHEAP moves a parent down only if in < A[j], so the heap is a min-heap.
Why it matters: Floyd and our code use a max-heap; every comparison is mirrored.
Our treatment: C++ builds a max-heap (A[0] greatest), so that root-to-end swaps give ascending output, as the common interface and the std::sort oracle expect. With mirrored comparisons, a literal run of SETHEAP builds the same heap with the same number of comparisons as our build_williams (checked on 4,000 inputs).

W2. Name and direction of INHEAP (D)

Paper: the new element starts at the bottom (i := n + 1) and moves towards A[1] while parents move down into the vacated place.
Why it matters: unlike Floyd's siftup (F1), Williams' direction agrees with the modern name sift-up.
Our treatment: the C++ function is sift_up.

W3. How in is passed (A)

Paper: INHEAP declares value in. SETHEAP calls INHEAP(A, j, A[j+1]), and the first move A[i] := A[j] (with i = j+1) overwrites the cell A[j+1].
Why it matters: because of value in, in is evaluated once at the call, so overwriting A[j+1] does not affect it. Under call by name the insertion would be wrong.
Our treatment: resolved by the paper's value declaration. C++ has no separate in: sift_up swaps the element stored at A[i].

W4. The variable in and the hole i (D)

Paper: in is held aside, parents move down one at a time (A[i] := A[j]), and in is written once at the end.
Why it matters: this is the same "hole" technique as Floyd's copy (F6).
Our treatment: C++ uses one swap per level .


W5. Parent index (D)

Paper: j := i ÷ 2 at every level of every insertion.
Why it matters: this is the division Floyd avoids ("only one division", F13).
Our treatment: C++ uses (i − 1) / 2.

W6. Meaning of n in INHEAP (A)

Paper: INHEAP "is given … elements A[1] to A[n] forming a heap and n ≥ 0", "adds the element in to the heap and adjusts n accordingly".
Why it matters: n is the size before insertion; the new element goes to position n + 1, which must already exist.
Our treatment: in build_williams, i (0-based) is the slot being inserted and the heap is A[0..i−1].

W7. SETHEAP loop (D)

Paper: j := 1; L: INHEAP(A, j, A[j+1]); if j < n then go to L: a loop with the test after the body. INHEAP increments j through call by name.
Why it matters: the loop has no visible counter, and its body always runs at least once.
Our treatment: C++ uses a for loop with the test first: i = 1 … n−1, calling sift_up(A, i).
W8. Strict comparison (A)

Paper: if in < A[j].
Why it matters: on equal keys the new element stops below its equal parent. The paper does not discuss duplicates.
Our treatment: the same rule in C++: stop when A[parent] >= A[i].

W9. go to scan (D)

Paper: both loops are a label and a jump.
Why it matters: a while loop is easier to read but is not the original form.
Our treatment: 1.2 keeps go to; the while loops are ours.

W10. Element type (D)

Paper: real in; real array A (INHEAP heading).
Why it matters: SortBuffer holds int. The algorithm only compares, so the analysis is unchanged.
Our treatment: imposed by the project interface.

W11. Small n (A)

Paper: because SETHEAP tests after the body, for n = 1 it still calls INHEAP(A, 1, A[2]), which reads and writes A[2], outside A[1:n].
Why it matters: SETHEAP is only correct for n ≥ 2 (or if the array has a spare cell).
Our treatment: C++ returns immediately when n < 2; tested for n = 0, 1, 2.

W12. Spare cell A[n+1] in SWOPHEAP (A)

Paper: A[n+1] := in, "only necessary in case j=n at some stage, or n=0". temp1 := A[j+1] is read even when j = n.
Why it matters: SWOPHEAP needs one extra array cell. Floyd instead tests j < n before reading the right child (F2).
Our treatment: we follow Floyd: the C++ tests c + 1 < size and never touches a cell outside the heap.

W13. Sort phase (M)

Paper: Algorithm 232 provides priority-queue procedures (`SWOPHEAP`, `INHEAP`, `OUTHEAP`, `SETHEAP`) but does not print a complete sorting driver loop storing outputs back into the array.
Why it matters: our `sort_williams` uses Williams' build (`SETHEAP` equivalent) followed by Floyd's in-place extraction loop, so both variants share one sort phase and the experiments isolate the build cost.
Our treatment: deliberate; stated as ours, not attributed to Williams.

W14. Output order (A)

Paper: elements leave a min-heap least-first. Storing each extracted element at the end of the array yields descending order.
Why it matters: the project interface and `std::sort` oracle expect ascending order.
Our treatment: we use a max-heap so root-to-end swaps produce ascending order.



W15. "Not in place" (A)

Paper: Floyd notes TREESORT 3 "differs in being an in-place sort" from HEAPSORT; Williams' procedures use by-name `in`/`out` parameters and `SWOPHEAP` writes a spare cell `A[n+1]`.
Why it matters: priority-queue interface with separate `out` parameter is naturally described as needing output space or an extra cell.
Our treatment: our implementation is strictly in-place (`alloc_count = 0`, `peak_aux_bytes = 0`, `buffer_moves = 0`).

W16. Cost of the build (A)

Paper: INHEAP: "The cycle labeled scan may be repeated log2 n times, but on average is repeated twice only". No proof.
Why it matters: the worst case gives an insertion build of Θ(n log n), against Θ(n) for Floyd; this is the main difference our experiments measure.
Our treatment:
- Worst case: insertion at (1-based) position `i` costs at most `⌊log₂ i⌋` comparisons, so the build costs at most $`F(n) = \sum_{i=2}^{n} \lfloor \log_2 i \rfloor = (n+1)k - 2^{k+1} + 2`$ with $`k = \lfloor \log_2 n \rfloor`$, reached exactly by ascending input (e.g. 7,987 comparisons and 7,987 swaps for `n = 1000`, also from our counters). This agrees with Williams' "log2 n times".   
Average: a literal run of SETHEAP on random permutations gives about 2.28 comparisons per insertion (n = 10^5), close to Williams' "twice". A proof that the average is bounded by a constant came later (Bollobás and Simon 1985; Hayward and McDiarmid 1991).

W17. Invariant (A)

Paper: INHEAP "is given … elements A[1] to A[n] forming a heap"; "In all cases the array A contains elements arranged as a heap on exit".
Why it matters: these are the pre- and postcondition of our SIFT-UP proof (in max-heap form). The paper gives no proof.
Our treatment: cited in the Correctness section.

W18. Cost counters (M)

Paper: no counters.
Why it matters: needed for the experiments.
Our treatment: one comparison per key comparison, one element_swap per swap, as for Floyd.


## Implementation :

## Decisions introduced by C/C++

0-based indexing. Children 2i+1, 2i+2, parent (i−1)/2. Every bound is shifted by one with respect to the papers (Floyd row 10, Williams rows 6–7).
Max-heap. Williams' heap is a min-heap; ours is a max-heap, like Floyd's (Williams row 1).

Unsigned loop bounds. std::size_t cannot go below 0.
The 0-based version of Floyd's build loop, for (std::size_t i = n/2 - 1; i >= 0; --i), would never end, because i >= 0 is always true for an unsigned type. It would also start at a huge value for n < 2, where n/2 - 1 wraps around. Our loop therefore runs i = n/2 … 1 and calls sift_down(A, i − 1, …).
''''

In the sort loop for (end = n − 1; end >= 1; --end), n − 1 would wrap around for n = 0. The early return for n < 2 prevents this.

Swap instead of a hole. One std::swap per level replaces the papers' copy / in variable. Comparisons are identical. Element assignments rise from about 1 to 3 per level .
No spare cell. Unlike SWOPHEAP (Williams row 12), we never read or write outside the heap: the right child is read only if c + 1 < size.

Structured control flow. while loops with an early return replace go to loop / go to scan.

Comparison counting. The child test is nested (if (c + 1 < size) { ++m.comparisons; if (A[c + 1] > A[c]) … }), so a comparison is counted only when it is actually performed.
Direct comparisons. Keys are compared with >, >= and < only, never by subtraction. In 1971 Redish pointed out that a test A ≥ B implemented as A − B ≥ 0 can fail through overflow (comment on London's 1970 proof of TREESORT 3); with direct int comparisons this cannot happen.

noexcept. sift_down, sift_up, build_floyd, build_williams and is_max_heap are noexcept. sort and sort_williams are not marked, but they cannot throw either, because they allocate nothing. Only the SortBuffer constructor and copy operations can throw (std::bad_alloc).

## Memory layout

The heap is implicit: the tree lives in the array, with no node structures or pointers, so the extra space is O(1). Near the root, parent and children are close together: a 64-byte cache line holds 16 ints, so the top four levels (nodes 0–14) fit in one or two lines. At deeper levels each step roughly doubles the index, so for large n a sift-down touches memory far apart. This is the usual explanation of why heapsort runs slower in practice than its comparison count suggests (see //elapsed_us compared with comparisons).

## Portability

Standard C++20 only, no platform-specific code.
Built with GCC [version: output of g++ --version] using -std=c++20 -O2 -Wall -Wextra -Werror, with zero warnings, and checked with -fsanitize=address: no errors, no leaks.
Overflow. 2i + 2 could overflow only for sizes near SIZE_MAX / 2, which no real buffer reaches.
Key range. The range of int depends on the platform, but the algorithm only compares keys, so any int value is safe.

## Current hardware
hat the papers count. Both papers count only comparisons and exchanges. They say nothing about memory hierarchy or instruction pipelines.
Constant factors already mattered in 1965. The first certification of TREESORT 3 (P. S. Abrams, 1965, on a Burroughs B5500) reports that sorts ran "significantly faster" when the body of exchange was inserted in place instead of called as a procedure. At -O2, our compiler performs this inlining automatically.
Branch prediction. Both the child-selection branch and the stop test depend on the data. On random input they are hard to predict; on sorted or all-equal input they are easy. The same number of comparisons can therefore take different times on different inputs (see Section 4).
Swap vs hole on modern CPUs. At -O2 the compiler keeps the moving value in a register, so the 3-to-1 difference in writes may matter less for time than it does in the counters. Our experiments measure this rather than assume it



##  Model, notation, and heap-shape facts

Cost model and assumptions
Input: an array A[0..n−1] of ints. n ≥ 0.
Comparison model: the algorithm accesses keys only through comparisons <, >, ≥ and moves them only through swaps. Each comparison and each swap costs O(1). This holds for int keys; for keys with expensive comparisons (strings), the comparison count is what matters.
Word-RAM: index arithmetic (2i+1, (i−1)/2) and array access cost O(1). This assumption ignores the memory hierarchy; 
We count two quantities separately for each phase: C(n) = key comparisons and S(n) = swaps (one swap = 3 element moves). Running time is Θ(C(n) + S(n) + n), because every loop iteration does at least one comparison or one swap, plus O(n) loop overhead.
lg = log₂. ν(n) = number of 1-bits in the binary representation of n.
F(m) = Σ_{k=1}^{m} ⌊lg k⌋. This sum appears everywhere below.

# Heap shape (0-indexed)
 left(i) = 2i+1, right(i) = 2i+2, parent(i) = ⌊(i−1)/2⌋.

 Max-heap property (size s): for every 1 ≤ k < s, A[parent(k)] ≥ A[k].

  Lemma 1 (depth). Node i is at depth d(i) = ⌊lg(i+1)⌋.  With 1-based numbering j = i+1, the children of j are 2j and 2j+1, so depth d contains exactly the numbers j ∈ [2^d, 2^{d+1}−1]. 
  **Proof.** Put \(j=i+1\) (1-based). Level 0 is \(\{1\}\). If level \(d-1\) is
 \([2^{d-1},2^d-1]\), its children are \([2^d,2^{d+1}-1]\), so by induction level
 \(d\) is exactly that interval and contains \(2^d\) nodes. Hence
 \[
 2^d \le j < 2^{d+1}\implies d\le \lg j < d+1,
 \]
 so \(d=\lfloor\lg j\rfloor=\lfloor\lg(i+1)\rfloor\). \(\square\)
  

 Lemma 2 (height). In a heap of size s, node i < s has height h_s(i) = ⌊lg(s/(i+1))⌋ (the length of the longest downward path). 
 **Proof.** With \(j=i+1\), the 1-based left child of \(j\) is \(2j\). By induction,
 the leftmost descendant \(k\) levels below \(i\) has 1-based index \(2^k j\), i.e.
 0-based index \(2^k(i+1)-1\). It is the smallest index among descendants at
 that level, so a level-\(k\) descendant exists iff
 \[
 2^k(i+1)-1 \le s-1 \iff 2^k \le \frac{s}{i+1}.
 \]
 The maximum such \(k\) is \(\lfloor\lg(s/(i+1))\rfloor\). In particular the tree
 height is \(\lfloor\lg s\rfloor\), and \(i\) is a leaf iff \(i\ge \lfloor s/2\rfloor\).
 \(\square\)



 Lemma 3 (counting nodes by height). The number of nodes with height ≥ h is exactly ⌊s/2^h⌋. Proof. By Lemma 2, h_s(i) ≥ h ⟺ 2^h(i+1) ≤ s ⟺ i+1 ≤ ⌊s/2^h⌋. 
 for every integer \(h\ge1\), the number of nodes of height at least \(h\) is exactly \(\lfloor s/2^h\rfloor\).

 Lemma 4 (sum of heights). Σ_{i=0}^{s−1} h_s(i) = s − ν(s). Proof. Count each node once for every h with 1 ≤ h ≤ height(node): Σ_i h_s(i) = Σ_{h≥1} #{i : h_s(i) ≥ h} = Σ_{h≥1} ⌊s/2^h⌋ = s − ν(s). The last step is Legendre's formula for the exponent of 2 in s!. (ν(0)=0,)

 Lemma 5 (closed form of \(F\)).** For \(m\ge1\) with \(L=\lfloor\lg m\rfloor\),
 \[
 F(m)=\sum_{k=1}^{m}\lfloor\lg k\rfloor=(m+1)L-2^{L+1}+2,
 \]
 and \(m\lg m-3m<F(m)\le m\lg m\), so \(F(m)=\Theta(m\log m)\).

 **Proof.** \(\lfloor\lg k\rfloor=j\) for \(k\in[2^j,2^{j+1}-1]\) (\(2^j\) values),
 so
 \[
 F(m)=\sum_{j=0}^{L-1}j\,2^j+L(m-2^L+1)=(m+1)L-2^{L+1}+2.
 \]
 Upper bound: \(\lfloor\lg k\rfloor\le\lg k\), so \(F(m)\le\lg(m!)\le m\lg m\).
 Lower bound: \(L>\lg m-1\) and \(2^{L+1}\le2m\) give
 \(F(m)>(m+1)(\lg m-1)-2m+2\ge m\lg m-3m\). \(\square\)

 Lemma 6 (root is the maximum). In a max-heap, A[0] ≥ A[k] for all k. Proof. Follow the path from k to the root. Each step goes to a parent, which is ≥ its child, so by transitivity A[0] ≥ A[k]. 




## 4. Correctness 

Every algorithm changes A only by swapping two cells, so the output is always a permutation of the input. Below we prove the order properties. Each proof follows the CLRS pattern: invariant, initialisation, maintenance, termination.




# SIFT-DOWN(A, i₀, size)

 Pre: in the subtree of i₀ (restricted to indices < size), the heap property holds for every parent–child pair, except possibly the pairs (i₀, child of i₀). In other words, both children of i₀ are roots of max-heaps.
 Post: the subtree of i₀ is a max-heap. No cell outside that subtree has changed.
 
 Invariant (at the while test, current index i):

 every parent–child pair inside subtree(i₀) satisfies the heap property, except possibly the pairs (i, child of i);
 if i ≠ i₀: A[parent(i)] ≥ A[x] for every child x of i (the "grandparent" condition).

 initialisation: i = i₀. (1) is exactly the precondition. (2) is vacuous.

 Maintenance: suppose the loop does not return. Then c is the larger child (lines 3–5 pick the right child only if it is strictly larger) and A[c] > A[i]. After the swap:
 the new A[i] = old A[c] ≥ old A[sibling] and > old A[i] (now at c), so both pairs (i, children) hold (if a sibling exists);
 the pair (parent(i), i) holds because the new A[i] = old A[c] ≤ A[parent(i)], by (2) (or i = i₀ has no parent in the subtree);
 the children of c were ≤ old A[c] (subtree(c) was a heap), and old A[c] is now at parent(c) = i, so (2) holds for the new i ← c. Only the pairs (c, children of c) may be violated, which is (1).


 the children of c were ≤ old A[c] (subtree(c) was a heap), and old A[c] is now at parent(c) = i, so (2) holds for the new i ← c. Only the pairs (c, children of c) may be violated, which is (1).
 Termination: i strictly increases (c ≥ 2i+1 > i) and stays < size, so the loop ends after finitely many steps. It ends either because i has no child (no exceptional pairs remain) or because A[i] ≥ A[c] ≥ A[other child] (the exceptional pairs hold). In both cases (1) has no exceptions, so subtree(i₀) is a heap.

# SIFT-UP(A, i₀)

 Pre: A[0..i₀−1] is a max-heap. Post: A[0..i₀] is a max-heap.

 Invariant (at the while test, current index j):

 every parent–child pair within A[0..i₀] satisfies the heap property, except possibly (parent(j), j);
 if j has a parent: A[parent(j)] ≥ A[x] for every child x of j inside A[0..i₀].
 Initialisation: j = i₀. Pairs inside A[0..i₀−1] hold by the precondition, and the only new pair is (parent(i₀), i₀). i₀ has no children within [0..i₀] (they are > i₀), so (2) is vacuous.

 Maintenance: suppose A[p] < A[j] with p = parent(j), and we swap.
 new A[j] = old A[p] ≥ children of j, by (2);
 new A[p] = old A[j] > old A[p] ≥ old A[sibling of j];
 for the new j ← p: its children are now old A[p] and the sibling, both ≤ old A[p] ≤ A[parent(p)] (that pair held before), so (2) holds. Only (parent(p), p) can be violated, which is (1).
 Termination: j strictly decreases, so the loop ends. It ends either at j = 0 (no parent, no exception) or because A[p] ≥ A[j] (the exception holds). 


# BUILD-MAX-HEAP (Floyd)

 Invariant: at the start of the iteration for i, every node k with i < k < n is the root of a max-heap.

 Initialisation: i = ⌊n/2⌋ − 1, and nodes ⌊n/2⌋..n−1 are leaves (Lemma 2), which are trivially heaps.
 Maintenance: the children 2i+1, 2i+2 > i are heap roots, which is exactly SIFT-DOWN's precondition, so after the call subtree(i) is a heap. SIFT-DOWN changes only subtree(i). A node k > i outside subtree(i) is untouched; a node k > i inside subtree(i) roots a subtree of a heap, so it is still a heap.
 Termination: i = −1, so node 0 is a heap root, i.e. A[0..n−1] is a max-heap. 
 For n=0 and  n=1 the loop is empty and the array is trivially a max-heap. In the C++ implementation the loop uses unsigned std::size_t and stops at 
 i=0; the guard if (n < 2) return; prevents underflow.
 Postcondition: A[0..n−1] is a max-heap and a permutation of the input

# BUILD-MAX-HEAP-INSERT (Williams)

 Invariant: before the iteration for i, A[0..i−1] is a max-heap. Initialisation: A[0..0] is trivially a heap. Maintenance: the precondition of SIFT-UP(A, i) holds, so A[0..i] becomes a heap. Termination: i = n, so A[0..n−1] is a heap. 


# HEAPSORT

# Invariant (at the start of the iteration for end):

 1.A[0..end] is a max-heap;
 A[end+1..n−1] holds the n−1−end largest elements of the input, in sorted order;
 every element of A[0..end] is ≤ every element of A[end+1..n−1].
 Initialisation: end = n−1. (1) holds by (Floyd) and (Williams)   , and (2), (3) are vacuous.
 Maintenance: by Lemma 6, A[0] is the maximum of A[0..end], and by (3) it is ≤ everything already placed. Swapping it to position end therefore extends (2) and (3) by one position. After the swap, every pair inside A[0..end−1] that does not involve the root is unchanged, so the children of 0 are still heap roots. SIFT-DOWN(A, 0, end) then restores (1) for size end.
 Termination: the loop ends with end = 0. A[1..n−1] is sorted and ≥ A[0], so the whole array is sorted.

## Edge cases (n = 0, 1, 2)

# Testing

<!-- Written by: [name] -->

# Test cases
<!-- Representative cases: random inputs, several sizes and seeds.
     Edge and boundary cases: n = 0, 1, 2, 3; sizes 2^k − 1, 2^k, 2^k + 1;
     ascending; descending; all-equal; duplicates; negative values; INT_MIN / INT_MAX.
     (n = 0 and n = 1 also check that nothing outside the array is touched.) -->

# Oracles
<!-- Which oracle checks each test, and why it can be trusted (slide 14):
     - trusted reference implementation: std::sort on a copy of the input
     - known results: exact counts proved in 4.1, e.g.
         * Williams build, ascending input: comparisons = swaps = F(n)
         * either build, descending or all-equal input: n − 1 comparisons, 0 swaps
         * all-equal input: 3n − 6 comparisons in total (n ≥ 3)
         * any input: Floyd build comparisons ≤ 2(n − ν(n)); sort-down comparisons ≤ 2F(n − 1)
     - independently checked small cases: all permutations for n ≤ 8
     - invariant / property checks: is_max_heap after each build;
       output is a permutation of the input (same numbers, same multiplicities) -->

# Automated tests
<!-- How to run them (the command, also in the README), what they print,
     and the AddressSanitizer build (-fsanitize=address): zero errors, zero leaks. -->

# 3.2.4 Results
<!-- Pass/fail summary: how many tests, all passed? -->

# Limitations
<!-- What is not tested, and why (e.g. only int keys; sizes above 2^24 not tested). -->
## Theoretical analysis ( time, space, cases, assumptions)

line-by-line costs:


# SIFT-DOWN(A, i, size), with t = number of loop iterations, t ≤ h_size(i):

 Line	Statement	Cost	Times executed
 1	while 2i+1 < size	c₁	≤ t+1
 2	c ← 2i+1	c₂	t
 3	if c+1 < size and A[c+1] > A[c]	c₃ (≤ 1 key comparison)	t
 4	c ← c+1	c₄	≤ t
 6	if A[i] ≥ A[c]	c₆ (1 key comparison)	t
 7	return	c₇	≤ 1
 9	swap; i ← c	c₉ (1 swap)	≤ t

 T_SD(i, size) ≤ a·h_size(i) + b for constants a, b. Key comparisons ≤ 2·h_size(i). Swaps ≤ h_size(i).
 T_SD ≤ (c₁+c₂+c₃+c₄+c₆+c₉)·t + (c₁+c₇) = a·t + b

# SIFT-UP(A, i):

 IFT-UP(A, i) (Algorithm 4, lines 6–15)
 Line	Statement	Cost	Times
 7	while i > 0	c₇	≤ t + 1
 8	p ← ⌊(i−1)/2⌋	c₈	t
 9	if A[p] < A[i]	c₉	t
 10	swap; i ← p	c₁₀	≤ t
 12	return	c₁₂	≤ 1


T_SU ≤ (c₇+c₈+c₉+c₁₀)·t + (c₇+c₁₂) = a′·t + b′
Each iteration moves i one level up (i ← p), and the loop stops at the root. So t ≤ the number of levels above i = d(i) = ⌊lg(i+1)⌋. That gives:
T_SU(i) ≤ a′·d(i) + b′ = O(log i), with exactly t comparisons (1 per iteration, line 9) and ≤ t swaps.

So the two procedures mirror each other: SIFT-DOWN pays for the levels below a node, and SIFT-UP pays for the levels above it.


# Floyd’s build, BUILD-MAX-HEAP  

 Line	Statement	Cost	Times
 1	for i ← ⌊n/2⌋−1 downto 0	c₁	⌊n/2⌋ + 1
 2	SIFT-DOWN(A, i, n)	T_SD(i, n)	once per i

 B_F(n) = c₁(⌊n/2⌋+1) + Σ_{i=0}^{⌊n/2⌋−1} T_SD(i,n) ≤ c₁(n/2+1) + b·n/2 + a·Σ h(i)

 The only interesting part is Σ h(i). The trick is to count each node once for every level it has below it, by grouping:

 Σ_i h(i) = (number of nodes with height ≥ 1) + (number with height ≥ 2) + (number with height ≥ 3) + …
 
 A node with height 3 appears in the first three terms, so it is counted exactly 3 times, which is its height. In a heap, the number of nodes with height ≥ h is ⌊n/2^h⌋: half the nodes have something below them, a quarter have at least 2 levels below them, and so on. So:

 Σ h(i) = ⌊n/2⌋ + ⌊n/4⌋ + ⌊n/8⌋ + … ≤ n·(1/2 + 1/4 + 1/8 + …) = n
 The weaker bound follows from the geometric series; the exact value is 
 n−ν(n) by Lemma 4

 The last step uses the geometric series: 1/2 + 1/4 + … = 1. So B_F(n) = O(n). The build also calls SIFT-DOWN ⌊n/2⌋ times and each call costs at least a constant, so it is also Ω(n). That gives Θ(n) in every case. 
 Leaves have height 0, so Σ_{i=0}^{⌊n/2⌋−1} h_n(i) = Σ_{i=0}^{n−1} h_n(i). By Lemma 4,
 Σ_{i=0}^{n−1} h_n(i) = Σ_{k≥1} ⌊n/2^k⌋ = n − ν(n). Hence
 C_F(n) ≤ 2(n − ν(n)) < 2n and S_F(n) ≤ n − ν(n) < n.


# Williams’ build, BUILD-MAX-HEAP-INSERT 

 Line	Statement	Cost	Times
 2	for i ← 1 to n−1	c₂	n (n − 1 true + 1 false)
 3	SIFT-UP(A, i)	T_SU(i)	once per i
 B_W(n) = c₂·n + Σ_{i=1}^{n−1} T_SU(i) ≤ c₂n + b′(n−1) + a′·Σ_{i=1}^{n−1} ⌊lg(i+1)⌋
 
 Upper bound: every term is ≤ lg n and there are n − 1 terms, so the sum is ≤ n lg n. That makes it O(n log n).
 The worst case really reaches it (sorted ascending input). Every new element is the largest so far, so it climbs all the way to the root, and t = d(i) exactly. To see that the sum is Ω(n log n), keep only the second half of the terms (i ≥ n/2). Each of those is ≥ ⌊lg(n/2)⌋ ≥ lg n − 2, and there are about n/2 of them, so the sum ≥ (n/2)(lg n − 2) = Ω(n log n).
 Best case (descending or all-equal input): every SIFT-UP stops after 1 comparison, so t = 1 and B_W = Θ(n).
 In the picture: Floyd’s build sums the heights, and the big bottom level contributes 0. Williams’ build in the worst case sums the depths, and the big bottom level contributes the most.



   
# HEAPSORT(A, n):


 HEAPSORT (Algorithm 1), covering both variants
 Line	Statement	Cost	Times
 1	BUILD(A, n) (Floyd or Williams)	B(n)	1
 2	for end ← n−1 downto 1	c₂	n
 3	swap A[0] ↔ A[end]	c₃	n − 1
 4	SIFT-DOWN(A, 0, end)	T_SD(0, end)	once per end


 T(n) = B(n) + c₂·n + c₃(n−1) + Σ_{end=1}^{n−1} T_SD(0, end), where B(n) = B_F(n) for Floyd or B(n) = B_W(n) for Williams.

 That is how one formula covers both: everything except B(n) is identical, because lines 2–4 are the same in both variants.

 Sort-down sum: SIFT-DOWN starts from the root of a heap of size end, so h = ⌊lg end⌋:

 Σ_{end=1}^{n−1} (a⌊lg end⌋ + b) ≤ a·(n−1)·lg n + b(n−1) = O(n log n)

 Putting it together:

 Floyd: T(n) = Θ(n) + O(n log n) = O(n log n)
 Williams: T(n) = O(n log n) + O(n log n) = O(n log n)


# Phase 1a: Floyd's build is Θ(n) in every case :

 # Worst case (upper bound):

 BUILD-MAX-HEAP calls SIFT-DOWN(A, i, n) for i = ⌊n/2⌋−1..0. Leaves have height 0, so we can sum over all nodes:
 
 Let $C_F(n)$ and $S_F(n)$ be the comparisons and swaps of Floyd's build.

 ```math
 \begin{aligned}
 C_F(n) &\le \sum_{i=0}^{n-1} 2\,h(i) && \text{at most 2 comparisons per level} \\
       &= 2\,(n - \nu(n))            && \text{by Lemma 4} \\
       &< 2n
 \end{aligned}
 Why this is not O(n log n): about half the nodes are leaves (height 0), a quarter have height 1, and so on. Only one node has height lg n. Weighting each node by its height gives a sum that
  converges: Σ h/2^{h+1} = 1. The textbook version of the argument (CLRS §6.3) is Σ_h ⌈n/2^{h+1}⌉·O(h) = O(n·Σ h/2^h) = O(n). Lemma 4 is the exact version.
 The same argument with 1 swap per level gives $S_F(n) \le n - \nu(n) < n$.
   \end{aligned}
 
 ```
  Tightness: an exhaustive check over all permutations for n ≤ 9 shows the bound 2(n−ν(n)) is attained for odd n (n = 3, 5, 7, 9). For even n it is not attained (e.g. n = 8: the true worst is 11, the bound is 14). One reason is that for even n one node has only one child, and a level there costs 1 comparison, not 2.
 # Best case(Lower bound)
   Line 6 always runs at least once at every internal node, so C ≥ ⌊n/2⌋. If the input is already a heap (e.g. descending, or all keys equal), every SIFT-DOWN returns in its first iteration: each internal node compares with each of its children exactly once, so C = n − 1 (one comparison per edge of the tree), S = 0 (verified for n < 3000).

 # Average case (random permutation): ≈ 1.88 n comparisons, 0.74 n swaps (simulation, n = 2^10..2^17; this agrees with Doberkat's 1984 average-case analysis of Floyd's algorithm).

# Phase 1b : Williams' build is Θ(n log n) in the worst case :
 BUILD-MAX-HEAP-INSERT calls SIFT-UP(A, i) for i = 1..n−1:
  Let $C_W(n)$ be the comparisons of Williams' build.

 ```math
 \begin{aligned}
 C_W(n) &\le \sum_{i=1}^{n-1} \lfloor \lg(i+1) \rfloor && \text{SIFT-UP: at most 1 comparison per level above } i \\
       &= \sum_{k=2}^{n} \lfloor \lg k \rfloor          && \text{substitute } k = i+1 \\
       &= F(n)                                          && \text{since } \lfloor \lg 1 \rfloor = 0 \\
       &= (n+1)\lfloor \lg n \rfloor - 2^{\lfloor \lg n \rfloor + 1} + 2 && \text{by Lemma 5}
 \end{aligned}
 

 Since $F(n) \le n \lg n$, Williams' build is $O(n \log n)$. On ascending input every
 element climbs to the root, so the bound is reached exactly: $C_W(n) = S_W(n) = F(n)$.
 Worst case is attained, exactly, by ascending input 0, 1, …, n−1. Each new element is larger than everything already in the heap, so it is larger than all its ancestors and climbs to the root: exactly ⌊lg(i+1)⌋ comparisons and swaps for each i. So C = S = F(n) = Θ(n log n) (Lemma 5). This was checked to hold with equality on all tested sizes (every n ≤ 129, 255–257, 1000–1025), and an exhaustive search confirms it is the worst over all permutations for n ≤ 9.

 # Best case. Descending or all-equal input: every SHIFT-UP makes 1 comparison and stops. C = n − 1, S = 0.
 
 # Average case (random permutation):
 Θ(n). Simulation gives ≈ 2.28 n comparisons, 1.28 n swaps. In the literature, Bollobás & Simon (1985) proved that the average number of exchanges per insertion is bounded by a constant (≈ 1.7645, and our 1.28 is below that), and Hayward & McDiarmid (1991) give the detailed average-case analysis.

 ⇒ B_W(n): best Θ(n), average Θ(n), worst Θ(n log n). Williams' build is never better than Floyd's on random input (2.28n vs 1.88n comparisons), and it is asymptotically worse on sorted input. This is the technical reason Floyd's version replaced it.

##  sort-down(shared by both variants):
 Upper bound (all inputs). The iteration for end calls SHIFT-DOWN on a heap of size end, from the root (height ⌊lg end⌋):
    Let $C_S(n)$ and $S_S(n)$ be the comparisons and swaps of the sort-down phase (lines 2–4 of HEAPSORT).

 ```math
 \begin{aligned}
 C_S(n) &\le \sum_{\mathit{end}=1}^{n-1} 2\,\lfloor \lg \mathit{end} \rfloor && \text{SIFT-DOWN from the root of a heap of size } \mathit{end} \\
       &= 2\,F(n-1)                                                         && \text{definition of } F \\
       &\le 2\,n \lg n                                                      && \text{since } F(m) \le m \lg m
 \end{aligned}
 ```

 ```math
 S_S(n) \le \underbrace{(n-1)}_{\text{line 3: root swaps}} + \underbrace{F(n-1)}_{\text{SIFT-DOWN swaps}}

 ```
  The (n−1) counts the root↔end swaps on line 3. Time: O(n log n).

 # Lower bound, worst and average case (any input distribution of distinct keys):
 Heapsort is a comparison sort. Any comparison sort is a decision tree with ≥ n! leaves, so both its worst-case and its average number of comparisons over random permutations are ≥ lg n! ≥ n lg n − n lg e ≈ n lg n − 1.44n. Hence heapsort is Θ(n log n) in the worst and average case, and it is asymptotically optimal among comparison sorts.

 # Average case, constant: simulation gives C_sort ≈ 2n lg n − 5n and S_sort ≈ n lg n (random permutations, n = 2^10..2^17):
  So heapsort makes about twice the information-theoretic minimum of comparisons. This is the constant factor that bottom-up heapsort (Wegener 1993) later attacks (see Legacy).

 Intuition for "average ≈ worst": the element swapped into the root comes from the last leaf, so it is typically one of the smallest elements. It therefore sinks almost all the way back down, ≈ lg(end) levels at 2 comparisons each.
  
  # Best case: it depends on an assumption.

 Distinct keys: the best case is still Θ(n log n). This is not implied by the decision-tree bound, which only bounds the worst and average case (insertion sort's best case is n−1). It is a theorem specific to heapsort; cite Schaffer & Sedgewick (1993) and Bollobás, Fenner & Frieze (1996). Our simulation supports it: on descending input (already a heap, so the build does zero swaps) the sort-down cost is the same as on random input, ≈ 1.71 n lg n at n = 2^17.
 All keys equal: Θ(n). Line 6 uses ≥, so every SIFT-DOWN stops after its first iteration. Exactly: C_sort = 2n − 5 (n ≥ 3), and total C = (n−1) + (2n−5) = 3n − 6, verified for 3 ≤ n < 3000. If line 6 used >, equal keys would be swapped down needlessly and you would get Θ(n log n). So this single character in the pseudocode decides the best case: point it out in the report.


## Total running time
 Floyd heapsort	             Williams heapsort
 Worst case comparisons	≤ 2(n−ν(n)) + 2F(n−1) ≈ 2n lgn	≤ F(n) + 2F(n−1) ≈ 3n lg n
 Worst case time	Θ(n log n)	Θ(n log n)
 Average comparisons (sim.)	≈ 1.88n + 2n lg n − 5n	 ≈ 2.28n + 2n lg n − 5n
 Average time	Θ(n log n)	Θ(n log n)
 Best case, distinct keys	Θ(n log n)	 Θ(n log n)
 Best case, all keys equal	Θ(n), exactly 3n − 6 comparisons	Θ(n), exactly 3n − 6 comparisons
 Build phase alone: best / avg / worst	Θ(n) / Θ(n) / Θ(n)	Θ(n) / Θ(n) / Θ(n log n)

# Assumptions behind each bound:

 1.Comparison model: keys are compared in O(1) and only compared/swapped (no arithmetic on keys). With non-O(1) comparisons, multiply by the comparison cost.
 2.Uniform memory cost (RAM model): every array access costs the same. This is false on real hardware (Part 4); the counts stay exact, but time does not.
 3.Average case = uniformly random permutation of distinct keys. Inputs with duplicates are a different distribution (e.g. all-equal is Θ(n)).
 4.Best case Θ(n log n) assumes distinct keys; Θ(n) needs many equal keys and depends on ≥ in line 6.
 5.Lower bound Ω(n log n) applies to worst and average case only, and only in the comparison model.
 6.Exact counts (n−1, F(n), 2n−5, …) assume the pseudocode exactly as written: right child chosen only if strictly larger, ≥ in SHIFT-DOWN, < in SHIFT-UP, short-circuit and.
 7.Indices fit in size_t. 2i+2 cannot overflow for any array that fits in memory.




###  Tests that come out of the theory

## Space, stability, and practical analysis   

# Space 

Auxiliary space Θ(1): a constant number of indices (i, c, p, end) and one temporary for the swap. Heapsort is in-place.
No recursion: SIFT-DOWN is iterative, so there is no O(log n) call stack. CLRS's MAX-HEAPIFY is written recursively; ( iterative version removes that stack). No allocation inside the sort. The only heap allocation is the SortBuffer itself (new int[n]), which is made outside sort().

Auxiliary space is \(\Theta(1)\): a constant number of indices
(`i`, `c`, `p`, `end`) and one temporary for the swap. Heapsort is in-place.

No recursion. `SIFT-DOWN` is iterative, so there is no
\(O(\log n)\) call stack. CLRS writes `MAX-HEAPIFY` recursively;
the iterative version removes that stack.
No allocation inside `sort`.** The only heap allocation is the
`SortBuffer` itself (`new int[n]`), made before `sort()` is called.
**Measured confirmation.** `alloc_count`, `peak_aux_bytes`, and  ///
`buffer_moves` from `SortMetrics` are identically \(0\) for every \(n\) ///
and every input family.
 
 # Stability 

 Heapsort is not stable. The smallest example (found by exhaustive search, and it occurs with both variants) is: input [0a, 0b] → output [0b, 0a]. The build makes no swap, and line 3 swaps A[0] with A[1] unconditionally. Every sort-down step can carry an element past equal keys in the same way.



## Practical analysis

The theoretical analysis uses the RAM model: every comparison, swap and array
access costs the same. The *counts* (comparisons, swaps) therefore do not
depend on the machine, but the *running time* does. This section discusses
the implementation-dependent costs that the model ignores, and predicts what
each one does to the measurements. The experimental evaluation checks these
predictions.

# Comparisons
SIFT-DOWN makes up to 2 comparisons per level (one to pick the larger child,
one to compare it with the parent), so the sort-down phase makes about
$2n\lg n$ comparisons. Any comparison sort needs at least
$\lg n! \approx n\lg n - 1.44n$, so heapsort uses about twice the minimum.
For `int` keys a comparison is cheap (one instruction), so this factor 2
matters less than the memory effects below; it would matter more for keys
that are expensive to compare, such as strings.
*Measured by:* `m.comparisons`, normalised by $n\lg n$ (total) and by $n$
(build phase alone).

# Swaps and memory writes
Each swap is 3 assignments (through a temporary). The sort-down phase makes
about $n\lg n$ swaps, i.e. about $3n\lg n$ element assignments. Both papers
instead keep the moving element in a variable (`copy` in Floyd, `in` in
Williams) and move the other elements into the "hole", writing the moving
element only once at the end: about one assignment per level instead of
three. Our implementation uses `std::swap` at every level, to stay close to
our pseudocode; the comparisons are identical either way. At `-O2` the
compiler keeps the moving value in a register, so the time difference may be
smaller than the 3 : 1 ratio of assignments.
*Measured by:* `m.element_swaps` (× 3 for assignments).

# Memory access and cache
The heap is an implicit tree in the array: node $i$ has children $2i+1$ and
$2i+2$. Two consequences:

 - The two children are adjacent and usually share a cache line, so choosing
  the larger child costs one memory access, not two.
 - Parent and child are far apart once $i$ is large, because the index
  roughly doubles at every level. A 64-byte cache line holds 16 `int`s, so
  only the top 4 levels (nodes 0–14) share one or two lines. The top levels
  are touched by every sift-down and stay in cache; the lower levels do not.
  If the cache holds $C$ elements, a sift-down from the root in a heap of $n$
  elements incurs roughly $\log_2(n/C)$ cache misses.

*Prediction:* the time per comparison stays roughly flat while the array
($4n$ bytes) fits in a cache level, and rises in steps as $n$ crosses the
L1, L2 and L3 sizes, even though comparisons$/(n\lg n)$ stays flat. This is
the main reason why heapsort is usually slower in practice than
quicksort-based sorts with the same $O(n\log n)$, whose accesses are mostly
sequential. Floyd's build does most of its work near the leaves, on nearby
indices, so it has better locality than the sort-down phase; Williams'
sift-up climbs towards the root, whose levels are almost always in cache.
*Measured by:* nanoseconds per comparison (`elapsed_us × 1000 / comparisons`)
for $n$ from $2^{10}$ to $2^{24}$, compared with `std::sort` (GCC's
introsort) on the same inputs.

Measured: on random input the time per comparison stays at about 2.3 ns from n = 2^11 up to about n = 2^18, while the array (4n bytes) still fits in the per-core L2 cache (1.25 MiB, about 2^18.3 ints). After that it rises: 2.6 ns at n = 2^20, 3.0 ns at the L3 size (12 MiB, about 2^21.6 ints) and 4.3 ns at n = 2^24, although the number of comparisons per n lg n hardly changes. No step is visible at the L1 size (48 KiB, about 2^13.6 ints). On the structured inputs the time per comparison does not rise at all; our reading is that their access pattern is regular enough for the hardware to hide the memory latency.


# Branch prediction
On random data the outcomes of `A[c+1] > A[c]` and `A[i] >= A[c]` are close
to coin flips, so the CPU mispredicts roughly one branch per level (each
misprediction costs about 10–20 cycles). On ascending, descending or
all-equal input the branches are predictable.
*Prediction:* the same number of comparisons takes longer on random input
than on structured input.

Measured: at n = 2^16, where the array still fits in the L2 cache, random input costs 2.32 ns per comparison against 1.41 ns for descending input (1.6 times more), although both make about the same number of comparisons. Since the cache is not the limit at this size, we attribute the difference to branch mispredictions.

# Recursion
None. SIFT-DOWN and SIFT-UP are loops, so there is no call-stack growth
(CLRS writes MAX-HEAPIFY recursively, which would use $O(\log n)$ stack),
and at `-O2` the helpers are likely to be inlined.

# Allocation
`sort()` allocates nothing: the only heap allocation is the `SortBuffer`
itself, created before the timed region. Extra space is $\Theta(1)$: a few
indices and one temporary. This is confirmed by the counters:
`alloc_count` and `peak_aux_bytes` are 0 in every run.

# Measurement overhead
The `SortMetrics` counters are incremented inside the inner loops. This adds
work and can stop the compiler from optimising those loops. In our
implementation the counters are always on, and `ScopedTimer` covers the whole
call, so all reported times include the counter overhead.

# Build vs sort-down share
From the counts we expect Floyd's build (about $1.88n$ comparisons on random
input) to be a small part of the total: about 5% of the comparisons at
$n = 2^{20}$, where the sort-down makes about $35n$. Williams' build on
ascending input costs $F(n) \approx (\lg n - 2)\,n$, about $18n$ at
$n = 2^{20}$, so there it is roughly a third of the total.

Measured: at n = 2^24 Floyd's build takes 3.6% of the total time on random input, close to the 5% predicted from the counts. Williams' build on ascending input takes 42% of the total time; from the comparisons alone we expected about a third, but this build also makes F(n) swaps, so in time it weighs more.

## Experimental evaluation:

Goal: one experiment for each theoretical claim :

# Questions

Each experiment tests one prediction from the theoretical and practical analysis.

| # | Prediction | Experiment |
|---|---|---|
| Q1 | Floyd's build is Θ(n) on every input; Williams' build is Θ(n log n) in the worst case (ascending input). | build comparisons / n vs n, ascending input, both variants |
| Q2 | Williams' build is Θ(n) on average, with a larger constant than Floyd's (≈ 2.28n vs ≈ 1.88n). | build comparisons / n vs n, random input |
| Q3 | The sort-down phase makes ≈ 2n lg n comparisons whatever the build; even an input that is already a heap (descending) gives no Θ(n) best case for distinct keys. | sort-down comparisons / (n lg n), random vs descending vs ascending |
| Q4 | With all keys equal, heapsort is Θ(n): exactly 3n − 6 comparisons in total. | all-equal input |
| Q5 | The running time deviates from the counts because of the cache (time per comparison rises once the array exceeds a cache level) and branch prediction (random input is slower per comparison than structured input). | time per comparison vs n, all inputs, with cache-size markers |

# Input families
All inputs are arrays of `int`. Random inputs use `std::mt19937_64` with a recorded seed; each repetition uses the seed `base + r`. The same input array is given to both variants (paired comparison).

| Family | How it is generated | Why |
|---|---|---|
| `random` | `0 … n−1`, shuffled with `std::shuffle` | average case, distinct keys (Q2, Q3, Q5) |
| `ascending` | `A[k] = k` | worst case of Williams' build, exactly F(n) comparisons; near-worst for Floyd (Q1) |
| `descending` | `A[k] = n − k` | already a max-heap: best-case build (n − 1 comparisons, 0 swaps), but the sort-down still costs ≈ 2n lg n (Q3) |
| `all_equal` | `A[k] = 42` | Θ(n) best case caused by `≥` in SIFT-DOWN (Q4) |
| `few_distinct` | uniform in `{0, 1, 2, 3}` | many duplicates: between random and all-equal |

# Methodology
1. For each size n and input family, the input is generated with a fixed seed (repetition r uses seed 12345 + r), so every run can be reproduced exactly. Generating the input is not timed.
2. Before measuring, one warm-up run per size, family and variant is done and not recorded, so that the memory is touched and the caches are warm.
3. Each measurement is repeated 7 times. In each repetition the original input is copied into the buffer (not timed), the `SortMetrics` are reset, and `sort` (Floyd) or `sort_williams` is called. `ScopedTimer` (`std::chrono::steady_clock`) measures the whole call.
4. The build phase is measured separately: `build_floyd` or `build_williams` runs on a fresh copy with its own `SortMetrics`. The sort-down cost is total minus build.
5. After every run the output is checked to be sorted (not timed). If a check fails, the benchmark stops.
6. As a reference, `std::sort` is timed on the same input (time only, no counters).
7. Comparison and swap counts are deterministic for a given input. For times we report the median of the 7 runs; all individual runs are kept in `results/bench.csv`, one row per run.
8. The counters are always on, so every reported time includes their overhead.

To reproduce the results:

    g++ -std=c++20 -O2 -Wall -Wextra -Werror bench.cpp srcheapsort.cpp srcSortBuffer.cpp -o bench
    ./bench
    python3 plot.py --l1 48 --l2 1280 --l3 12288

# Execution environment

| Item | Value |
|---|---|
| CPU | 13th Gen Intel Core i7-1355U (2 performance + 8 efficiency cores, 12 threads) |
| Caches (as reported by `lscpu`) | L1d 48 KiB and L2 1.25 MiB per core, L3 12 MiB shared |
| RAM | 11 GiB available inside WSL2 |
| OS | Windows with WSL2, Ubuntu 24.04 (kernel 6.18.58.1-microsoft-standard-WSL2) |
| Compiler | GCC 13.3.0 |
| Flags | `-std=c++20 -O2 -Wall -Wextra -Werror`, without `-fsanitize` (it would distort the timings) |
| Conditions | laptop plugged in, no other programs running during the run |
| Code version | GitHub commit [fill: short code of the final commit] |

Two things about this machine can make single timings noisier. WSL2 runs Linux in a lightweight virtual machine (it uses the CPU directly, but adds a little noise), and the i7-1355U mixes fast and slow cores, so a run can land on either kind. Taking the median of 7 runs reduces both effects; the comparison and swap counts are not affected at all.

# Sizes

n= 2^k for k = 10..24, plus the midpoints 3·2^{k−1} (capped at n = 2^{24}), because ⌊lg n⌋ jumps exactly at powers of two, so pure powers of two sit on the jump points while the midpoints sample the flat interior  of each constant-⌊lg n⌋ interval.
Why go up to 2^24 (16.7 M ints = 64 MB): this crosses L1 (≈ 32 KB → 8 K ints), L2 (≈ 0.5–2 MB) and L3 (≈ 8–32 MB) on typical machines, so the cache effect becomes visible. Use your real cache sizes from lscpu.
If 2^24 with Williams on ascending input is too slow on your machine, stop at 2^23 and say so Cache sizes are taken from `lscpu` on the test machine:
L1 = 48 KiB, L2 = 1.25 MiB (per core), L3 = 12 MiB (shared).



#  Expected results

| Quantity | random | ascending | descending | all_equal |
|---|---|---|---|---|
| Floyd build comparisons | ≈ 1.88n | ≈ 2n | n − 1 (exact) | n − 1 (exact) |
| Williams build comparisons | ≈ 2.28n | F(n) (exact) ≈ (lg n − 2)n | n − 1 (exact) | n − 1 (exact) |
| Sort-down comparisons | ≈ 2n lg n − 5n | ≈ 1.68 n lg n (at 2^17) | ≈ 1.71 n lg n (at 2^17) | 2n − 5 (exact) |
| Build swaps | Floyd ≈ 0.74n, Williams ≈ 1.27n | Floyd ≈ n, Williams F(n) | 0 | 0 |


Sort-down comparisons / (n lg n) are expected to rise slowly towards 2, because the cost is 2n lg n − Θ(n).

# Results

Figure 1. Build phase: comparisons per element.

![Figure 1](plots/fig1_build_comparisons.png)

Floyd's build stays below 2 comparisons per element on every input (1.88 on random input). Williams' build on ascending input grows like lg n − 2 and lies exactly on the F(n)/n curve, reaching 22 comparisons per element at n = 2^24.

**Figure 2.** Sort-down phase: comparisons / (n lg n).

![Figure 2](plots/fig2_sortdown_comparisons.png)

The sort-down cost rises slowly towards 2 n lg n (1.50 at n = 2^10, 1.79 at n = 2^24) and is practically the same for both variants and for random, ascending and descending input. The fitted curve is 2.000 − 4.93 / lg n.

**Figure 3.** Time per comparison.

![Figure 3](plots/fig3_time_per_comparison.png)

On random input the time per comparison is flat at about 2.3 ns until the array outgrows the L2 cache, then rises to 4.3 ns at n = 2^24. Structured inputs stay between about 0.8 and 1.5 ns.

Figure 4. Time ratio Williams / Floyd.

![Figure 4](plots/fig4_williams_vs_floyd.png)

The two variants run at the same speed on random, descending and few-distinct input. On ascending input Williams' build is 9 to 15 times slower than Floyd's, which makes the whole sort up to 1.5 times slower.

Figure 5.Share of the build phase in the total time.

![Figure 5](plots/fig5_build_share.png)

For Floyd the build takes 2–7% of the time on random, ascending and descending input, and more (15–32%) when many keys are equal, because then the sort-down becomes cheap too. For Williams on ascending input it takes about 40%.
# Observed vs expected

Q1. Floyd Θ(n) vs Williams Θ(n log n) worst case.** Expected: Floyd's build makes at most 2(n − ν(n)) < 2n comparisons; Williams' build makes exactly F(n) comparisons on ascending input. *Observed:* Floyd's build never exceeds 2n comparisons (2.000n on ascending, 1.881n on random input), and Williams' build on ascending input matches F(n) exactly at every size (22.000n at n = 2^24). Agreement: yes, exactly; the counts are deterministic, so they must match the formulas. In time, Williams' build on ascending input is 9 to 15 times slower than Floyd's.

Q2. Average case of the two builds.** *Expected:* both Θ(n) on random input, with about 1.88n and 2.28n comparisons. *Observed:* 1.881n and 2.281n at n = 2^24, flat over all sizes. Agreement: yes. Williams' build is about 1.5 times slower than Floyd's on random input, but because the build is a small part of the total, the whole sort is only 3–6% slower.

Q3. Sort-down cost.** *Expected:* about 2n lg n − 5n comparisons, whatever the build, and no linear best case for distinct keys. *Observed:* the fit gives 2.000 n lg n − 4.93 n; at n = 2^24 the sort-down makes 1.793 n lg n comparisons on random input, 1.797 on descending and 1.828 on ascending input. *Agreement:* yes. Descending input, which is already a heap, makes the build trivial but leaves the sort-down cost unchanged.

Q4. All keys equal.** *Expected:* Θ(n), exactly 3n − 6 comparisons in total. *Observed:* exactly 3n − 6 at every size, for both variants (part of the 1421 exact-count checks, all of which hold); the sort-down makes 0.083 n lg n = 2n comparisons at n = 2^24. *Agreement:* yes; this confirms that the `≥` in SIFT-DOWN makes this case linear.

Q5. Running time vs counts.Expected: the time per comparison rises once the array leaves a cache level, and random input is slower per comparison than structured input. *Observed:* on random input the time per comparison is flat (about 2.3 ns) up to n ≈ 2^18, then rises past the L2 and L3 sizes to 4.3 ns at n = 2^24; at n = 2^16, inside L2, random input costs 1.6 times more per comparison than descending input. Heapsort is 1.47 times slower than `std::sort` at n = 2^10 and 3.13 times slower at n = 2^24. *Agreement:* partly. The L2 and L3 effects and the branch effect appear as predicted, but no step is visible at the L1 size; leaving L1 only moves the deepest levels of the heap to L2, whose extra latency is small. The high values at n = 2^10 come from fixed per-call costs, which weigh more when a sort lasts only tens of microseconds.


# Limitations of the evaluation
- One machine only; times on another CPU will differ, while counts will not.
- Counters are always on, so times include their overhead.
- Only `int` keys; with expensive comparisons (e.g. strings) the comparison count would matter more.
- For the smallest sizes a single run lasts only microseconds, so those times are noisier; the median over 7 runs reduces this.

