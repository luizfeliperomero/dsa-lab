#include <expected>
#include <string>
#include "shared/error.h"
#include <stack>
#include <print>
#include <algorithm>

namespace dsa {
	template <typename T>
	[[nodiscard]] std::expected<size_t, Error> BinarySearchTree<T>::Find(const T& target) {
		size_t depth{0};
		auto current = root_.get();

		while(current) {
			T current_data = current->data;	
			if(target == current_data) return depth;
			if(target < current_data) {
				current = current->left.get();
			} else {
				current = current->right.get();
			}
			depth++;
		}

		return std::unexpected(Error::kNotFound);
	}

	template <typename T>
	void BinarySearchTree<T>::Insert(T el) {
		if (!root_) {
			root_ = std::make_unique<Node>(el);
			return;
		}

		auto current = root_.get();
		while (true) {
			if (el < current->data) {
				if (!current->left) {
					current->left = std::make_unique<Node>(el);
					return;
				}
				current = current->left.get();
			} else if (el >= current->data) {
				if (!current->right) {
					current->right = std::make_unique<Node>(el);
					return;
				}
				current = current->right.get();
			} else {
				return;
			}
		}
	}

	template <typename T>
	void BinarySearchTree<T>::Display() const {
		if(!root_) return;
		auto stack = std::stack<Node*>();
		stack.push(root_.get());
		while(!stack.empty()) {
			auto current = stack.top();
			stack.pop();
			std::println("{}", current->data);
			if(current->right) {
				stack.push(current->right.get());
			}
			if(current->left) {
				stack.push(current->left.get());
			}
		}
	}

	template<typename T>
	void BinarySearchTree<T>::Invert(Node* root)  {
		if(!root) root = root_.get();
		if(!root) return;
		std::swap(root->left, root->right);
		if(root->left) Invert(root->left.get());
		if(root->right) Invert(root->right.get());
	}
}
