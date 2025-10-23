//pasted from vscode to run tests

#ifndef HEAP_H
#define HEAP_H
#include <functional>
#include <stdexcept>
#include <vector>
using namespace std;

template <typename T, typename PComparator = std::less<T> >
class Heap
{
public:
  /**
   * @brief Construct a new Heap object
   * 
   * @param m ary-ness of heap tree (default to 2)
   * @param c binary predicate function/functor that takes two items
   *          as an argument and returns a bool if the first argument has
   *          priority over the second.
   */
  Heap(int m=2, PComparator c = PComparator())
  {
    m_ary = m;
    compare = c;
  }

  /**
  * @brief Destroy the Heap object
  * 
  */
  ~Heap() {}

  /**
   * @brief Push an item to the heap
   * 
   * @param item item to heap
   */
  void push(const T& item)
  {
    items.push_back(item);
    moveUp(items.size() - 1);
  }

  /**
   * @brief Returns the top (priority) item
   * 
   * @return T const& top priority item
   * @throw std::underflow_error if the heap is empty
   */
  T const & top() const;

  /**
   * @brief Remove the top priority item
   * 
   * @throw std::underflow_error if the heap is empty
   */
  void pop();

  /**
   * @brief Returns true if the heap is empty
   * 
   */
  bool empty() const
  {
    return items.empty();
  }

  /**
   * @brief Returns size of the heap
   * 
   */
  size_t size() const
  {
    return items.size();
  }

private:
  /// Add whatever helper functions and data members you need below
  vector<T> items;
  int m_ary;
  PComparator compare;

  void moveUp(size_t index)
  {
    if(index == 0)
    {
      return;
    }

    size_t parentIndex = (index - 1) / m_ary;

    if(compare(items[index], items[parentIndex]))
    {
      T temp = items[index];
      items[index] = items[parentIndex];
      items[parentIndex] = temp;

      moveUp(parentIndex);
    }
  }

  void moveDown(size_t index)
  {
    size_t firstChild = m_ary * index + 1;
    if(firstChild >= items.size())
    {
      return;
    }

    size_t bestChild = firstChild;
    for(size_t offset = 1; offset < (size_t)m_ary; offset++)
    {
      size_t childIndex = firstChild + offset;

      if(childIndex < items.size() && compare(items[childIndex], items[bestChild]))
      {
        bestChild = childIndex;
      }
    }

    if(compare(items[bestChild], items[index]))
    {
      T temp = items[index];
      items[index] = items[bestChild];
      items[bestChild] = temp;

      moveDown(bestChild);
    }
  }
};

// We will start top() for you to handle the case of 
// calling top on an empty heap
template <typename T, typename PComparator>
T const & Heap<T,PComparator>::top() const
{
  // Here we use exceptions to handle the case of trying
  // to access the top element of an empty heap
  if(empty()){
    // ================================
    // throw the appropriate exception
    // ================================
    throw underflow_error("heap empty");
  }
  // If we get here we know the heap has at least 1 item
  // Add code to return the top element
  return items[0];
}


// We will start pop() for you to handle the case of 
// calling top on an empty heap
template <typename T, typename PComparator>
void Heap<T,PComparator>::pop()
{
  if(empty()){
    // ================================
    // throw the appropriate exception
    // ================================
    throw underflow_error("heap empty");
  }

  items[0] = items.back();
  items.pop_back();

  if(!empty())
  {
    moveDown(0);
  }
}

#endif