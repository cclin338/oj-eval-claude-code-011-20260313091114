#ifndef SJTU_PRIORITY_QUEUE_HPP
#define SJTU_PRIORITY_QUEUE_HPP

#include <cstddef>
#include <functional>
#include "exceptions.hpp"

namespace sjtu {
/**
 * @brief a container like std::priority_queue which is a heap internal.
 * **Exception Safety**: The `Compare` operation might throw exceptions for certain data.
 * In such cases, any ongoing operation should be terminated, and the priority queue should be restored to its original state before the operation began.
 */
template<typename T, class Compare = std::less<T>>
class priority_queue {
private:
	struct Node {
		T data;
		Node* left;
		Node* right;
		int npl; // null path length for leftist heap property

		Node(const T& val) : data(val), left(nullptr), right(nullptr), npl(0) {}
	};

	Node* root;
	size_t count;
	Compare cmp;

	// Deep copy a tree
	Node* copyTree(Node* node) {
		if (node == nullptr) return nullptr;
		Node* newNode = new Node(node->data);
		newNode->npl = node->npl;
		try {
			newNode->left = copyTree(node->left);
			try {
				newNode->right = copyTree(node->right);
			} catch (...) {
				deleteTree(newNode->left);
				delete newNode;
				throw;
			}
		} catch (...) {
			delete newNode;
			throw;
		}
		return newNode;
	}

	// Delete entire tree
	void deleteTree(Node* node) {
		if (node == nullptr) return;
		deleteTree(node->left);
		deleteTree(node->right);
		delete node;
	}

	// Merge two leftist heaps - returns the merged root
	Node* mergeNodes(Node* h1, Node* h2) {
		if (h1 == nullptr) return h2;
		if (h2 == nullptr) return h1;

		// Ensure h1 has higher priority (for max heap with std::less, larger value is higher priority)
		if (cmp(h1->data, h2->data)) {
			// h1 < h2, so h2 should be root for max heap
			Node* temp = h1;
			h1 = h2;
			h2 = temp;
		}

		// Merge h2 with right subtree of h1
		h1->right = mergeNodes(h1->right, h2);

		// Maintain leftist property: left subtree must have >= npl than right
		if (h1->left == nullptr ||
		    (h1->right != nullptr && h1->left->npl < h1->right->npl)) {
			Node* temp = h1->left;
			h1->left = h1->right;
			h1->right = temp;
		}

		// Update npl
		if (h1->right == nullptr) {
			h1->npl = 0;
		} else {
			h1->npl = h1->right->npl + 1;
		}

		return h1;
	}

public:
	/**
	 * @brief default constructor
	 */
	priority_queue() : root(nullptr), count(0), cmp(Compare()) {}

	/**
	 * @brief copy constructor
	 * @param other the priority_queue to be copied
	 */
	priority_queue(const priority_queue &other) : root(nullptr), count(0), cmp(other.cmp) {
		root = copyTree(other.root);
		count = other.count;
	}

	/**
	 * @brief deconstructor
	 */
	~priority_queue() {
		deleteTree(root);
	}

	/**
	 * @brief Assignment operator
	 * @param other the priority_queue to be assigned from
	 * @return a reference to this priority_queue after assignment
	 */
	priority_queue &operator=(const priority_queue &other) {
		if (this == &other) return *this;

		// Copy other's tree
		Node* newRoot = copyTree(other.root);

		// Delete current tree
		deleteTree(root);

		// Update members
		root = newRoot;
		count = other.count;
		cmp = other.cmp;

		return *this;
	}

	/**
	 * @brief get the top element of the priority queue.
	 * @return a reference of the top element.
	 * @throws container_is_empty if empty() returns true
	 */
	const T & top() const {
		if (empty()) {
			throw container_is_empty();
		}
		return root->data;
	}

	/**
	 * @brief push new element to the priority queue.
	 * @param e the element to be pushed
	 */
	void push(const T &e) {
		Node* newNode = new Node(e);

		try {
			root = mergeNodes(root, newNode);
			count++;
		} catch (...) {
			// If merge threw an exception (from cmp), need to restore state
			delete newNode;
			throw runtime_error();
		}
	}

	/**
	 * @brief delete the top element from the priority queue.
	 * @throws container_is_empty if empty() returns true
	 */
	void pop() {
		if (empty()) {
			throw container_is_empty();
		}

		Node* oldRoot = root;
		try {
			root = mergeNodes(root->left, root->right);
			count--;
			delete oldRoot;
		} catch (...) {
			// If merge threw exception, restore state
			root = oldRoot;
			throw runtime_error();
		}
	}

	/**
	 * @brief return the number of elements in the priority queue.
	 * @return the number of elements.
	 */
	size_t size() const {
		return count;
	}

	/**
	 * @brief check if the container is empty.
	 * @return true if it is empty, false otherwise.
	 */
	bool empty() const {
		return count == 0;
	}

	/**
	 * @brief merge another priority_queue into this one.
	 * The other priority_queue will be cleared after merging.
	 * The complexity is at most O(logn).
	 * @param other the priority_queue to be merged.
	 */
	void merge(priority_queue &other) {
		if (this == &other) return;

		// Save state in case of exception
		Node* oldRoot = root;
		Node* oldOtherRoot = other.root;
		size_t oldCount = count;
		size_t oldOtherCount = other.count;

		try {
			root = mergeNodes(root, other.root);
			count += other.count;
			other.root = nullptr;
			other.count = 0;
		} catch (...) {
			// Restore both queues to original state
			root = oldRoot;
			other.root = oldOtherRoot;
			count = oldCount;
			other.count = oldOtherCount;
			throw runtime_error();
		}
	}
};

}

#endif
