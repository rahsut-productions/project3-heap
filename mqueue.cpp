// CMSC 341 - Fall 2024 - Project 3
#include "mqueue.h"
MQueue::MQueue(prifn_t priFn, HEAPTYPE heapType, STRUCTURE structure)
{
  m_priorFunc = priFn;
  m_heapType = heapType;
  m_structure = structure;
  m_heap = nullptr;
  m_size = 0;

}
MQueue::~MQueue()
{
  clear();
}

void MQueue::clear() {
  // this check if so to avoid segfaults
  if (m_heap != nullptr) {
    clearAll(m_heap);
  }
  m_heap = nullptr;
  m_size = 0;

}

// basically a bst deletion
void MQueue::clearAll(Node *currNode){
  if (m_heap == nullptr) {
    return;
  }
  if (currNode != nullptr) {
    if (currNode->m_left != nullptr) {
      clearAll(currNode->m_left);
    }
    if (currNode->m_right != nullptr) {
      clearAll(currNode->m_right);
    }

    delete currNode;
  }
}

// deep copy constructor
MQueue::MQueue(const MQueue& rhs)
{
  clear();
  m_heapType = rhs.m_heapType;
  m_priorFunc = rhs.m_priorFunc;
  m_size = rhs.m_size;
  m_structure = rhs.m_structure;
  // don't try to copy nodes if nullptr
  if (rhs.m_heap == nullptr) {
    return;
  }
  m_heap = copyHelper(rhs.m_heap);


  
}

// assignment operator
MQueue& MQueue::operator=(const MQueue& rhs) {
   if (this != &rhs){
      clear();
      // copy the type 
      m_heap = rhs.m_heap;
      m_heapType = rhs.m_heapType;
      m_priorFunc = rhs.m_priorFunc;
      m_size = rhs.m_size;
      m_structure = rhs.m_structure;
      // makes sure everything, when copied over,
      // conects to m_root
      if (rhs.m_heap != nullptr) {
        m_heap = copyHelper(rhs.m_heap);
      }
  }
  return *this;
}

Node* MQueue::copyHelper(Node* currNode){
  // base case: no robot
  if (!currNode){
    return nullptr;
  }

  // gets data from each node
  Node *newNode = new Node(*currNode);

  // this is for linking the robots together
  newNode->m_left = copyHelper(currNode->m_left);
  newNode->m_right = copyHelper(currNode->m_right);

  return newNode;

}
void MQueue::mergeWithQueue(MQueue& rhs) {
  if (this == &rhs) {
    return;
  }

  // Two heaps can only be merged if they
  // have the same priority function and they
  // are of the same data structure. 
  if (rhs.m_heapType != m_heapType){
    throw std::domain_error("Error: The heap types are not the same. ");
  } 

  if (rhs.m_priorFunc != m_priorFunc){
    throw std::domain_error("Error: Priority functions aren't the same.");
  }

  if (m_heap != nullptr) {
    clear();
  }

  m_size = 0;

  // merge the two queues (mergeLeft function handles this)
  m_heap = mergeLeft(m_heap, rhs.m_heap);
  rhs.m_heap = nullptr;

}

// code provided by professor
Node* MQueue::mergeLeft(Node *h1, Node *h2){
  if (h1 == nullptr){
    return h2;
  } else if (h2 == nullptr) {
    return h1;
  } else if (((m_priorFunc)(h1->m_order) <= (m_priorFunc)(h2->m_order)) and m_heapType == MINHEAP){
    return merge1(h1, h2);
  } else if (((m_priorFunc)(h1->m_order) >= (m_priorFunc)(h2->m_order)) and m_heapType == MAXHEAP){
    return merge1(h1, h2);
  } else {
    return merge1(h2, h1);
  }
}

// code provided by professor
Node* MQueue::merge1(Node *h1, Node *h2){
  if (h1 == nullptr) {
    return h2;
  }
  if (h2 == nullptr) {
    return h1;
  }

  // we only want this for skew heap
  if (m_structure == SKEW){
    /*if the type is a min heap, and h1 (in this case, the root) is greater than 
    the new node (in this case h2), then we rotate and set that new node
    as the root (as the smallest should be root); similar logic for max heap */
    if ((m_heapType == MINHEAP and (m_priorFunc)(h1->m_order) > (m_priorFunc)(h2->m_order))
    or (m_heapType == MAXHEAP and (m_priorFunc)(h1->m_order) < (m_priorFunc)(h2->m_order))) {
        Node* temp = h1;
        h1 = h2;
        h2 = temp;
    }
  }


  if (h1->m_left == nullptr) {
    h1->m_left = h2;
  } else {
    h1->m_right = mergeLeft(h1->m_right, h2);
    // the below code is for leftist heap only
    if (m_structure == LEFTIST) {
      // we start checking if m_right is nullptr for
      // iff that both have children
      if (h1->m_left != nullptr && (h1->m_left->m_npl < h1->m_right->m_npl)){
        swapChildren(h1);
      }

      if (h1->m_right != nullptr) {
        // +1 to include the node itself
        h1->m_npl = h1->m_right->m_npl + 1;
      } else {
        h1->m_npl = 0;
      }
    }

  }
  return h1;
  
}


void MQueue::swapChildren(Node *currNode){
  if (currNode == nullptr) {
    return;
  }
  // puts children from left on right and
  // right from left
  Node *temp = currNode->m_left;
  currNode->m_left = currNode->m_right;
  currNode->m_right = temp;

}

bool MQueue::insertOrder(const Order& order) {

  // if not valid structure
  if (m_structure != LEFTIST and m_structure != SKEW) {
    return false;
  }
  
  // creates a new node for the order
  Node* newNode = new Node(order);
  if (m_structure == LEFTIST) {
    m_heap = mergeLeft(m_heap, newNode); 
  }
  if (m_structure == SKEW) {
    m_heap = merge1(m_heap, newNode);
  }
  m_size++;

  return true;
}

int MQueue::numOrders() const
{ 
  return countAll(m_heap);
  
}

int MQueue::countAll(Node* currNode) const {
  if (currNode == nullptr){
    return 0;
  }

  // recursive counts the amount of nodes
  int leftSubtreeNodes = countAll(currNode->m_left);
  int rightSubtreeNodes = countAll(currNode->m_right);

  // + 1 for the root itself
  return leftSubtreeNodes + rightSubtreeNodes + 1;
  

}

prifn_t MQueue::getPriorityFn() const {
  return m_priorFunc;
  
}
Order MQueue::getNextOrder() {
  if (m_heap == nullptr) {
    throw std::out_of_range("Error: Empty queue.");
  }

  Order originalHeapOrder = m_heap->m_order;
  // we store the left & right children in temporary variables
  // so that they can be joined into creating a new heap when
  // deleting the root
  Node *tempLeft = m_heap->m_left;
  Node *tempRight = m_heap->m_right;
  delete m_heap;
  m_size--;
  m_heap = nullptr;
  if (m_structure == SKEW) {
    m_heap = merge1(tempLeft, tempRight);
  }
  if (m_structure == LEFTIST){
    m_heap = mergeLeft(tempLeft, tempRight);
  }

  return originalHeapOrder;


}

void MQueue::rebuildHeapHelper(Node* currNode){
  // post order traversal to rebuild heap
  if (currNode->m_left != nullptr) {
    rebuildHeapHelper(currNode->m_left);
    // disconnect before doing the remerging

    currNode->m_left = nullptr;
  }
  if (currNode->m_right != nullptr) {
    rebuildHeapHelper(currNode->m_right);
    currNode->m_right = nullptr;
  }

  if (m_structure == LEFTIST){
    m_heap = mergeLeft(m_heap, currNode); 
  }

  if (m_structure == SKEW){
    m_heap = merge1(m_heap, currNode);
  }

}

void MQueue::setPriorityFn(prifn_t priFn, HEAPTYPE heapType) {
  // reinsert nodes into a new heap

  // if it's the same, no need to do anything
  if (m_priorFunc == priFn and m_heapType == heapType) {
    return;
  }
  
  // rebuildHeapHelper() which does a recursive call
  // to rebuild all nodes in current heap to a new heap
  // without allocating new memory
    
  m_priorFunc = priFn;
  m_heapType = heapType;

  Node *temp = m_heap;
  m_heap = nullptr;
  // rebuild heap here  
  rebuildHeapHelper(temp);
        
}

void MQueue::setStructure(STRUCTURE structure){
  // reinsert nodes into a new heap
  if (m_structure == structure){
    return;
  }

  if (m_structure != structure) {
    m_structure = structure;
  } 

  Node *temp = m_heap;
  m_heap = nullptr;
  rebuildHeapHelper(temp);
    
}
STRUCTURE MQueue::getStructure() const {
  return m_structure;
  
}
HEAPTYPE MQueue::getHeapType() const{
  return m_heapType;
}
void MQueue::printOrderQueue() const {
  printAll(m_heap);
}

// preorder traveral print
void MQueue::printAll(Node* currNode) const{
  if (currNode == nullptr) {
    return;
  }
  cout << "[" << (m_priorFunc)(currNode->m_order) << "] " << currNode->m_order << endl;
  
  printAll(currNode->m_left);
  printAll(currNode->m_right);


}

void MQueue::dump() const {
  if (m_size == 0) {
    cout << "Empty heap.\n" ;
  } else {
    dump(m_heap);
  }
  cout << endl;
}
void MQueue::dump(Node *pos) const {
  if ( pos != nullptr ) {
    cout << "(";
    dump(pos->m_left);
    if (m_structure == SKEW)
        cout << m_priorFunc(pos->m_order) << ":" << pos->m_order.m_customer;
    else
        cout << m_priorFunc(pos->m_order) << ":" << pos->m_order.m_customer << ":" << pos->m_npl;
    dump(pos->m_right);
    cout << ")";
  }
}

ostream& operator<<(ostream& sout, const Order& order) {
  sout  << "Customer: " << order.getCustomer()
        << ", importance: " << order.getImportance() 
        << ", quantity: " << order.getQuantity() 
        << ", order placement time: " << order.getFIFO();
  return sout;
}
ostream& operator<<(ostream& sout, const Node& node) {
  sout << node.m_order;
  return sout;
}