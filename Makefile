CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -Iinclude/user -Iinclude/admin
TARGET = cinebook.exe

SRCS = main.cpp \
       src/userSrc/Movie.cpp \
       src/userSrc/Auditorium.cpp \
       src/userSrc/SeatStack.cpp \
       src/userSrc/Ticket.cpp \
       src/userSrc/UserAccount.cpp \
       src/userSrc/BookingCSV.cpp \
       src/adminSrc/Admin.cpp \
       src/adminSrc/BookingReport.cpp

HDRS = $(wildcard include/user/*.h include/admin/*.h)

all: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) cinebook *.o src/userSrc/*.o src/adminSrc/*.o

.PHONY: all run clean
