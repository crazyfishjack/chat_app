# 编译选项
CC = ccache gcc
CXX = ccache g++
CXXFLAGS = -std=c++14 -Wall -Wextra -pedantic -fPIC
DEBUGFLAGS = -g -O0
RELEASEFLAGS = -O2

# QT 相关配置
QT_INCLUDE = $(shell pkg-config --cflags Qt5Widgets Qt5Core Qt5Gui Qt5Sql 2>/dev/null)
QT_LIBS = $(shell pkg-config --libs Qt5Widgets Qt5Core Qt5Gui Qt5Sql 2>/dev/null)

ifeq ($(QT_INCLUDE),)
    QT5_PREFIX ?= /usr
    QT_INCLUDE = -I$(QT5_PREFIX)/include/QtWidgets -I$(QT5_PREFIX)/include/QtCore -I$(QT5_PREFIX)/include/QtGui -I$(QT5_PREFIX)/include/QtSql -I$(QT5_PREFIX)/include
    QT_LIBS = -L$(QT5_PREFIX)/lib -lQt5Widgets -lQt5Core -lQt5Gui -lQt5Sql
endif

# MySQL 相关配置
MYSQL_INCLUDE = $(shell pkg-config --cflags mysqlclient 2>/dev/null)
MYSQL_LIBS = $(shell pkg-config --libs mysqlclient 2>/dev/null)

ifeq ($(MYSQL_INCLUDE),)
    MYSQL_PREFIX ?= /usr
    MYSQL_INCLUDE = -I$(MYSQL_PREFIX)/include/mysql
    MYSQL_LIBS = -L$(MYSQL_PREFIX)/lib -lmysqlclient
endif

# hiredis 相关配置
HIREDIS_INCLUDE = $(shell pkg-config --cflags hiredis 2>/dev/null)
HIREDIS_LIBS = $(shell pkg-config --libs hiredis 2>/dev/null)

ifeq ($(HIREDIS_INCLUDE),)
    HIREDIS_PREFIX ?= /usr
    HIREDIS_INCLUDE = -I$(HIREDIS_PREFIX)/include/hiredis
    HIREDIS_LIBS = -L$(HIREDIS_PREFIX)/lib -lhiredis
endif

CXXFLAGS += $(QT_INCLUDE) $(MYSQL_INCLUDE) $(HIREDIS_INCLUDE)
QT_LIBS += $(MYSQL_LIBS) $(HIREDIS_LIBS)

# 项目结构
SRC_DIR = src
INCLUDE_DIR = include
UI_DIR = ui
RESOURCE_DIR = resources
BUILD_DIR = build

# 查找所有源文件，包括子目录
SOURCES = $(wildcard $(SRC_DIR)/*.cpp $(SRC_DIR)/**/*.cpp)
HEADERS = $(wildcard $(INCLUDE_DIR)/*.h $(INCLUDE_DIR)/**/*.h)
UI_FILES = $(wildcard $(UI_DIR)/*.ui)
RESOURCES = $(wildcard $(RESOURCE_DIR)/*.qrc)

MOC_FILES = $(patsubst $(INCLUDE_DIR)/%.h, $(BUILD_DIR)/moc_%.cpp, $(HEADERS))
UIC_FILES = $(patsubst $(UI_DIR)/%.ui, $(BUILD_DIR)/ui_%.h, $(UI_FILES))
RCC_FILES = $(patsubst $(RESOURCE_DIR)/%.qrc, $(BUILD_DIR)/qrc_%.cpp, $(RESOURCES))

OBJECTS = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SOURCES)) $(patsubst $(BUILD_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(MOC_FILES) $(RCC_FILES))

TARGET = chat_app

# 默认目标 - 使用4线程编译
all: $(TARGET)

# 快速编译模式 - 只编译源文件，不重新生成MOC/UIC
quick: $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(QT_INCLUDE) -I$(INCLUDE_DIR) -I$(BUILD_DIR) $^ -o $(TARGET) $(QT_LIBS)

# 调试模式
debug: CXXFLAGS += $(DEBUGFLAGS)
debug: $(TARGET)

# 发布模式
release: CXXFLAGS += $(RELEASEFLAGS)
release: $(TARGET)

$(TARGET): $(OBJECTS) $(UIC_FILES)
	$(CXX) $(CXXFLAGS) $(QT_INCLUDE) -I$(INCLUDE_DIR) -I$(BUILD_DIR) $^ -o $@ $(QT_LIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp $(UIC_FILES)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(QT_INCLUDE) -I$(INCLUDE_DIR) -I$(BUILD_DIR) -c $< -o $@

$(BUILD_DIR)/%.o: $(BUILD_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) $(QT_INCLUDE) -I$(INCLUDE_DIR) -I$(BUILD_DIR) -c $< -o $@

$(BUILD_DIR)/moc_%.cpp: $(INCLUDE_DIR)/%.h
	@mkdir -p $(dir $@)
	moc $(QT_INCLUDE) -I$(INCLUDE_DIR) $< -o $@

$(BUILD_DIR)/ui_%.h: $(UI_DIR)/%.ui
	@mkdir -p $(BUILD_DIR)
	uic $< -o $@

$(BUILD_DIR)/qrc_%.cpp: $(RESOURCE_DIR)/%.qrc
	@mkdir -p $(BUILD_DIR)
	rcc $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

distclean: clean
	rm -rf $(TARGET)

.PHONY: all debug release clean distclean quick
