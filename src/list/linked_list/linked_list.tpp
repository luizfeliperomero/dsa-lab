#include "linked_list.h"
#include <memory>
#include <print>
#include <expected>
#include <string>
#include "../../shared/error.h"

namespace dsa {
	template <typename T>
	void LinkedList<T>::InsertBack(const T& el) {
		if(!head_) {
			head_ = std::make_unique<Node>(std::move(el));
			return;
		}
		auto current = head_.get();
		while(current->next) {
			current = current->next.get();
		}

		current->next = std::make_unique<Node>(std::move(el));
	}

	template <typename T>
	void LinkedList<T>::Display() const noexcept {
		auto current = head_.get();
		while(current) {
			if(current->next == nullptr) {
				std::print("{}\n", current->data);	
			} else {
				std::print("{} -> ", current->data);	
			}
			current = current->next.get();
		}
	}

	template <typename T>
	[[nodiscard]] std::expected<size_t, Error> LinkedList<T>::Find(const T& el) const noexcept {
		auto current = head_.get();
		size_t index = 0;
		while(current) {
			if(current->data == el) {
				return index;
			}
			current = current->next.get();
			index++;
		}
		return std::unexpected(Error::kNotFound);	
	}

	template <typename T>
	[[nodiscard]] std::expected<void, Error> LinkedList<T>::Remove(size_t target_index) noexcept {
		if(!head_) {
			return std::unexpected(Error::kNotFound);
		}
		auto current = head_.get();
		size_t index = 0;
		while(current) {
			if(index + 1 == target_index) {
				auto new_next = std::move(current->next->next);
				current->next = std::move(new_next);
				return {};
			}
			index++;
			current = current->next.get();
		}
		return std::unexpected(Error::kNotFound);
	}

	template <typename T>
	[[nodiscard]] std::expected<void, Error> LinkedList<T>::Insert(T el, size_t target_index) {
		if(target_index == 0) {
			head_ = std::make_unique<Node>(el, std::move(head_));
			return {};
		}
		auto current = head_.get();
		size_t index = 0;
		while(current) {
			if(index + 1 == target_index) {
				auto temp = std::move(current->next);			
				current->next = std::make_unique<Node>(el, std::move(temp));
				return {};
			}
			index++;
			current = current->next.get();
		}
		return std::unexpected(Error::kInvalidIndex);
	}
}
