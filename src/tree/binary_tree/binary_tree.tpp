#include "binary_tree.h"
#include <queue>
#include <print>

namespace dsa {
template <typename T>
	 void BinaryTree<T>::Insert(T el) {
		auto queue = std::queue<Node*>(); 
		if(!root_) {
			root_ = std::make_unique<Node>(el);
			return;
		}
		
		queue.push(root_.get());
		while(!queue.empty()) {
			auto current = queue.front();
			auto node_ptr = std::make_unique<Node>(el);
			if(!current->left) {
				current->left = std::move(node_ptr);
				return;
			}
			if(!current->right) {
				current->right = std::move(node_ptr);
				return;
			}

			queue.push(current->left.get());
			queue.push(current->right.get());
			queue.pop();
		}
	 }

	template <typename T>
	void BinaryTree<T>::Display() const {
		auto queue = std::queue<Node*>(); 
		
		queue.push(root_.get());
		while(!queue.empty()) {
			auto current = queue.front();
			std::println("{}", current->data);
			if(current->left) {
				queue.push(current->left.get());
			}
			if(current->right) {
				queue.push(current->right.get());
			}
			queue.pop();
		}
	}
}
