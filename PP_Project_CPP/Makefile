# ─── Real Estate System – Makefile ───────────────────────────────────────────
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2

TARGET   := real_estate
SRCDIR   := src
INCDIR   := include

SRCS := main.cpp \
        $(SRCDIR)/Property.cpp \
        $(SRCDIR)/House.cpp \
        $(SRCDIR)/Apartment.cpp \
        $(SRCDIR)/FavoriteList.cpp \
        $(SRCDIR)/PropertyCatalog.cpp \
        $(SRCDIR)/utils.cpp \
        $(SRCDIR)/cli.cpp \
        $(SRCDIR)/menu.cpp

OBJS := $(SRCS:.cpp=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -I$(INCDIR) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: all
	./$(TARGET)
