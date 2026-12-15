CXX      = g++
CXXFLAGS = -std=c++11 -Wall
SRCS     = main.cpp common.cpp $(wildcard Teacher/*.cpp) $(wildcard Student/*.cpp) $(wildcard Exam/*.cpp) $(wildcard Result/*.cpp)
OBJS     = $(SRCS:.cpp=.o)

exam_system: $(OBJS)
$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
rm -f $(OBJS) exam_system
