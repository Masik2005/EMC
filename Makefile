compil = gcc
flag = -Wall -Wextra -Wno-unused-variable -std=c11 -I.include/
directory = src/
object = obj/

ifeq ($(origin ADD_LUTIL), environment)
    flag += -lutil
endif

executableDirectory = console/
testDirectory = testFunction/

fullFlagMyTerm = -DCLRSCR -DGOTOXY -DGETSCREENSIZE -DSETFGCOLOR -DSETBGCOLOR -DSETDEFAULTCOLOR -DSETCURSORVISIBLE -DDELLINE -DPRINTCELL -DPRINTFLAGS -DPRINTDECODEDCOMMAND -DPRINTACCUMULATOR -DPRINTCOUNTERS -DPRINTTERM -DPRINTCOMMAND
fullFlagMyBigChars = -DBSSTRLEN -DBSPRINTA -DBCBOX -DBCSETBIGCHARSPOS -DBCBIGCHARSWRITE -DBCBIGCHARREAD
fullFlagMyReadkey = -DMYTERMRESTOREandSAVE -DRKREADVALUE -DRKMYTERMREGIME

#ОБЩИЕ СТАДИИ

.PHONY: display SimpleAssembler

display: 
	make clean
	mkdir -p $(executableDirectory)
	sudo $(compil) $(flag) mySimpleComputer/src/*.c myTerm/src/*.c myBigChars/src/*.c myBigChars/font/font.c myReadkey/*.c controlDevice/src/*.c display/src/*.c display/src/ellement/*.c -o $(executableDirectory)display -lncurses
	sudo ./$(executableDirectory)display

clean: 
	rm -rf $(executableDirectory)
	rm -rf $(object)
	rm -rf *.a

clang-format:
	make clean
	find . -type f \( -name "*.c" -o -name "*.h" \) -exec clang-format -i {} +

library:
	mkdir $(object)
	$(compil) $(flag) -c mySimpleComputer/src/mySimpleComputer.c -o $(object)/mySimpleComputer.o
	$(compil) $(flag) -c mySimpleComputer/src/mySimpleComputer_block2.c -o $(object)/mySimpleComputer_block2.o
	$(compil) $(flag) -c mySimpleComputer/src/mySimpleComputer_block3.c -o $(object)/mySimpleComputer_block3.o
	$(compil) $(flag) -c mySimpleComputer/src/mySimpleComputer_block4.c -o $(object)/mySimpleComputer_block4.o

	$(compil) $(flag) -c myTerm/src/myTerm_block1.c -o $(object)/myTerm_block1.o
	$(compil) $(flag) -c myTerm/src/myTerm_block2.c -o $(object)/myTerm_block2.o

	$(compil) $(flag) -c myBigChars/src/myBigChars_block1.c -o $(object)/myBigChars_block1.o
	$(compil) $(flag) -c myBigChars/font/font.c -o $(object)/font.o

	ar rcs library.a $(object)/*.o



#ЛАБОРАТОРНАЯ №2
base-mySimpleComputer:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) mySimpleComputer/$(directory)*.c $(testDirectory)/testMySimpleComputer.c -o $(executableDirectory)pr01

start-mySimpleComputer:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) mySimpleComputer/$(directory)*.c $(testDirectory)/testMySimpleComputer.c -o $(executableDirectory)pr01
	./$(executableDirectory)pr01

library-mySimpleComputer:
	mkdir $(object)
	$(compil) $(flag) -c mySimpleComputer/src/mySimpleComputer.c -o $(object)/mySimpleComputer.o
	$(compil) $(flag) -c mySimpleComputer/src/mySimpleComputer_block2.c -o $(object)/mySimpleComputer_block2.o
	$(compil) $(flag) -c mySimpleComputer/src/mySimpleComputer_block3.c -o $(object)/mySimpleComputer_block3.o
	$(compil) $(flag) -c mySimpleComputer/src/mySimpleComputer_block4.c -o $(object)/mySimpleComputer_block4.o
	ar rcs mySimpleComputer.a $(object)/*.o
	


#ЛАБОРАТОРНАЯ №3

base-myTerm:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) $(fullFlagMyTerm) myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole

start-myTerm:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) $(fullFlagMyTerm) myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

myTerm-mt_clrscr:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DCLRSCR myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

myTerm-mt_gotoXY:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DGOTOXY myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

myTerm-myTerm-mt_getscreensize:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DGETSCREENSIZE myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

myTerm-mt_setfgcolor:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DSETFGCOLOR myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

myTerm-mt_setbgcolor:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DSETBGCOLOR myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

myTerm-mt_setdefaultcolor:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DSETDEFAULTCOLOR myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

myTerm-mt_setcursorvisible:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DSETCURSORVISIBLE myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

myTerm-mt_delline:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DDELLINE myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

printCell:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DPRINTCELL myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

printFlags:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DPRINTFLAGS myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole 

printDecodedCommand:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DPRINTDECODEDCOMMAND myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

printAccumulator:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DPRINTACCUMULATOR myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

printCounters:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DPRINTCOUNTERS myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

printTerm:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DPRINTTERM myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

printCommand:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DPRINTCOMMAND myTerm/$(directory)*.c $(testDirectory)testMyTerm.c -o $(executableDirectory)/concole
	./$(executableDirectory)/concole

library-myTerm:
	mkdir $(object)
	$(compil) $(flag) -c myTerm/src/myTerm_block1.c -o $(object)/myTerm_block1.o
	$(compil) $(flag) -c myTerm/src/myTerm_block2.c -o $(object)/myTerm_block2.o
	ar rcs myTerm.a $(object)/*.o


#Лабораторная №4

base-myBigChars:
	mkdir -p $(executableDirectory)
	make myBigChars-font
	$(compil) $(flag) $(fullFlagMyBigChars) myBigChars/$(directory)*.c $(testDirectory)testMyBigChars.c -o $(executableDirectory)/concole2

start-myBigChars:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) $(fullFlagMyBigChars) myBigChars/$(directory)*.c $(testDirectory)testMyBigChars.c -o $(executableDirectory)/concole2
	./$(executableDirectory)/concole2

myBigChars-bc_strlen:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DBSSTRLEN myBigChars/$(directory)*.c $(testDirectory)testMyBigChars.c -o $(executableDirectory)/concole2
	./$(executableDirectory)concole2

myBigChars-bc_printA:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DBSPRINTA myBigChars/$(directory)*.c $(testDirectory)testMyBigChars.c -o $(executableDirectory)/concole2
	./$(executableDirectory)concole2

myBigChars-bc_box:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DBCBOX myBigChars/$(directory)*.c $(testDirectory)testMyBigChars.c -o $(executableDirectory)/concole2
	./$(executableDirectory)concole2

myBigChars-bc_setbigcharpos-bc_printbigchar:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DBCSETBIGCHARSPOS myBigChars/$(directory)*.c $(testDirectory)testMyBigChars.c -o $(executableDirectory)/concole2
	./$(executableDirectory)concole2

myBigChars-bc_bigcharwrite:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DBCBIGCHARSWRITE myBigChars/$(directory)*.c $(testDirectory)testMyBigChars.c -o $(executableDirectory)/concole2
	./$(executableDirectory)concole2

myBigChars-bc_bigcharread:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DBCBIGCHARREAD myBigChars/$(directory)*.c $(testDirectory)testMyBigChars.c -o $(executableDirectory)/concole2
	./$(executableDirectory)concole2

myBigChars-font:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) myBigChars/font/font.c myBigChars/$(directory)*.c -o $(executableDirectory)/font
	./$(executableDirectory)font

myBigChars-testFont:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) myBigChars/font/font.c myBigChars/font/fontMain.c myBigChars/$(directory)*.c -o $(executableDirectory)/font
	./$(executableDirectory)font
	make clean
	mkdir -p $(executableDirectory)
	$(compil) $(flag) myBigChars/font/testFont.c myBigChars/$(directory)*.c -o $(executableDirectory)/testFont
	sh myBigChars/font/checkBigFont.sh

library-myBigChars:
	mkdir $(object)
	$(compil) $(flag) -c myBigChars/src/myBigChars_block1.c -o $(object)/myBigChars_block1.o
	$(compil) $(flag) -c myBigChars/font/font.c -o $(object)/font.o
	ar rcs myBigChars.a $(object)/*.o




#ЛАБОРАТОРНАЯ №5

myReadkey-base:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) $(fullFlagMyReadkey) myReadkey/*.c $(testDirectory)/testMyReadkey.c -o $(executableDirectory)/concole3

myReadkey-start:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) $(fullFlagMyReadkey) myReadkey/*.c $(testDirectory)/testMyReadkey.c -o $(executableDirectory)/concole3
	./$(executableDirectory)/concole3

myReadkey-rk_readkey:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DRKREADKEY myReadkey/*.c  $(testDirectory)/testMyReadkey.c -o $(executableDirectory)/concole3
	./$(executableDirectory)/concole3

myReadkey-rk_mytermrestore-rk_mytermsave:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DMYTERMRESTOREandSAVE myReadkey/*.c $(testDirectory)/testMyReadkey.c -o $(executableDirectory)/concole3
	./$(executableDirectory)/concole3

myReadkey-rk_readvalue:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DRKREADVALUE myReadkey/*.c $(testDirectory)/testMyReadkey.c -o $(executableDirectory)/concole3
	./$(executableDirectory)/concole3

myReadkey-rk_mytermregime:
	mkdir -p $(executableDirectory)
	$(compil) $(flag) -DRKMYTERMREGIME myReadkey/*.c $(testDirectory)/testMyReadkey.c -o $(executableDirectory)/concole3
	./$(executableDirectory)/concole3


