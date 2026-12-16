# variables that can be changed
CXX := g++
CXXFLAGS := -Wall -O2 -MMD -MP
LDFLAGS := 

SOURCE := source
BUILD := build
TARGET := impulsesurf.exe

#build stuff

.PHONY: all clean

CPPFILES := $(shell find $(SOURCE) -name '*.cpp')
OFILES := $(CPPFILES:$(SOURCE)/%.cpp=$(BUILD)/%.o)
DFILES := $(OFILES:.o=.d)

all: $(TARGET)

run: $(TARGET)
	./$(TARGET)

$(TARGET): $(OFILES)
	$(CXX) $(OFILES) -o $@ $(LDFLAGS)

$(BUILD)/%.o: $(SOURCE)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DFILES)

clean:
	rm -rf $(BUILD) $(TARGET)