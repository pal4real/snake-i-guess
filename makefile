CXX      = g++
CXXFLAGS = -std=c++17 -Wall -O3 -MMD -MP
LIBS     = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

TARGET = SERPENT.exe
SRCS   = $(wildcard *.cpp)
OBJS   = $(SRCS:.cpp=.o)
DEPS   = $(OBJS:.o=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) -v $(OBJS) -o $(TARGET) $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	del /f $(OBJS) $(DEPS) $(TARGET)