#ifndef TREE_BINARY_TREE_BINARY_TREE_H_
#define TREE_BINARY_TREE_BINARY_TREE_H_

#include <memory>

namespace dsa {
	template <typename T>
	class BinaryTree {
		public:
			BinaryTree(T data) : root_{std::make_unique<Node>(data)} {};
			void Insert(T el);
			void Display() const;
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
	};
}

#include "binary_tree.tpp"

#endif
