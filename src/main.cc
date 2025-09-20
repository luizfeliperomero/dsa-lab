#include "list/linked_list/linked_list.h"
#include "tree/binary_search_tree/binary_search_tree.h"
#include "tree/binary_tree/binary_tree.h"
#include "graph/graph.h"
#include <print>
#include <expected>
#include <string>
#include "shared/error.h"
#include <utility>

template <typename T,typename U>
void DisplayExpected(const std::expected<T, U>& ex) {
	if(ex) {
		std::println("{}", *ex);
	} else {
		std::println("{}", ex.error());
	}
}

void LinkedListDemo() {
	std::println("======================LINKED LIST DEMO======================");
	std::println("----------- List Creation -----------");
	dsa::LinkedList<int> list;
	list.InsertBack(20);
	list.InsertBack(40);
	list.InsertBack(60);
	list.InsertBack(70);
	list.Display();
	std::println("----------- Find Element 60 -----------");
	auto expected = list.Find(60);
	DisplayExpected<size_t, dsa::Error>(expected);
	std::println("----------- Remove Element at Index 2 -----------");
	list.Remove(2);
	list.Display();
	expected = list.Find(60);
	std::println("----------- Find Element 60 -----------");
	DisplayExpected<size_t, dsa::Error>(expected);
	std::println("----------- Insert 42 at Index 2 -----------");
	list.Insert(42, 2);
	list.Display();
}

void BinarySearchTreeDemo() {
	std::println("======================BINARY SEARCH TREE DEMO======================");
	dsa::BinarySearchTree<int> bt(42, 12, 56);
	auto ex = bt.Find(56);
	DisplayExpected<size_t, dsa::Error>(ex);
	bt.Insert(43);
	bt.Insert(3);
	bt.Insert(60);
	bt.Display();
	std::println("---------------------Inverted--------------------");
	bt.Invert();
	bt.Display();
}

void BinaryTreeDemo() {
	std::println("======================BINARY TREE DEMO======================");
	auto b = dsa::BinaryTree(10);
	b.Display();
	std::println("----------------------");
	b.Insert(23);
	b.Display();
	std::println("----------------------");
	b.Insert(27);
	b.Display();
	std::println("----------------------");
	b.Insert(3);
	b.Display();
	std::println("----------------------");
	b.Insert(42);
	b.Display();
	std::println("----------------------");
	b.Insert(81);
	b.Display();
	std::println("----------------------");
}

void GraphDemo() {
	std::println("======================GRAPH DEMO======================");
	auto node1 = std::make_shared<dsa::GraphNode<int>>(1);
	auto node2 = std::make_shared<dsa::GraphNode<int>>(2);
	auto node3 = std::make_shared<dsa::GraphNode<int>>(3);
	auto node4 = std::make_shared<dsa::GraphNode<int>>(4);
	auto node5 = std::make_shared<dsa::GraphNode<int>>(5);

    node1->edges.push_back(std::pair(node2, 1));
    node1->edges.push_back(std::pair(node3, 2));
    node2->edges.push_back(std::pair(node5, 1));
    node5->edges.push_back(std::pair(node4, 5));
    node3->edges.push_back(std::pair(node4, 3));

	std::println("--------DFS Display---------");
	dsa::GraphAlgorithms<int>::Display(node1, dsa::GraphAlgorithms<int>::Algorithm::DFS);
	std::println("--------BFS Display---------");
	dsa::GraphAlgorithms<int>::Display(node1);
	std::println("--------Has Path BFS---------");
	bool r = dsa::GraphAlgorithms<int>::HasPath(node3, node1);
	std::println("{}", r);
	std::println("--------Shortest Path BFS---------");
	size_t shortest = dsa::GraphAlgorithms<int>::ShortestPath(std::pair(node1, 0), std::pair(node4, 0));
	std::println("{}", shortest);
	std::println("--------Node Count---------");
	size_t count = dsa::GraphAlgorithms<int>::NodeCount(node1);
	std::println("{}", count);
}

int main() {
	GraphDemo();
	return 0;
}
