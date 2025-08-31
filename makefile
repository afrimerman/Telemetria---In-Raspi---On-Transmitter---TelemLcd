# Actual
# Tuto en espanol : https://www.youtube.com/watch?v=0XlVyZAfQEM
# Poner los cpp y el makefile en src.
# https://ajaxhispano.com/ask/makefile-generacion-automatica-de-dependencias-96565/
# http://make.mad-scientist.net/papers/advanced-auto-dependency-generation/
# Lcd Telemetria

CC=g++
OBJ_DIR = ./obj
INC_DIR = ./inc
SRC_DIR = ./src
INC_COMMON = ./../TelemCommon/inc
SRC_COMMON = ./../TelemCommon/src
OBJ_COMM_DIR = ./../TelemLcd/obj

TARGET = lcdTelemProgram.rpi


CFLAGS = -Wall -I$(INC_DIR) -I$(INC_COMMON)
CFLAGS += `pkg-config --cflags --libs gtk+-3.0` -lrt
LDFLAGS =
LDFLAGS += `pkg-config --cflags --libs gtkmm-3.0`
#ONLY_FOR_OBJ = -c -MD
ONLY_FOR_OBJ = -c
CFLAGS_OBJ = -Wall -I$(INC_DIR) -I$(INC_COMMON)

OBJS = $(OBJ_DIR)/General.o $(OBJ_DIR)/graphicLcd.o $(OBJ_DIR)/Timer.o $(OBJ_DIR)/processLcd.o $(OBJ_DIR)/file.o $(OBJ_DIR)/simulation.o $(OBJ_DIR)/commFunctions.o $(OBJ_DIR)/posixShm.o $(OBJ_DIR)/buttons.o


#linking
#linking
#linking
$(TARGET)  :  $(OBJS)
	g++ $(CFLAGS) $(LDFLAGS) $(OBJS) -o $(TARGET)
#linking end
#linking end
#linking end



#making obj
#making obj
#making obj
$(OBJ_DIR)/General.o : $(SRC_DIR)/General.cpp $(INC_COMMON)/common.h $(INC_DIR)/General.h $(INC_DIR)/masterCommon.h
	g++ $(ONLY_FOR_OBJ) $(CFLAGS_OBJ) $(SRC_DIR)/General.cpp
	@mkdir -p $(OBJ_DIR)
	@mv General.o $(OBJ_DIR)

$(OBJ_DIR)/graphicLcd.o  :  $(SRC_DIR)/graphicLcd.cpp $(INC_COMMON)/common.h $(INC_DIR)/General.h $(INC_DIR)/Timer.h $(INC_DIR)/processLcd.h $(INC_DIR)/file.h $(INC_DIR)/simulation.h $(INC_DIR)/graphicLcd.h $(INC_DIR)/masterCommon.h
	g++ $(ONLY_FOR_OBJ) $(CFLAGS) $(LDFLAGS) $(SRC_DIR)/graphicLcd.cpp
	@mkdir -p $(OBJ_DIR)
	@mv graphicLcd.o $(OBJ_DIR)

$(OBJ_DIR)/Timer.o : $(SRC_DIR)/Timer.cpp $(INC_COMMON)/common.h $(INC_DIR)/Timer.h $(INC_DIR)/masterCommon.h
	g++ $(ONLY_FOR_OBJ) $(CFLAGS_OBJ) $(SRC_DIR)/Timer.cpp
	@mkdir -p $(OBJ_DIR)
	@mv Timer.o $(OBJ_DIR)

$(OBJ_DIR)/processLcd.o : $(SRC_DIR)/processLcd.cpp $(INC_COMMON)/commFunctions.h $(INC_COMMON)/common.h $(INC_DIR)/processLcd.h $(INC_DIR)/masterCommon.h
	g++ $(ONLY_FOR_OBJ) $(CFLAGS_OBJ) $(SRC_DIR)/processLcd.cpp
	@mkdir -p $(OBJ_DIR)
	@mv processLcd.o $(OBJ_DIR)

$(OBJ_DIR)/file.o : $(SRC_DIR)/file.cpp $(INC_COMMON)/common.h $(INC_DIR)/General.h $(INC_DIR)/file.h $(INC_DIR)/Timer.h $(INC_DIR)/masterCommon.h
	g++ $(ONLY_FOR_OBJ) $(CFLAGS_OBJ) $(SRC_DIR)/file.cpp
	@mkdir -p $(OBJ_DIR)
	@mv file.o $(OBJ_DIR)

$(OBJ_DIR)/commFunctions.o : $(SRC_COMMON)/commFunctions.cpp $(INC_COMMON)/commFunctions.h $(INC_COMMON)/common.h $(INC_DIR)/General.h $(INC_DIR)/file.h $(INC_DIR)/Timer.h $(INC_DIR)/masterCommon.h
	g++ $(ONLY_FOR_OBJ) $(CFLAGS_OBJ) $(SRC_COMMON)/commFunctions.cpp
	@mkdir -p $(OBJ_COMM_DIR)
	@mv commFunctions.o $(OBJ_COMM_DIR)

$(OBJ_DIR)/simulation.o : $(SRC_DIR)/simulation.cpp $(INC_COMMON)/common.h $(INC_DIR)/General.h $(INC_DIR)/file.h $(INC_DIR)/Timer.h $(INC_DIR)/simulation.h $(INC_DIR)/masterCommon.h
	g++ $(ONLY_FOR_OBJ) $(CFLAGS_OBJ) $(SRC_DIR)/simulation.cpp
	@mkdir -p $(OBJ_DIR)
	@mv simulation.o $(OBJ_DIR)

$(OBJ_DIR)/posixShm.o : $(SRC_DIR)/posixShm.cpp $(INC_COMMON)/common.h $(INC_DIR)/General.h $(INC_DIR)/file.h $(INC_DIR)/Timer.h $(INC_DIR)/simulation.h $(INC_DIR)/masterCommon.h $(INC_DIR)/posixShm.h
	g++ $(ONLY_FOR_OBJ) $(CFLAGS_OBJ) $(SRC_DIR)/posixShm.cpp
	@mkdir -p $(OBJ_DIR)
	@mv posixShm.o $(OBJ_DIR)

$(OBJ_DIR)/buttons.o : $(SRC_DIR)/buttons.cpp $(INC_COMMON)/common.h $(INC_DIR)/General.h $(INC_DIR)/Timer.h $(INC_DIR)/processLcd.h $(INC_DIR)/file.h $(INC_DIR)/simulation.h $(INC_DIR)/graphicLcd.h $(INC_DIR)/masterCommon.h
	g++ $(ONLY_FOR_OBJ) $(CFLAGS_OBJ) $(SRC_DIR)/buttons.cpp
	@mkdir -p $(OBJ_DIR)
	@mv buttons.o $(OBJ_DIR)

	
	
	
#making obj end
#making obj end
#making obj end



#-include $(OBJ_DIR)/*.d 


.PHONY: clean
clean:
	clear
	@echo Borrando todo ....
	@echo 
	@#rm -r *.o $(TARGET)
	@#rm -r $(OBJ_DIR) $(RPI_DIR)
	@rm -r obj
	@#rm -r bin
	@rm -f $(TARGET)  #Borra el target
	@rm -f *.o
	@rm -f *.d
	@echo Ariel: Telemetria Lcd - Todo borrado !!!!
	@echo 
	@echo 
