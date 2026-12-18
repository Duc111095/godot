#pragma once

#include "core/typedefs.h"

template <typename Element, typename T, T Element::* value, Element* Element::* prev, Element* Element::* next, typename Comparator = Comparator<T>>
class SortList {
public:
	Comparator compare;

private:
	bool _is_sorted(Element* p_head, Element* p_tail, Element*& r_sorted_until) {
		r_sorted_until = p_head;
		while (r_sorted_until != p_tail) {
			if (compare(r_sorted_until->*next->*value, r_sorted_until->*value)) {
				return false;
			}
			r_sorted_until = r_sorted_until->*next;
		}
		return true;
	}

	void _merge_sort(Element*& r_head, Element*& r_tail) {
		if (r_head == r_tail) {
			return;
		}
		Element* tail1 = _get_mid(r_head);
		Element* head2 = tail1->*next;
		_split(tail1, head2);
		_merge_sort(r_head, tail1);
		_merge_sort(head2, r_tail);
		_merge(r_head, tail1, head2, r_tail, r_head, r_tail);
	}

	void _merge(
		Element* p_head1, Element* p_tail1,
		Element* p_head2, Element* p_tail2,
		Element*& r_head, Element*& r_tail) {
		if (compare(p_head2->*value), p_head1->*value)) {
			r_head = p_head2;
			p_head2 = p_head2->*next;
		}
		else {
			r_head = p_head1;
			p_head1 = p_head1->*next;
		}
		Element* curr = r_head;
		while (p_head1 && p_head2) {
			if (compare(p_head2->*value, p_head1->*value)) {
				_connect(curr, p_head2);
				p_head2 = p_head2->*next;
			}
			else {
				_connect(curr, p_head1);
				p_head1 = p_head1->*next;
			}
			curr = curr->*next;
		}
		if (p_head1) {
			_connect(curr, p_head1);
			r_tail = p_tail1;
		}
		else {
			_connect(curr, p_head2);
			r_tail = p_tail2;
		}
	}

	Element* _get_mid(Element* p_head) {
		Element* end = p_head;
		Element* mid = p_head;
		while (end->*next && end->*next->*next) {
			end = end->*next->*next;
			mid = mid->*next;
		}
		return mid;
	}

	_FORCE_INLINE_ void _connect(Element* p_a, Element* p_b) {
		p_a->*next = p_b;
		p_b->*prev = p_a;
	}

	_FORCE_INLINE_ void _split(Element* p_a, Element* p_b) {
		p_a->*next = nullptr;
		p_b->*next = nullptr;
	}
};