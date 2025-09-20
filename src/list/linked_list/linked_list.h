#ifndef LIST_LINKED_LIST_LINKED_LIST_H_
#define LIST_LINKED_LIST_LINKED_LIST_H_

#include <memory>
#include <expected>
#include <string>
#include "shared/error.h"

namespace dsa {
	template <typename T>
	class LinkedList {
		public:
			LinkedList() : head_(nullptr){}
			[[nodiscard]] std::expected<void, Error> Insert(T el, size_t target_index);
			void InsertBack(const T& el);
			void Display() const noexcept;
			[[nodiscard]] std::expected<void, Error> Remove(size_t target_index) noexcept;
			[[nodiscard]] std::expected<size_t, Error> Find(const T& el) const noexcept;
		private:
			struct Node {
				T data;
				std::unique_ptr<Node> next;

				Node(T data, std::unique_ptr<Node> next = nullptr)
					: data{data}, next{std::move(next)} {}
			};
			std::unique_ptr<Node> head_;
	};
}
#include "linked_list.tpp"

#endif
