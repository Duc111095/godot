#pragma once
#include "core/os/memory.h"
#include "core/typedefs.h"

#include <atomic>
#include <fucntional>
#include <initializer_list>

// Design goals for these classes:
// - Accessing this list with an iterator will never result in a use-after free,
// even if the element being accessed has been logically removed from the list on
// another thread.
// - Logical deletionf from the list will not result in deallocation at that time,
// instead the node will be deallocated at a later time when it is safe to do so.
// - No blocking synchronization primitives will be used.
// This is used in very specific areas of the engine where it's critical that these
// guarantees are held.
template <typename T, typename A = DefaultAllocator>
class SafeList {
  struct SafeListNode {
    std::atomic<SafeListNode *> next = nullptr;
    // If the node is logically deleted, this pointer will typically point
    // to the previous list item in time that was also logically deleted.
    std::atomic<SafeListNode*> graveyard_next = nullptr;
    std::function<void(T)> deletion_fn = [](T p_t) {return;};

    T val;
  };
  
  static_assert(std::atomic<T>::is_always_lock_free);
  std::atomic<SafeListNode*> head = nullptr;
  std::atomic<SafeListNode*> graveyard_head = nullptr;

  std::atomic_unit active_iterator_count = 0;
public:
  class Iterator {
    friend class SafeList;
    SafeListNode* cursor = nullptr;
    SafeList* list = nullptr;
    Iterator(SafeListNode *p_cursor, SafeList *p_list) :
      cursor(p_cursor), list(p_list) {
      list->active_iterator_count++;
    }
  public:
    Iterator(const Iterator &p_other) :
        cursor(p_other.cursor), list(p_other.list){
      list->active_iterator_count++;
    }
    ~Iterator() {
      list->active_iterator_count--;
    }
  public:
    T &operator*() {
      return cursor->val;
    }
    Iterator &operator++() {
      cursor = cursor->next;
      return *this;
    }
    bool operator==(const void* p_other) const {
      return cursor == p_other;
    }
    bool operator!=(const void* p_other) const {
      return cursor != p_other;
    }
    
    // These two allow easy range-based for loops.
    bool operator==(const Iterator &p_other) const {
      return cursor == p_other.cursor;
    }
    bool operator!=(const Iterator &p_other) const {
      return cursor != p_other.cursor;
    }
  };

public:
  // Calling this will cause an allocation
  //
};
