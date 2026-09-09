#include "ulliststr.h"

#include <cstddef>
#include <stdexcept>

ULListStr::ULListStr() {
  head_ = NULL;
  tail_ = NULL;
  size_ = 0;
}

ULListStr::~ULListStr() { clear(); }

bool ULListStr::empty() const { return size_ == 0; }

size_t ULListStr::size() const { return size_; }

// WRITE YOUR CODE HERE

void ULListStr::set(size_t loc, const std::string& val) {
  std::string* ptr = getValAtLoc(loc);
  if (ptr == NULL) {
    throw std::invalid_argument("Bad location");
  }
  *ptr = val;
}

std::string& ULListStr::get(size_t loc) {
  std::string* ptr = getValAtLoc(loc);
  if (ptr == NULL) {
    throw std::invalid_argument("Bad location");
  }
  return *ptr;
}

std::string const& ULListStr::get(size_t loc) const {
  std::string* ptr = getValAtLoc(loc);
  if (ptr == NULL) {
    throw std::invalid_argument("Bad location");
  }
  return *ptr;
}

void ULListStr::clear() {
  while (head_ != NULL) {
    Item* temp = head_->next;
    delete head_;
    head_ = temp;
  }
  tail_ = NULL;
  size_ = 0;
}

void ULListStr::push_back(const std::string& val) {
  // Empty list
  if (head_ == nullptr) {
    head_ = tail_ = new Item();

    head_->val[0] = val;
    head_->last = 1;
    size_++;

    return;
  }

  // More room
  if (tail_->last < ARRSIZE) {
    tail_->val[tail_->last] = val;
    tail_->last++;
    size_++;

    return;
  }

  // Full array

  Item* tempTail = new Item();
  tempTail->prev = tail_;
  tail_->next = tempTail;
  tail_ = tempTail;
  tail_->val[0] = val;
  tail_->last = 1;
  size_++;
}

void ULListStr::pop_back() {
  if (size_ == 0) {
    return;
  }

  // If the last item is left
  if (tail_->first + 1 == tail_->last) {
    Item* previous = tail_->prev;

    delete tail_;
    tail_ = previous;
    size_--;

    if (size_ == 0) {
      head_ = nullptr;
    } else {
      tail_->next = nullptr;
    }
    return;
  }

  tail_->last--;
  size_--;
}

void ULListStr::push_front(const std::string& val) {
  // Empty list
  if (head_ == nullptr) {
    head_ = tail_ = new Item();

    head_->val[0] = val;
    head_->last = 1;
    size_++;

    return;
  }

  // Room in the front
  if (head_->first != 0) {
    head_->first--;
    head_->val[head_->first] = val;
    size_++;

    return;
  }

  // No room
  Item* tempHead = new Item();
  tempHead->next = head_;
  head_->prev = tempHead;
  head_ = tempHead;
  head_->val[0] = val;
  head_->last = 1;
  size_++;
}

void ULListStr::pop_front() {
  if (size_ == 0) {
    return;
  }

  // If theres one item left
  if (head_->first + 1 == head_->last) {
    Item* next = head_->next;

    delete head_;
    head_ = next;
    size_--;

    if (size_ == 0) {
      head_ = nullptr;
    } else {
      head_->prev = nullptr;
    }
    return;
  }

  head_->first++;
  size_--;
}

std::string const& ULListStr::back() const { return *getValAtLoc(size_ - 1); }

std::string const& ULListStr::front() const { return *getValAtLoc(0); }

std::string* ULListStr::getValAtLoc(size_t loc) const {
  if (size_ == 0 || loc > size_) {
    return NULL;
  }

  size_t counter = 0;

  Item* cur = head_;

  while (cur) {
    for (int i = cur->first; i < cur->last; i++) {
      if (counter == loc) {
        return &cur->val[i];
      }
      counter++;
    }
    cur = cur->next;
  }
}
