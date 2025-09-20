#ifndef TREE_BINARY_SEARCH_TREE_BINARY_SEARCH_TREE_
#define TREE_BINARY_SEARCH_TREE_BINARY_SEARCH_TREE_

#include <memory>
#include <expected>
#include <string>
#include "shared/error.h"

namespace dsa {
	template <typename T>
	class BinarySearchTree {
		private:
			struct Node {
				T data;
				std::unique_ptr<Node> left;
				std::unique_ptr<Node> right;

				Node(T data, 
					std::unique_ptr<Node> left = nullptr,
					std::unique_ptr<Node> right = nullptr)
					: data{data}, left{std::move(left)}, right{std::move(right)} {}
			};
			std::unique_ptr<Node> root_;
		public:
			BinarySearchTree(T root) : root_{std::make_unique<Node>(root)} {};
			BinarySearchTree(T root, T left, T right) : root_{std::make_unique<Node>(root)}{
				if(left >= root || right < root) throw;
				root_->left = std::make_unique<Node>(left);
				root_->right = std::make_unique<Node>(right);
			};
			[[nodiscard]] std::expected<size_t, Error> Find(const T& target);
			void Insert(T el);
			void Display() const;
			void Invert(Node* root = nullptr);
	};
}

#include "binary_search_tree.tpp"

#endif
