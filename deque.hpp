#ifndef SJTU_DEQUE_HPP
#define SJTU_DEQUE_HPP

#include "exceptions.hpp"
#include <cstddef>

namespace sjtu { 

template<class T>
class deque {
private:
    static const size_t BLOCK_SIZE = 512;
    T** map;
    size_t map_capacity;
    size_t map_head;
    size_t head_pos;
    size_t size_;

    size_t used_blocks() const {
        if (size_ == 0) return 0;
        return (head_pos + size_ - 1) / BLOCK_SIZE + 1;
    }

    void reallocate_map() {
        size_t new_capacity = map_capacity == 0 ? 8 : map_capacity * 2;
        T** new_map = new T*[new_capacity];
        for (size_t i = 0; i < new_capacity; ++i) new_map[i] = nullptr;
        size_t blocks = used_blocks();
        for (size_t i = 0; i < blocks; ++i) {
            new_map[i] = map[(map_head + i) % map_capacity];
            map[(map_head + i) % map_capacity] = nullptr;
        }
        for (size_t i = 0; i < map_capacity; ++i) {
            if (map[i]) {
                delete[] reinterpret_cast<char*>(map[i]);
            }
        }
        delete[] map;
        map = new_map;
        map_head = 0;
        map_capacity = new_capacity;
    }

public:
	class const_iterator;
	class iterator {
        friend class deque;
	private:
		deque* dq;
        size_t index;
        iterator(deque* dq, size_t index) : dq(dq), index(index) {}
	public:
        iterator() : dq(nullptr), index(0) {}
		iterator operator+(const int &n) const {
            if (index + n < 0 || index + n > dq->size_) throw invalid_iterator();
			return iterator(dq, index + n);
		}
		iterator operator-(const int &n) const {
            if (index - n < 0 || index - n > dq->size_) throw invalid_iterator();
			return iterator(dq, index - n);
		}
		int operator-(const iterator &rhs) const {
            if (dq != rhs.dq) throw invalid_iterator();
			return index - rhs.index;
		}
		iterator operator+=(const int &n) {
            index += n;
			return *this;
		}
		iterator operator-=(const int &n) {
            index -= n;
			return *this;
		}
		iterator operator++(int) {
            iterator tmp = *this;
            index++;
            return tmp;
        }
		iterator& operator++() {
            index++;
            return *this;
        }
		iterator operator--(int) {
            iterator tmp = *this;
            index--;
            return tmp;
        }
		iterator& operator--() {
            index--;
            return *this;
        }
		T& operator*() const {
            if (index >= dq->size_) throw invalid_iterator();
            return dq->at(index);
        }
		T* operator->() const noexcept {
            if (dq->map_capacity == 0) return nullptr;
            size_t block_idx = (dq->map_head + (dq->head_pos + index) / BLOCK_SIZE) % dq->map_capacity;
            size_t block_pos = (dq->head_pos + index) % BLOCK_SIZE;
            return &(dq->map[block_idx][block_pos]);
        }
		bool operator==(const iterator &rhs) const {
            return dq == rhs.dq && index == rhs.index;
        }
		bool operator==(const const_iterator &rhs) const {
            return dq == rhs.dq && index == rhs.index;
        }
		bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }
		bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }
	};
	class const_iterator {
        friend class deque;
	private:
		const deque* dq;
        size_t index;
        const_iterator(const deque* dq, size_t index) : dq(dq), index(index) {}
	public:
        const_iterator() : dq(nullptr), index(0) {}
        const_iterator(const iterator &other) : dq(other.dq), index(other.index) {}
		const_iterator operator+(const int &n) const {
            if (index + n < 0 || index + n > dq->size_) throw invalid_iterator();
			return const_iterator(dq, index + n);
		}
		const_iterator operator-(const int &n) const {
            if (index - n < 0 || index - n > dq->size_) throw invalid_iterator();
			return const_iterator(dq, index - n);
		}
		int operator-(const const_iterator &rhs) const {
            if (dq != rhs.dq) throw invalid_iterator();
			return index - rhs.index;
		}
		const_iterator operator+=(const int &n) {
            index += n;
			return *this;
		}
		const_iterator operator-=(const int &n) {
            index -= n;
			return *this;
		}
		const_iterator operator++(int) {
            const_iterator tmp = *this;
            index++;
            return tmp;
        }
		const_iterator& operator++() {
            index++;
            return *this;
        }
		const_iterator operator--(int) {
            const_iterator tmp = *this;
            index--;
            return tmp;
        }
		const_iterator& operator--() {
            index--;
            return *this;
        }
		const T& operator*() const {
            if (index >= dq->size_) throw invalid_iterator();
            return dq->at(index);
        }
		const T* operator->() const noexcept {
            if (dq->map_capacity == 0) return nullptr;
            size_t block_idx = (dq->map_head + (dq->head_pos + index) / BLOCK_SIZE) % dq->map_capacity;
            size_t block_pos = (dq->head_pos + index) % BLOCK_SIZE;
            return &(dq->map[block_idx][block_pos]);
        }
		bool operator==(const iterator &rhs) const {
            return dq == rhs.dq && index == rhs.index;
        }
		bool operator==(const const_iterator &rhs) const {
            return dq == rhs.dq && index == rhs.index;
        }
		bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }
		bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }
	};

	deque() : map(nullptr), map_capacity(0), map_head(0), head_pos(0), size_(0) {}
	deque(const deque &other) : map(nullptr), map_capacity(0), map_head(0), head_pos(0), size_(0) {
        for (size_t i = 0; i < other.size_; ++i) {
            push_back(other.at(i));
        }
    }
	~deque() {
        clear();
        for (size_t i = 0; i < map_capacity; ++i) {
            if (map[i]) {
                delete[] reinterpret_cast<char*>(map[i]);
            }
        }
        delete[] map;
    }
	deque &operator=(const deque &other) {
        if (this == &other) return *this;
        clear();
        for (size_t i = 0; i < other.size_; ++i) {
            push_back(other.at(i));
        }
        return *this;
    }
	T & at(const size_t &pos) {
        if (pos >= size_) throw index_out_of_bound();
        size_t block_idx = (map_head + (head_pos + pos) / BLOCK_SIZE) % map_capacity;
        size_t block_pos = (head_pos + pos) % BLOCK_SIZE;
        return map[block_idx][block_pos];
	}
	const T & at(const size_t &pos) const {
        if (pos >= size_) throw index_out_of_bound();
        size_t block_idx = (map_head + (head_pos + pos) / BLOCK_SIZE) % map_capacity;
        size_t block_pos = (head_pos + pos) % BLOCK_SIZE;
        return map[block_idx][block_pos];
	}
	T & operator[](const size_t &pos) {
        return at(pos);
    }
	const T & operator[](const size_t &pos) const {
        return at(pos);
    }
	const T & front() const {
        if (size_ == 0) throw container_is_empty();
        return at(0);
    }
	const T & back() const {
        if (size_ == 0) throw container_is_empty();
        return at(size_ - 1);
    }
	iterator begin() {
        return iterator(this, 0);
    }
	const_iterator cbegin() const {
        return const_iterator(this, 0);
    }
	iterator end() {
        return iterator(this, size_);
    }
	const_iterator cend() const {
        return const_iterator(this, size_);
    }
	bool empty() const {
        return size_ == 0;
    }
	size_t size() const {
        return size_;
    }
	void clear() {
        while (size_ > 0) pop_back();
    }
	iterator insert(iterator pos, const T &value) {
        if (pos.dq != this || pos.index > size_) throw invalid_iterator();
        size_t idx = pos.index;
        if (idx == 0) {
            push_front(value);
            return iterator(this, 0);
        }
        if (idx == size_) {
            push_back(value);
            return iterator(this, size_ - 1);
        }
        T copy = value;
        push_back(back());
        for (size_t i = size_ - 2; i > idx; --i) {
            at(i) = at(i - 1);
        }
        at(idx) = copy;
        return iterator(this, idx);
	}
	iterator erase(iterator pos) {
        if (pos.dq != this || pos.index >= size_) throw invalid_iterator();
        size_t idx = pos.index;
        if (idx == 0) {
            pop_front();
            return iterator(this, 0);
        }
        if (idx == size_ - 1) {
            pop_back();
            return iterator(this, size_);
        }
        for (size_t i = idx; i < size_ - 1; ++i) {
            at(i) = at(i + 1);
        }
        pop_back();
        return iterator(this, idx);
	}
	void push_back(const T &value) {
        if (size_ == 0) {
            if (map_capacity == 0) reallocate_map();
            map_head = 0;
            head_pos = 0;
            if (!map[0]) map[0] = reinterpret_cast<T*>(new char[BLOCK_SIZE * sizeof(T)]);
            new (map[0]) T(value);
            size_ = 1;
            return;
        }
        size_t tail_block_idx = (head_pos + size_) / BLOCK_SIZE;
        size_t tail_pos = (head_pos + size_) % BLOCK_SIZE;
        if (tail_block_idx >= used_blocks()) {
            if (used_blocks() == map_capacity) {
                reallocate_map();
            }
            size_t new_block_idx = (map_head + used_blocks()) % map_capacity;
            if (!map[new_block_idx]) {
                map[new_block_idx] = reinterpret_cast<T*>(new char[BLOCK_SIZE * sizeof(T)]);
            }
        }
        size_t actual_block = (map_head + (head_pos + size_) / BLOCK_SIZE) % map_capacity;
        new (map[actual_block] + tail_pos) T(value);
        size_++;
    }
	void pop_back() {
        if (size_ == 0) throw container_is_empty();
        size_t tail_block = (map_head + (head_pos + size_ - 1) / BLOCK_SIZE) % map_capacity;
        size_t tail_pos = (head_pos + size_ - 1) % BLOCK_SIZE;
        (map[tail_block] + tail_pos)->~T();
        size_--;
    }
	void push_front(const T &value) {
        if (size_ == 0) {
            if (map_capacity == 0) reallocate_map();
            map_head = 0;
            head_pos = BLOCK_SIZE - 1;
            if (!map[0]) map[0] = reinterpret_cast<T*>(new char[BLOCK_SIZE * sizeof(T)]);
            new (map[0] + head_pos) T(value);
            size_ = 1;
            return;
        }
        if (head_pos == 0) {
            if (used_blocks() == map_capacity) {
                reallocate_map();
            }
            map_head = (map_head + map_capacity - 1) % map_capacity;
            if (!map[map_head]) {
                map[map_head] = reinterpret_cast<T*>(new char[BLOCK_SIZE * sizeof(T)]);
            }
            head_pos = BLOCK_SIZE - 1;
        } else {
            head_pos--;
        }
        new (map[map_head] + head_pos) T(value);
        size_++;
    }
	void pop_front() {
        if (size_ == 0) throw container_is_empty();
        (map[map_head] + head_pos)->~T();
        head_pos++;
        if (head_pos == BLOCK_SIZE) {
            head_pos = 0;
            map_head = (map_head + 1) % map_capacity;
        }
        size_--;
    }
};

}

#endif