#ifndef __SEQUENCE_BUFFER_HPP__
#define __SEQUENCE_BUFFER_HPP__

#include <cstdlib>
#include <iterator>

template <typename Container, size_t buf_sz = 100>
class Sequence_buffer
{
public:
    typedef std::output_iterator_tag       iterator_category;
    typedef typename Container::value_type value_type;
    typedef void                           difference_type;
    typedef void                           pointer;
    typedef void                           reference;

public:
    Sequence_buffer();
    explicit Sequence_buffer(Container& container);
    Sequence_buffer(const Sequence_buffer& rhv);
    ~Sequence_buffer();

    Sequence_buffer& operator=(const Sequence_buffer& rhv);
    Sequence_buffer& operator=(Sequence_buffer& rhv);
    Sequence_buffer& operator=(const value_type& value);
    Sequence_buffer& operator*();
    Sequence_buffer& operator++();
    Sequence_buffer& operator++(int);

    void flush();
    void push_back(const value_type& value);
    void append(const value_type* s, const std::size_t len);

private:
    void flush_impl();

private:
    Container* container_;
    value_type buffer_[buf_sz];
    std::size_t count_;
};

#include "../templates/Sequence_buffer.cpp"

template <typename Container, std::size_t buf_sz>
Sequence_buffer<Container, buf_sz>
make_sequence_buffer(Container& c)
{
    return Sequence_buffer<Container, buf_sz>(c);
}

#endif /// __SEQUENCE_BUFFER_HPP__

