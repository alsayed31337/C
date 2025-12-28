mainDebug: files
	gcc -o bin/main main.c lib/*.c lib/*/*.c -pg -g -flto -Wall -Werror -Wno-unknown-pragmas -lraylib -lm -lGL -lpthread -ldl -lrt -lX11
mainProd: files
	gcc -O3 -W -s --data-sections -Os main.c lib/*.c lib/*/*.c -o bin/simptory -flto -lraylib -lm -lGL -lpthread -ldl -lrt -lX11
	strip bin/simptory
	upx --best bin/simptory
profile:
	gprof bin/main | gprof2dot | dot -Tpdf -o gmon.pdf
	gprof bin/main > gmon.txt
clean:
	rm gmon.*
files:
	rsync -a --delete static bin