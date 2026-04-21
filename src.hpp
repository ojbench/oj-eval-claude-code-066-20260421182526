#ifndef SRC_HPP
#define SRC_HPP

#include <stdexcept>
#include <initializer_list>
#include <typeinfo>
#include <utility>

namespace sjtu {

class any_ptr {
 private:
  struct Base {
    int ref_count;
    Base() : ref_count(1) {}
    virtual ~Base() {}
    virtual const std::type_info& type() const = 0;
  };

  template <typename T>
  struct Derived : public Base {
    T* data;
    Derived(T* p) : data(p) {}
    ~Derived() { delete data; }
    const std::type_info& type() const override { return typeid(T); }
  };

  Base* ptr;

 public:
  any_ptr() : ptr(nullptr) {}

  any_ptr(const any_ptr &other) : ptr(other.ptr) {
    if (ptr) {
      ptr->ref_count++;
    }
  }

  template <class T> any_ptr(T *p) : ptr(nullptr) {
    if (p) {
      ptr = new Derived<T>(p);
    }
  }

  ~any_ptr() {
    if (ptr) {
      ptr->ref_count--;
      if (ptr->ref_count == 0) {
        delete ptr;
      }
    }
  }

  any_ptr &operator=(const any_ptr &other) {
    if (this == &other) return *this;
    if (ptr) {
      ptr->ref_count--;
      if (ptr->ref_count == 0) {
        delete ptr;
      }
    }
    ptr = other.ptr;
    if (ptr) {
      ptr->ref_count++;
    }
    return *this;
  }

  template <class T> any_ptr &operator=(T *p) {
    if (ptr) {
      ptr->ref_count--;
      if (ptr->ref_count == 0) {
        delete ptr;
      }
    }
    if (p) {
      ptr = new Derived<T>(p);
    } else {
      ptr = nullptr;
    }
    return *this;
  }

  template <class T> T &unwrap() {
    if (!ptr) throw std::bad_cast();
    if (ptr->type() != typeid(T)) throw std::bad_cast();
    return *(static_cast<Derived<T>*>(ptr)->data);
  }

  template <class T> const T &unwrap() const {
    if (!ptr) throw std::bad_cast();
    if (ptr->type() != typeid(T)) throw std::bad_cast();
    return *(static_cast<Derived<T>*>(ptr)->data);
  }
};

template <class T> any_ptr make_any_ptr(const T &t) { return any_ptr(new T(t)); }

template <class T, typename... Args>
any_ptr make_any_ptr(Args&&... args) {
  return any_ptr(new T(std::forward<Args>(args)...));
}

template <class T, typename U>
any_ptr make_any_ptr(std::initializer_list<U> list) {
  return any_ptr(new T(list));
}

}  // namespace sjtu

#endif
