// CMSC 341 - Fall 2024 - Project 3
#include "mqueue.h"
#include <math.h>
#include <algorithm>
#include <random>
#include <vector>
using namespace std;

enum RANDOM {UNIFORMINT, UNIFORMREAL, NORMAL, SHUFFLE};
class Random {
public:
    Random(){}
    Random(int min, int max, RANDOM type=UNIFORMINT, int mean=50, int stdev=20) : m_min(min), m_max(max), m_type(type)
    {
        if (type == NORMAL){
            //the case of NORMAL to generate integer numbers with normal distribution
            m_generator = std::mt19937(m_device());
            //the data set will have the mean of 50 (default) and standard deviation of 20 (default)
            //the mean and standard deviation can change by passing new values to constructor 
            m_normdist = std::normal_distribution<>(mean,stdev);
        }
        else if (type == UNIFORMINT) {
            //the case of UNIFORMINT to generate integer numbers
            // Using a fixed seed value generates always the same sequence
            // of pseudorandom numbers, e.g. reproducing scientific experiments
            // here it helps us with testing since the same sequence repeats
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_unidist = std::uniform_int_distribution<>(min,max);
        }
        else if (type == UNIFORMREAL) { //the case of UNIFORMREAL to generate real numbers
            m_generator = std::mt19937(10);// 10 is the fixed seed value
            m_uniReal = std::uniform_real_distribution<double>((double)min,(double)max);
        }
        else { //the case of SHUFFLE to generate every number only once
            m_generator = std::mt19937(m_device());
        }
    }
    void setSeed(int seedNum){
        // we have set a default value for seed in constructor
        // we can change the seed by calling this function after constructor call
        // this gives us more randomness
        m_generator = std::mt19937(seedNum);
    }
    void init(int min, int max){
        m_min = min;
        m_max = max;
        m_type = UNIFORMINT;
        m_generator = std::mt19937(10);// 10 is the fixed seed value
        m_unidist = std::uniform_int_distribution<>(min,max);
    }
    void getShuffle(vector<int> & array){
        // this function provides a list of all values between min and max
        // in a random order, this function guarantees the uniqueness
        // of every value in the list
        // the user program creates the vector param and passes here
        // here we populate the vector using m_min and m_max
        for (int i = m_min; i<=m_max; i++){
            array.push_back(i);
        }
        shuffle(array.begin(),array.end(),m_generator);
    }

    void getShuffle(int array[]){
        // this function provides a list of all values between min and max
        // in a random order, this function guarantees the uniqueness
        // of every value in the list
        // the param array must be of the size (m_max-m_min+1)
        // the user program creates the array and pass it here
        vector<int> temp;
        for (int i = m_min; i<=m_max; i++){
            temp.push_back(i);
        }
        std::shuffle(temp.begin(), temp.end(), m_generator);
        vector<int>::iterator it;
        int i = 0;
        for (it=temp.begin(); it != temp.end(); it++){
            array[i] = *it;
            i++;
        }
    }

    int getRandNum(){
        // this function returns integer numbers
        // the object must have been initialized to generate integers
        int result = 0;
        if(m_type == NORMAL){
            //returns a random number in a set with normal distribution
            //we limit random numbers by the min and max values
            result = m_min - 1;
            while(result < m_min || result > m_max)
                result = m_normdist(m_generator);
        }
        else if (m_type == UNIFORMINT){
            //this will generate a random number between min and max values
            result = m_unidist(m_generator);
        }
        return result;
    }

    double getRealRandNum(){
        // this function returns real numbers
        // the object must have been initialized to generate real numbers
        double result = m_uniReal(m_generator);
        // a trick to return numbers only with two deciaml points
        // for example if result is 15.0378, function returns 15.03
        // to round up we can use ceil function instead of floor
        result = std::floor(result*100.0)/100.0;
        return result;
    }

    string getRandString(int size){
        // the parameter size specifies the length of string we ask for
        // to use ASCII char the number range in constructor must be set to 97 - 122
        // and the Random type must be UNIFORMINT (it is default in constructor)
        string output = "";
        for (int i=0;i<size;i++){
            output = output + (char)getRandNum();
        }
        return output;
    }
    
    int getMin(){return m_min;}
    int getMax(){return m_max;}
    private:
    int m_min;
    int m_max;
    RANDOM m_type;
    std::random_device m_device;
    std::mt19937 m_generator;
    std::normal_distribution<> m_normdist;//normal distribution
    std::uniform_int_distribution<> m_unidist;//integer uniform distribution
    std::uniform_real_distribution<double> m_uniReal;//real uniform distribution

};

int priorityFn1(const Order &order);
int priorityFn2(const Order &order);

class Tester{
    public:
        bool testMinHeapInsertion(const MQueue& queue);
        bool testMaxHeapInsertion(const MQueue& queue);
        bool testMaxHeapRemoval(MQueue& queue);
        bool testMinHeapRemoval(MQueue& queue);
        bool testLeftistNPL(const MQueue& queue);
        bool testLeftistProperty(const MQueue& queue);
        bool testSetPriorityFn(const MQueue& queue);
        bool testMergeWithQueueEmpty(MQueue& queue);
        bool testAssignmentOperatorNormal(const MQueue& queue1, const MQueue& queue2);
        bool testAssignmentOperatorEdge(const MQueue& queue1, const MQueue& queue2);
        bool testCopyConstructorNormal(const MQueue& queue1, const MQueue& queue2);
        bool testCopyConstructorEdge(const MQueue& queue1, const MQueue& queue2);
        bool testEmptyDequeue(MQueue& queue);
        bool testMergeQueueException(MQueue& queue);
    private:
        bool testMinHeapInsertionHelper(Node* currNode);
        bool testMaxHeapInsertionHelper(Node* currNode);
        bool testLeftistNPLHelper(Node* currNode);
        bool testLeftistPropertyHelper(Node* currNode);
        bool testQueueMatch(Node* emptyNode, Node *populatedNode, prifn_t priorityFunction);
    

};

int main() {
    Random nameGen(97,122);
    Random FIFO(MINONE,MAX50); Random processTime(MINONE,MAX12);
    Random dueTime(MINONE,MAX12); Random slackTime(MINONE,MAX12);
    Random material(MINZERO,MAX100); Random importance(MINONE,MAX100);
    Random workers(MAX100,MAX200); Random quantity(MIN1000,MAX10000);

     MQueue queue1(priorityFn2, MINHEAP, LEFTIST);
    for (int i=0;i<8;i++){
      Order order(nameGen.getRandString(5),
                FIFO.getRandNum(), processTime.getRandNum(),
                dueTime.getRandNum(), slackTime.getRandNum(),
                material.getRandNum(), importance.getRandNum(),
                workers.getRandNum(), quantity.getRandNum());
      queue1.insertOrder(order);
    }

    cout << "Print preorder traversal of minheap leftist queue" << endl;
    queue1.printOrderQueue();
    queue1.dump();

    MQueue queue2(priorityFn2, MINHEAP, LEFTIST);
    Tester aTester;
    cout << "Test 300 node insertion into a leftist min heap." << endl;
    cout << "Test heap property perservation at each node." << endl;

    for (int i = 0; i < 300; i++){
        Order order(nameGen.getRandString(5),
                FIFO.getRandNum(), processTime.getRandNum(),
                dueTime.getRandNum(), slackTime.getRandNum(),
                material.getRandNum(), importance.getRandNum(),
                workers.getRandNum(), quantity.getRandNum());
        queue2.insertOrder(order);
    }

    if (aTester.testMinHeapInsertion(queue2)){
        cout << "Min heap property preserved for all nodes. Test passed." << endl << endl;
    } else {
        cout << "Min heap property not perserved for all nodes. Test failed." << endl << endl;
    }

    MQueue queue3(priorityFn2, MINHEAP, SKEW);
    cout << "Test 300 node insertion into a skew min heap." << endl;
    cout << "Test heap property perservation at each node." << endl;
    for (int i = 0; i < 300; i++){
        Order order(nameGen.getRandString(5),
                FIFO.getRandNum(), processTime.getRandNum(),
                dueTime.getRandNum(), slackTime.getRandNum(),
                material.getRandNum(), importance.getRandNum(),
                workers.getRandNum(), quantity.getRandNum());
        queue3.insertOrder(order);
    }

    if (aTester.testMinHeapInsertion(queue3)){
        cout << "Min heap property preserved for all nodes. Test passed." << endl << endl;
    } else {
        cout << "Min heap property not perserved for all nodes. Test failed." << endl << endl;
    }

    MQueue queue4(priorityFn1, MAXHEAP, LEFTIST);
    cout << "Test 300 node insertion into a leftist max heap." << endl;
    cout << "Test heap property perservation at each node." << endl;

    for (int i = 0; i < 300; i++){
        Order order(nameGen.getRandString(5),
                FIFO.getRandNum(), processTime.getRandNum(),
                dueTime.getRandNum(), slackTime.getRandNum(),
                material.getRandNum(), importance.getRandNum(),
                workers.getRandNum(), quantity.getRandNum());
        queue4.insertOrder(order);
    }

    if (aTester.testMaxHeapInsertion(queue4)){
        cout << "Max heap property preserved for all nodes. Test passed." << endl << endl;
    } else {
        cout << "Max heap property not perserved for all nodes. Test failed." << endl << endl;
    }

    MQueue queue5(priorityFn1, MAXHEAP, SKEW);
    cout << "Test 300 node insertion into a leftist max heap." << endl;
    cout << "Test heap property perservation at each node." << endl;
    for (int i = 0; i < 300; i++){
        Order order(nameGen.getRandString(5),
                FIFO.getRandNum(), processTime.getRandNum(),
                dueTime.getRandNum(), slackTime.getRandNum(),
                material.getRandNum(), importance.getRandNum(),
                workers.getRandNum(), quantity.getRandNum());
        queue5.insertOrder(order);
    }

    if (aTester.testMaxHeapInsertion(queue5)){
        cout << "Max heap property preserved for all nodes. Test passed." << endl << endl;
    } else {
        cout << "Max heap property not perserved for all nodes. Test failed." << endl << endl;
    }

    cout << "Test 300 node removal from leftist maxheap." << endl;
    cout << "Test heap property perservation at each node." << endl;

    // queue4.dump();
    if (aTester.testMaxHeapRemoval(queue4)){
        cout << "All 300 nodes removed in correct order. Test passed." << endl << endl;
    } else {
        cout << "All 300 nodes not removed in correct order. Test failed." << endl << endl;
    }

    cout << "Test 300 node removal from leftist minheap." << endl;
    cout << "Test heap property perservation at each node." << endl;
    MQueue queue18(priorityFn2, MINHEAP, SKEW);
    for (int i = 0; i < 300; i++){
        Order order(nameGen.getRandString(5),
                FIFO.getRandNum(), processTime.getRandNum(),
                dueTime.getRandNum(), slackTime.getRandNum(),
                material.getRandNum(), importance.getRandNum(),
                workers.getRandNum(), quantity.getRandNum());
        queue18.insertOrder(order);
    }

    if (aTester.testMinHeapRemoval(queue18)){
        cout << "All 300 nodes removed in correct order. Test passed." << endl << endl;
    } else {
        cout << "All 300 nodes not removed in correct order. Test failed." << endl << endl;
    }

    MQueue queue6(priorityFn1, MAXHEAP, LEFTIST);
    for (int i = 0; i < 300; i++){
        Order order(nameGen.getRandString(5),
                FIFO.getRandNum(), processTime.getRandNum(),
                dueTime.getRandNum(), slackTime.getRandNum(),
                material.getRandNum(), importance.getRandNum(),
                workers.getRandNum(), quantity.getRandNum());
        queue6.insertOrder(order);
    }

    cout << "Test if all nodes in a leftist heap have correct NPL value." << endl;
    if (aTester.testLeftistNPL(queue6)){
        cout << "All nodes in the leftist heap have the correct NPL. Test passed." << endl << endl;
    } else {
        cout << "All nodes in the leftist heap do not have the correct NPL. Test failed." << endl << endl; 
    }

    cout << "Test if all nodes in a leftist heap perserve property." << endl;
    if (aTester.testLeftistProperty(queue6)){
        cout << "All nodes in the leftist heap perserve the property. Test passed." << endl << endl;
    } else {
        cout << "All nodes in the leftist heap do not perserve the property. Test failed." << endl << endl;
    }

    cout << "Convert leftist maxheap to leftist minheap. Test if converted properly." << endl;
    queue6.setPriorityFn(priorityFn2, MINHEAP);
    if (aTester.testSetPriorityFn(queue6)){
        cout << "Converted properly. Test passed." << endl << endl;
    } else {
        cout << "Did not convert properly. Test failed." << endl << endl;
    }
    
    cout << "Convert leftist minheap back to leftist maxheap. Test if converted properly." << endl;
    queue6.setPriorityFn(priorityFn1, MAXHEAP);
    if (aTester.testSetPriorityFn(queue6)){
        cout << "Converted properly. Test passed." << endl << endl;
    } else {
        cout << "Did not convert properly. Test failed." << endl << endl;
    }

    MQueue queue8(priorityFn1, MAXHEAP, LEFTIST);
    for (int i = 0; i < 300; i++){
        Order order(nameGen.getRandString(5),
                FIFO.getRandNum(), processTime.getRandNum(),
                dueTime.getRandNum(), slackTime.getRandNum(),
                material.getRandNum(), importance.getRandNum(),
                workers.getRandNum(), quantity.getRandNum());
        queue8.insertOrder(order);
    }
    
    cout << "Test merge in which we merge normally populated queue to empty queue" << endl << endl;
    if (aTester.testMergeWithQueueEmpty(queue8)){
        cout << "The queues are the same. Test passed." << endl << endl;
    } else {
        cout << "The queues are not the same. Test failed." << endl << endl;
    }    

    cout << "Test copy constructor for normal case" << endl;
    MQueue queue9(priorityFn1, MAXHEAP, LEFTIST);
    for (int i = 0; i < 300; i++){
        Order order(nameGen.getRandString(5),
                FIFO.getRandNum(), processTime.getRandNum(),
                dueTime.getRandNum(), slackTime.getRandNum(),
                material.getRandNum(), importance.getRandNum(),
                workers.getRandNum(), quantity.getRandNum());
        queue9.insertOrder(order);
    }
    
    cout << "Creating a priorityFn2 queue with minheap & skew and assigning" << endl;
    cout << "it a priorityFn1 queue with maxheap & leftist." << endl;
    MQueue queue10(priorityFn2, MINHEAP, SKEW);
    queue10 = queue9;

    if (aTester.testAssignmentOperatorNormal(queue9, queue10)){
        cout << "Assigned properly. Test passed." << endl << endl;
    } else {
        cout << "Not assigned properly. Test failed." << endl << endl;
    }

    cout << "Test copy constructor for an edge case." << endl;
    MQueue queue11(priorityFn2, MINHEAP, LEFTIST);
    MQueue queue12(priorityFn1, MAXHEAP, SKEW);
    cout << "Set an empty queue to an empty queue" << endl;

    if (aTester.testAssignmentOperatorEdge(queue11, queue12)){
        cout << "Assigned properly. Test passed." << endl << endl;
    } else {
        cout << "Not assigned properly. Test failed." << endl << endl;
    }

    cout << "Test dequeue on empty queue (should throw out_of_range exception)" << endl;
    if (aTester.testEmptyDequeue(queue11)){
        cout << "out_of_range exception thrown successfully. Test passed." << endl << endl;
    } else {
        cout << "out_of_range exception thrown unsuccessfully. Test failed." << endl << endl;
    }

    MQueue queue13(priorityFn2, MINHEAP, LEFTIST);

    cout << "Test merging queues with different priority functions (should throw domain_error exception)" << endl;
    if (aTester.testMergeQueueException(queue13)){
        cout << "domain_error exception thrown successfully. Test passed." << endl << endl;
    } else {
        cout << "domain_error exception thrown unsuccessfully. Test failed." << endl << endl;
    }

    
    
    return 0;
}

bool Tester::testMergeQueueException(MQueue& queue){
    prifn_t priorFunc = queue.m_priorFunc;
    if (queue.m_priorFunc == priorityFn1) {
        priorFunc = priorityFn2;
    } else {
        priorFunc = priorityFn1;
    }
    MQueue newQueue(priorFunc, MINHEAP, SKEW);
    try {
        newQueue.mergeWithQueue(queue);
    } 
    catch (const std::domain_error& theError){
        return true;
    }
    return false;
}

bool Tester::testEmptyDequeue(MQueue& queue){
    try {
        queue.getNextOrder();
    } 
    catch (const std::out_of_range& theError){
        return true;
    }
    return false;


}


bool Tester::testAssignmentOperatorEdge(const MQueue& queue1, const MQueue& queue2){
    // this makes sure that all member variables match
    if (queue1.m_heapType != queue2.m_heapType&&
        queue1.m_priorFunc != queue2.m_priorFunc&&
        queue1.m_size != queue2.m_size&&
        queue1.m_structure != queue2.m_structure&&
        queue1.m_heap != queue2.m_heap) {
        return false;
    }
    // if not nullptr, then there is a node which fails the edge case
    if (queue1.m_heap != nullptr || queue2.m_heap != nullptr) {
        return false;
    }
    return true;
}

bool Tester::testCopyConstructorNormal(const MQueue& queue1, const MQueue& queue2){
    // this makes sure that all member variables match before
    // checking every node in queue

    if (queue1.m_heapType != queue2.m_heapType&&
        queue1.m_priorFunc != queue2.m_priorFunc&&
        queue1.m_size != queue2.m_size&&
        queue1.m_structure != queue2.m_structure&&
        queue1.m_heap != queue2.m_heap) {
        return false;
    }
    return testQueueMatch(queue1.m_heap, queue2.m_heap, queue1.m_priorFunc);
}

bool Tester::testCopyConstructorEdge(const MQueue& queue1, const MQueue& queue2){
    // checks member variables to make sure queue's match initially
    if (queue1.m_heapType != queue2.m_heapType&&
        queue1.m_priorFunc != queue2.m_priorFunc&&
        queue1.m_size != queue2.m_size&&
        queue1.m_structure != queue2.m_structure&&
        queue1.m_heap != queue2.m_heap) {
        return false;
    }
    // if not nullptr, then there is a node which fails the edge case
    if (queue1.m_heap != nullptr || queue2.m_heap != nullptr) {
        return false;
    }
    return true;
}

bool Tester::testAssignmentOperatorNormal(const MQueue& queue1, const MQueue& queue2){
    // if the heap is nullptr, this is not a normal case
    if (queue1.m_heap == nullptr) {
        return false;
    }
    if (queue1.m_heapType != queue2.m_heapType&&
        queue1.m_priorFunc != queue2.m_priorFunc&&
        queue1.m_size != queue2.m_size&&
        queue1.m_structure != queue2.m_structure&&
        queue1.m_heap != queue2.m_heap) {
        return false;
    }
    return testQueueMatch(queue1.m_heap, queue2.m_heap, queue1.m_priorFunc);
}


bool Tester::testQueueMatch(Node* emptyCurrNode, Node *popCurrNode, prifn_t priorityFunction){
    // if matches, then good
    if (emptyCurrNode == nullptr && popCurrNode == nullptr) {
        return true;
    } 

    // if only one is nullptr, then it doesn't match
    if (emptyCurrNode == nullptr || popCurrNode == nullptr) {
        return false;
    }

    // the numbers need to match at every node
    if ((priorityFunction)(emptyCurrNode->getOrder()) != (priorityFunction)(popCurrNode->getOrder())){
        return false;
    }

    return testQueueMatch(emptyCurrNode->m_left, popCurrNode->m_left, priorityFunction)&&
            testQueueMatch(emptyCurrNode->m_right, popCurrNode->m_right, priorityFunction);
}


bool Tester::testMergeWithQueueEmpty(MQueue& populatedQueue){
    // if the queue isn't populated, it doesn't test properly
    if (populatedQueue.m_heap == nullptr) {
        return false;
    }
    // these are just arbitrary default values 
    MQueue emptyQueue(populatedQueue.m_priorFunc, populatedQueue.m_heapType, populatedQueue.m_structure);
    // a copyQueue of emptyQueue is created since merging deletes the original queue
    MQueue copyQueue(populatedQueue.m_priorFunc, populatedQueue.m_heapType, populatedQueue.m_structure);
    copyQueue = populatedQueue;
    emptyQueue.mergeWithQueue(populatedQueue);

    // if not empty, then test isn't testing the correct case
    if (emptyQueue.m_heap == nullptr) {
         return false;
    }

    // checks that all member variables match first
    if (populatedQueue.m_heapType != emptyQueue.m_heapType&&
        populatedQueue.m_priorFunc != emptyQueue.m_priorFunc&&
        populatedQueue.m_size != emptyQueue.m_size&&
        populatedQueue.m_structure != emptyQueue.m_structure&&
        populatedQueue.m_heap != emptyQueue.m_heap) {
        return false;
    }
    return testQueueMatch(emptyQueue.m_heap, copyQueue.m_heap, emptyQueue.m_priorFunc);
}


bool Tester::testSetPriorityFn(const MQueue& queue){
    if (queue.m_heapType == MINHEAP){
        // priority functions must match; otherwise throw error
        // we don't handle this according to project document
        if (queue.m_priorFunc != priorityFn2) {
            return false;
        }
        return testMinHeapInsertion(queue);
    } else if (queue.m_heapType == MAXHEAP){
        if (queue.m_priorFunc != priorityFn1) {
            return false;
        }
        return testMaxHeapInsertion(queue);
    }
    // return false if no valid queue
    return false;
}
bool Tester::testLeftistProperty(const MQueue& queue){
    return testLeftistPropertyHelper(queue.m_heap);
}

bool Tester::testLeftistPropertyHelper(Node *currNode){
    // base case
    if (currNode == nullptr) {
        return true;
    }

    if (currNode->m_left != nullptr && currNode->m_right != nullptr) {
        // if not left npl not greater than or equal to right, then fails
        if (currNode->m_left->getNPL() < currNode->m_right->getNPL()){
            return false;
        }
    }

    // if only one o the nodes is filled, then it automatically fits
    // the leftist heap structure
    if (currNode->m_left == nullptr && currNode->m_right != nullptr) {
        return true;
    }

    if (currNode->m_left != nullptr && currNode->m_right == nullptr){
        return true;
    }

    return testLeftistPropertyHelper(currNode->m_left)&&testLeftistPropertyHelper(currNode->m_right);
}

bool Tester::testMaxHeapInsertion(const MQueue& queue){
    return testMaxHeapInsertionHelper(queue.m_heap);
}

bool Tester::testMaxHeapRemoval(MQueue& queue){
    // arbitrary max number from looking at priority function
    // written by the professor
    int prevNum = MAX100 + MAX100 + MAX200 + MAX10000 + 1;  
    for (int i = 0; i < queue.m_size; i++){
        // if the root is smaller, than it isn't a max heap
        if (prevNum < priorityFn1(queue.m_heap->m_order)){
            return false;
        }
        prevNum = priorityFn1(queue.m_heap->m_order); 
        queue.getNextOrder();
    }

    // do another test if the structure is leftist
    if (queue.m_structure == LEFTIST){
        return testLeftistNPL(queue);
    } 
    return true;
}

bool Tester::testLeftistNPL(const MQueue& queue){
    if (queue.m_structure != LEFTIST){
        return false;
    }
    return testLeftistNPLHelper(queue.m_heap);
}

bool Tester::testLeftistNPLHelper(Node *currNode){ 
    // actually no node
    if (currNode == nullptr) {
        return true;
    }

    // leaf node
    if (currNode->m_left == nullptr && currNode->m_right == nullptr) {
        if (currNode->getNPL() == 0) {
            return true;
        } else {
            return false;
        }
    }

    // if two children for the node
    if (currNode->m_right != nullptr && currNode->m_left != nullptr){
        // should be: right NPL <= left NPL
        if (currNode->m_right->getNPL() > currNode->m_left->getNPL()){
            return false;
        }
    }

    if (currNode->m_left == nullptr && currNode->m_right != nullptr) {
        // should be one greater since, if the smallest possible value
        // to a node that points null would be 1
        if (currNode->getNPL() != currNode->m_right->getNPL() + 1) {
            return false;
        }
    }

    return testLeftistNPLHelper(currNode->m_left)&&testLeftistNPLHelper(currNode->m_right);
}

bool Tester::testMinHeapRemoval(MQueue& queue){
    int prevNum = MINZERO;  
    for (int i = 0; i < queue.m_size; i++){
        if (prevNum > priorityFn2(queue.m_heap->m_order)){
            return false;
        }
        prevNum = priorityFn2(queue.m_heap->m_order); 
        queue.getNextOrder();
  
        
    }
    return true;
}

bool Tester::testMaxHeapInsertionHelper(Node* currNode){
    // this is for no nodes & for if only one node
    if (currNode == nullptr || (currNode->m_left == nullptr && currNode->m_right == nullptr)) {
        return true;
    }

    // these two if statements do all other cases
    if (currNode->m_left != nullptr and currNode->m_right != nullptr) {
        // if the left node is greater than right node, then property not maintained
        if (priorityFn1(currNode->m_left->m_order) > priorityFn1(currNode->m_order)){
            return false;
        }
        if (priorityFn1(currNode->m_right->m_order) > priorityFn1(currNode->m_order)){
            return false;
        }
    } else if (currNode->m_left == nullptr && currNode->m_right != nullptr) {
        // if the right node is smaller than currNode, then property not maintained
        if (priorityFn1(currNode->m_right->m_order) > priorityFn1(currNode->m_order)){
            return false;
        }
    } else if (currNode->m_right == nullptr && currNode->m_left != nullptr) {
        if (priorityFn1(currNode->m_left->m_order) > priorityFn1(currNode->m_order)){
            return false;
        }
    }

    return testMaxHeapInsertionHelper(currNode->m_left)&&testMaxHeapInsertionHelper(currNode->m_right);
}

bool Tester::testMinHeapInsertion(const MQueue& queue){
    // check m_priorFunc of each node
    // do post order traversal
    // check if children have more priority
    // check for less priority for maxheap
    return testMinHeapInsertionHelper(queue.m_heap);
    
}

bool Tester::testMinHeapInsertionHelper(Node* currNode){
    if (currNode == nullptr || (currNode->m_left == nullptr && currNode->m_right == nullptr)) {
        return true;
    }
    if (currNode->m_left != nullptr and currNode->m_right != nullptr) {
        // if the left node is greater than right node, then property not maintained
        if (priorityFn2(currNode->m_left->m_order) < priorityFn2(currNode->m_order)){
            return false;
        }
        if (priorityFn2(currNode->m_right->m_order) < priorityFn2(currNode->m_order)){
            return false;
        }
    } else if (currNode->m_left == nullptr && currNode->m_right != nullptr) {
        // if the right node is larger than currNode, then property not maintained
        if (priorityFn2(currNode->m_right->m_order) < priorityFn2(currNode->m_order)){
            return false;
        }
    } else if (currNode->m_right == nullptr && currNode->m_left != nullptr) {
        if (priorityFn2(currNode->m_left->m_order) < priorityFn2(currNode->m_order)){
            return false;
        }
    }

    return testMinHeapInsertionHelper(currNode->m_left)&&testMinHeapInsertionHelper(currNode->m_right);
}


/* Priority functions */
int priorityFn1(const Order & order) {
    //this function works with a MAXHEAP
    //priority value is determined based on some criteria
    //priority value falls in the range [1101-10400]
    int minValue = MIN1000 + MAX100 + MINONE + MINZERO;
    int maxValue = MAX100 + MAX100 + MAX200 + MAX10000;
    //the larger value means the higher priority
    int priority = order.getMaterial() + order.getImportance() + 
                    order.getWorkForce() + order.getQuantity();
    if (priority >= minValue && priority <= maxValue)
        return priority;
    else
        return 0; // this is an invalid order object
}

int priorityFn2(const Order & order) {
    //this function works with a MINHEAP
    //priority value is determined based on some criteria
    //priority value falls in the range [4-86]
    int minValue = MINONE + MINONE + MINONE + MINONE;
    int maxValue = MAX12 + MAX12 + MAX12 + MAX50;
    //the smaller value means the higher priority
    int priority = order.getFIFO() + order.getProcessTime() + 
                order.getDueTime() + order.getSlackTime();
    if (priority >= minValue && priority <= maxValue)
        return priority;
    else
        return 0; // this is an invalid order object
}