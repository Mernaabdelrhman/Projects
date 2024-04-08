PRODUCT=LinkedList

CPPFLAGS=-Iproduct -Itest
CXXFLAGS=-Wall -Werror -Wextra -pedantic -ggdb -O0 $(CPPFLAGS)

PRODUCT_SOURCES=$(wildcard product/*.cpp)
PRODUCT_OBJECTS=$(PRODUCT_SOURCES:.cpp=.o)

TEST_SOURCES=$(wildcard test/*.cpp)
TEST_OBJECTS=$(TEST_SOURCES:.cpp=.o)

HEADERS=$(wildcard product/*.h) \
        $(wildcard test/*.h)

LDFLAGS=-L/usr/lib -lgtest -lgmock_main -lpthread -lgmock

CXX=g++

.PHONY: all clean test

all: $(PRODUCT)

$(PRODUCT): $(PRODUCT_OBJECTS) $(TEST_OBJECTS)
	@$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	@rm -rf $(PRODUCT) $(PRODUCT_OBJECTS) $(TEST_OBJECTS)
	@rm -rf kwinject.out .kwlp .kwps

klocwork:
	@kwcheck run

klocwork_after_makefile_change: clean
	@/opt/klocwork/kwenv.sh
	@kwcheck run

test: $(PRODUCT)
	@./$(PRODUCT)
