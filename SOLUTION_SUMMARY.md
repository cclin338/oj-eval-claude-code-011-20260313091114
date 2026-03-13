# OJBench Problem 011 - Solution Summary

## Problem Information
- **ACMOJ Problem ID**: 2623
- **Problem Title**: STLite Priority Queue
- **Submission Limit**: 2 attempts

## Solution Approach

### Key Requirements
1. Implement a priority_queue container similar to std::priority_queue
2. **O(log n) merge complexity** - This is the critical constraint
3. Exception safety when Compare function throws exceptions
4. Memory leak prevention
5. All standard priority queue operations

### Implementation Strategy

I chose to implement a **Leftist Heap** data structure for the following reasons:

1. **Mergeable Heap Property**: Leftist heaps naturally support O(log n) merge operations
2. **Simplicity**: Simpler to implement correctly compared to Fibonacci heaps
3. **Performance**: Good practical performance for all operations
4. **Exception Safety**: Easy to implement rollback mechanisms

### Data Structure Details

**Leftist Heap Properties:**
- Each node maintains a "null path length" (npl) value
- The leftist property: npl(left) ≥ npl(right) for every node
- Always merge on the right spine (which is guaranteed to be O(log n))
- After merge, swap children if needed to maintain leftist property

**Time Complexities:**
- `push`: O(log n)
- `pop`: O(log n)
- `top`: O(1)
- `merge`: O(log n) ✓
- `size`: O(1)
- `empty`: O(1)

### Exception Safety Implementation

When the Compare function throws an exception:
1. Save the original state before the operation
2. If exception occurs during merge, restore both queues to original state
3. Throw `runtime_error` to signal the failure
4. All dynamically allocated memory is properly cleaned up

## Test Results

### First Submission (ID: 752484)
**Result**: ✅ **Accepted - 100/100 points**

All test groups passed:
- Group 1 (one): ✓ 10/10
- Group 2 (two): ✓ 10/10
- Group 3 (three): ✓ 10/10
- Group 4 (four): ✓ 10/10
- Group 5 (five): ✓ 10/10 (merge test)
- Group 6 (one.memcheck): ✓ 10/10
- Group 7 (two.memcheck): ✓ 10/10
- Group 8 (three.memcheck): ✓ 10/10
- Group 9 (four.memcheck): ✓ 10/10
- Group 10 (five.memcheck): ✓ 10/10

**Performance Metrics:**
- Total time: 11.99 seconds
- Max memory: 242 MB
- All tests completed within time and memory limits
- No memory leaks detected

## Key Implementation Details

1. **Node Structure**: Contains data, left/right pointers, and npl value
2. **Deep Copy**: Recursive tree copying for copy constructor and assignment
3. **Memory Management**: Recursive tree deletion in destructor
4. **Merge Algorithm**:
   - Compare roots, make larger one the new root
   - Recursively merge smaller root with right subtree
   - Swap children if leftist property violated
   - Update npl values
5. **Exception Handling**: State preservation and rollback on Compare exceptions

## Submissions Used: 1/2

Successfully achieved perfect score on first attempt!

## Files Modified
- `src/priority_queue.hpp` - Main implementation
- `submit_acmoj/acmoj_client.py` - Fixed missing submit_code method

## Conclusion

The leftist heap implementation successfully meets all requirements:
- ✅ O(log n) merge complexity
- ✅ Exception safety with proper rollback
- ✅ No memory leaks
- ✅ All operations working correctly
- ✅ 100/100 score on first submission
