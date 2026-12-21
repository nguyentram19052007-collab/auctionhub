# AuctionHub Sorting Algorithms – Reflection

## 1. Algorithm Selection and Real-World Applications

The AuctionHub program tests five sorting algorithms on bidding records. Each `Bid` contains a bidder ID, bid amount, timestamp, and auction ID. For algorithms that use `lessBid()`, records are ordered by **ascending bid amount**; if two bids have the same amount, the earlier timestamp comes first.

### A. Insertion Sort

Insertion Sort builds a sorted section one record at a time. It is useful when bidding data is already nearly sorted or when only a small number of new records need to be inserted into an ordered list. In this implementation, `lessBid()` is used to compare both the bid amount and timestamp.

- Best-case time complexity: O(n), when the input is already sorted.
- Average- and worst-case time complexity: O(n²).
- In the test output, the four bids are displayed in ascending order: alice, carol, bob, and dave.

### B. Selection Sort

Selection Sort repeatedly finds the largest remaining bid and moves it to the next position at the beginning of the list. Therefore, this implementation places the highest bids first and is used to display the **Top 3 bids**.

- Time complexity: O(n²) comparisons in the best, average, and worst cases.
- It sorts in-place and is suitable for demonstrating the Top 3 result on the small test dataset, but it is inefficient for large bidding histories.
- The implementation compares only `amount`; it does not use the timestamp as a tie-breaker.

The console output shows dave ($103.00), bob ($102.50), and carol ($101.00) as the three highest bids in the sample data.

### C. Interchange Sort

Interchange Sort compares each record with the records after it and swaps them when a smaller record is found. This implementation uses `lessBid()`, so the final list is in ascending order by amount and then timestamp.

- Time complexity: O(n²).
- The program counts and displays the number of swaps.
- For the four sample bids, the output reports **1 swap**.

This algorithm is straightforward for a small dataset, but its quadratic time complexity makes it unsuitable for sorting a large bidding history.

### D. Bubble Sort with Early Stop

Bubble Sort compares adjacent records and swaps them when they are in the wrong order. The implementation uses an early-stop check: if a complete pass makes no swaps, it stops because the input is already sorted.

The function's Boolean return value indicates whether the input was already sorted when the function was called. It does **not** indicate whether the algorithm is stable in the formal sorting-algorithm sense.

- Best-case time complexity: O(n), when the input is already sorted.
- Average- and worst-case time complexity: O(n²).
- The already sorted sample returns `true`, while the reversed sample returns `false` after the function sorts it.

The console prints these results using the labels `STABLE` and `UNSTABLE`. In this program, those labels represent the input's initial sorted status, not a formal stability test.

### E. Quick Sort

Quick Sort is used for the large test dataset because its average time complexity is O(n log n). The implementation chooses a pivot using the median-of-three method: it orders the first, middle, and last elements and uses the middle one as the pivot. It then partitions the data and recursively sorts the two sections.

The comparison uses `lessBid()`, so the final order is ascending by amount and then timestamp. Median-of-three can reduce the likelihood of poorly balanced partitions, although it cannot eliminate the worst case.

## 2. Performance Measurement

The console test produced the following result:

- Small test records: 4
- Large test records: 100,000
- Algorithm measured: Quick Sort
- Runtime shown in the screenshot: 15.120 ms
- Verification result: `Sorted OK`
- Total records tested: 100,000

The program measures Quick Sort with `std::chrono` around the `quickSortWrapper()` call. After sorting, `std::is_sorted()` checks that the records follow the ordering defined by `lessBid()`—ascending amount, then ascending timestamp.

The reported 15.120 ms is the result of the displayed run, not a guaranteed runtime. It can vary with the computer, compiler settings, and system load. The source code and screenshot do not specify the compiler version or optimization flags, so those settings are not stated here.

## 3. Bug Encountered and Solution

The Top 3 output should contain only the three highest bids. The general `printBids()` function can print an additional message such as `... (4 total)` when the number of records exceeds the display limit. That message is not needed in a Top 3 section.

In the current implementation, the Selection Sort result is printed with a separate loop that outputs only the first three records (or fewer if the list contains fewer than three). This keeps the Top 3 section clear and prevents the extra total-record message from appearing there.

## 4. LLM Usage Reflection

1. Prompt: Explain why Insertion Sort is suitable for nearly sorted data.
   - Classification: Green
   - Purpose: Understand the algorithm's practical use and time complexity.

2. Prompt: Explain how the median-of-three pivot selection works in Quick Sort.
   - Classification: Green
   - Purpose: Understand pivot selection and partitioning.

3. Prompt: Review my Bubble Sort early-stop condition and identify possible edge cases.
   - Classification: Green
   - Purpose: Review the implementation and identify test cases.

## 5. Quick Sort Worst-Case Complexity

Even with median-of-three pivot selection, Quick Sort can still have a worst-case time complexity of O(n²). This can happen when the pivot repeatedly creates highly unbalanced partitions, with one partition containing almost all the elements and the other containing very few. Median-of-three is a heuristic that can reduce the likelihood of poor partitions, but it does not guarantee balanced partitions for every input arrangement.
