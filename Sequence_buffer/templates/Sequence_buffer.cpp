#ifndef __SEQUENCE_BUFFER_CPP__
#define __SEQUENCE_BUFFER_CPP__

#include "../headers/Sequence_buffer.hpp"

template <typename Container, size_t buf_sz>
Sequence_buffer<Container, buf_sz>::Sequence_buffer()
    : container_(NULL)
    , count_(0)
{}

template <typename Container, size_t buf_sz>
Sequence_buffer<Container, buf_sz>::Sequence_buffer(Container& container)
    : container_(&container)
    , count_(0)
{}

template <typename Container, size_t buf_sz>
Sequence_buffer<Container, buf_sz>::Sequence_buffer(const Sequence_buffer& rhv)
    : container_(rhv.container_)
    , count_(rhv.count_)
{
    for (size_t i = 0; i < count_; ++i) {
        buffer_[i] = rhv.buffer_[i];
    }
}

template <typename Container, size_t buf_sz>
Sequence_buffer<Container, buf_sz>::~Sequence_buffer()
{
    flush();
}

template <typename Container, size_t buf_sz>
Sequence_buffer<Container, buf_sz>&
Sequence_buffer<Container, buf_sz>::operator=(const Sequence_buffer& rhv)
{
    if (this != &rhv) {
        flush();
        container_ = rhv.container_;
        count_ = rhv.count_;
        for (std::size_t i = 0; i < count_; ++i) {
            buffer_[i] = rhv.buffer_[i];
        }
    }
    return *this;
}

template <typename Container, size_t buf_sz>
Sequence_buffer<Container, buf_sz>&
Sequence_buffer<Container, buf_sz>::operator=(Sequence_buffer& rhv)
{
    if (this != &rhv) {
        flush();
        container_ = rhv.container_;
        count_ = rhv.count_;
        for (std::size_t i = 0; i < count_; ++i) {
            buffer_[i] = rhv.buffer_[i];
        }
    }
    return *this;
}

template <typename Container, size_t buf_sz>
Sequence_buffer<Container, buf_sz>&
Sequence_buffer<Container, buf_sz>::operator=(const value_type& value)
{
    buffer_[count_++] = value;
    if (count_ >= buf_sz) {
        flush();
    }
    return *this;
}

template <typename Container, size_t buf_sz>
Sequence_buffer<Container, buf_sz>&
Sequence_buffer<Container, buf_sz>::operator*()
{
    return *this;
}

template <typename Container, size_t buf_sz>
Sequence_buffer<Container, buf_sz>&
Sequence_buffer<Container, buf_sz>::operator++()
{
    return *this;
}

template <typename Container, size_t buf_sz>
Sequence_buffer<Container, buf_sz>&
Sequence_buffer<Container, buf_sz>::operator++(int)
{
    return *this;
}

template <typename Container, size_t buf_sz>
void
Sequence_buffer<Container, buf_sz>::flush()
{
    flush_impl();
}

template <typename Container, size_t buf_sz>
void
Sequence_buffer<Container, buf_sz>::push_back(const value_type& value)
{
    *this = value;
}

template <typename Container, size_t buf_sz>
void
Sequence_buffer<Container, buf_sz>::append(const value_type* s, const std::size_t len)
{
    flush();
    
    if (len >= buf_sz) {
        container_->append(s, s + len);
        return;
    } 
    for (std::size_t i = 0; i < len; ++i) {
        buffer_[count_++] = s[i];
        if (count_ >= buf_sz) {
            flush();
        }
    }
}

template <typename Container, size_t buf_sz>
void
Sequence_buffer<Container, buf_sz>::flush_impl()
{
    if (count_ > 0) {
        container_->append(buffer_, buffer_ + count_);
        count_ = 0;
    }
}

#endif /// __SEQUENCE_BUFFER_CPP__

