# PA3 Reflection

## 1. The `[]` Trap

Using `index[name]` with a missing name would automatically add that name to the `unordered_map` with the value `0`.

For example:

```text
"Zed" -> 0
```

The program would treat Zed as vertex `0`, which is Ava, instead of displaying an error. The index would also contain more names than the graph.

In `bad_network.txt`, `"Zoe"` would be treated as Ava. This could cause the program to report an incorrect friendship error instead of:

```text
Error: Zoe is not in the network.
```

The `count` and `at` functions are safer because they only search and do not insert missing names.

## 2. Two Shortest Paths

My program prints:

```text
Kai -> Luz -> Milo -> Nia
```

Another shortest path is:

```text
Kai -> Jade -> Milo -> Nia
```

Both paths have three friendships.

Neighbors are added to the front of the linked list. Because of the order in the file, Kai’s neighbors are stored as:

```text
Luz -> Jade
```

BFS visits Luz first, so Luz reaches Milo and becomes Milo’s parent. When Jade reaches Milo, Milo has already been visited. The path is reconstructed using the `parent` array, so the program prints the path through Luz.

## 3. BFS or DFS

BFS explores a graph one level at a time. It visits people one friendship away, then two friendships away, and so on. Therefore, the first path it finds is always the shortest path.

DFS follows one path as far as possible before backtracking. It may find a longer path first.

For example, if Ann is directly connected to Dee but also connected through Bo and Cy, DFS might find:

```text
Ann -> Bo -> Cy -> Dee
```

BFS would find the shorter path:

```text
Ann -> Dee
```

## 4. Big O

### `degreesOfSeparation`

The complexity is:

```text
O(V + E)
```

BFS visits each person once and checks each friendship. Creating the `parent` and `dist` arrays takes `O(V)` time.

### `load`

The average-case complexity is:

```text
O(P + F)
```

Each person and friendship requires average `O(1)` hash-map operations. However, checking for duplicate friendships depends on the length of a person’s friendship list.

If all names landed in the same hash bucket, lookups could take `O(P)` time. The total complexity could become:

```text
O(P² + P × F)
```

## 5. Double Pointers

Both `adj` and `choices` are pointers to arrays of pointers. The arrays are created with `new[]` and must be freed with `delete[]`.

Each `adj` slot points to the beginning of a linked list of friends:

```text
adj[v] -> friend 1 -> friend 2 -> friend 3
```

The `adj` array has one slot per possible person, so it is sized by `capacity`. Friendships are stored as linked-list nodes, allowing each person to have multiple friends without needing a separate array slot for every friendship.

## 6. My Network

My network represents a company with 19 people in four departments:

- Sales
- Marketing
- Operations
- Management

Each department is a separate friend group with no connections between departments.

The longest path is:

```text
Avery -> Blake -> Carmen -> Dev -> Esme
```

This path has four friendships.

### What I Did Not Expect

Avery and Maya are not connected, meaning the CEO has no path to anyone in Sales.

The friend groups match the departments because I designed them that way. Adding friendships between departments would combine the groups.

Management had few useful suggestions. Maya’s only suggestion was Pia, who had one mutual friend through Omar.

Carmen was listed as having the most friends, with three. Several others also had three friends, but the program keeps Carmen because she appears first. It only replaces the result when someone has strictly more friends.

## Hash Report

Hash Report
The hash reports were run on macOS using libc++, so the bucket counts may differ from the Linux example in the assignment.
Sample Network
Names: 17
Buckets: 23
Load factor: 0.73913
Longest chain: 3

My Network
Names: 19
Buckets: 23
Load factor: 0.826087
Longest chain: 4

When Does the Bucket Count Change?
I added new people to a copy of my_network.txt one at a time. The bucket count stayed at 23 until the number of names reached 24.
Names	Buckets	Load Factor
Before	23	23	1.0
After	24	47	0.510638


The bucket count changed after adding five extra people. The map allows a maximum load factor of 1.0. When the 24th name was added, the load factor would have exceeded 1.0, so the map created more buckets and rehashed the names.

Rehashing places each name into a new bucket. This temporarily takes O(n) time, but it keeps the chains short and allows lookups to remain O(1) on average.Hash Report
The hash reports were run on macOS using libc++, so the bucket counts may differ from the Linux example in the assignment.
Sample Network
Names: 17
Buckets: 23
Load factor: 0.73913
Longest chain: 3

My Network
Names: 19
Buckets: 23
Load factor: 0.826087
Longest chain: 4

When Does the Bucket Count Change?
I added new people to a copy of my_network.txt one at a time. The bucket count stayed at 23 until the number of names reached 24.
Names	Buckets	Load Factor
Before	23	23	1.0
After	24	47	0.510638


The bucket count changed after adding five extra people. The map allows a maximum load factor of 1.0. When the 24th name was added, the load factor would have exceeded 1.0, so the map created more buckets and rehashed the names.

Rehashing places each name into a new bucket. This temporarily takes O(n) time, but it keeps the chains short and allows lookups to remain O(1) on average.