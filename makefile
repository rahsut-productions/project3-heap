CXX = g++
CXXFLAGS = -Wall -g
 

test:  mytest.cpp mqueue.cpp mqueue.h
	$(CXX) $(CXXFLAGS) mytest.cpp mqueue.h mqueue.cpp -o test

driver: driver.cpp mqueue.cpp mqueue.h
	$(CXX) $(CXXFLAGS) driver.cpp mqueue.h mqueue.cpp -o driver	

clean:
	rm *.o*
	rm *~ 

runDriver:
	./driver

runTest:
	./test

val1:
	valgrind ./driver

submit:
	cp mqueue.h mqueue.cpp mytest.cpp ~/cs341proj/proj3/

