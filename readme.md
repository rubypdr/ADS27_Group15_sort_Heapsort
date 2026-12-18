## ADS27 - Group 15 - Sort - Heapsort

#### Compilation command
`g++ -std=c++17 -Wall -Wextra -pedantic srcheapsort.cpp srcSortBuffer.cpp test.cpp -o test_heapsort`

#### Testing command
`./test_heapsort`

The tests cover, for both William's and Floyd's implementations:
- Empty arrays.
- Arrays containing one element.
- Already sorted arrays.
- Reverse-sorted arrays.
- Duplicate values.
- Negative numbers.
- Checking whether an array satisfies the max-heap property.

Test case	Expected result
Empty array	No crash; remains empty
Single-element array	Element unchanged
Already sorted array	Remains sorted
Reverse-sorted array	Sorted in ascending order
Duplicate elements	Duplicates preserved
Negative values	Correct ascending order
Random input	Correct ascending order
Floyd heapsort	Correct output
Williams heapsort	Correct output

#### Effort division
-
-
-
