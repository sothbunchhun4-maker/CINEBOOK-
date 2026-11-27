CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -Iinclude/user -Iinclude/admin
TARGET = cinebook
SRCS = main.cpp src/Movie.cpp src/Auditorium.cpp src/SeatStack.cpp src/Ticket.cpp src/UserAccount.cpp src/BookingCSV.cpp cinebook

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o src/*.o

.PHONY: all clean
