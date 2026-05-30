all: client rclient1 rclient2 rserver

rclient1:
	gcc -c -Dmain=entry usrprg1.c
	gcc -o rclient1 usrprg1.o client.c 

rclient2:
	gcc -c -Dmain=entry usrprg2.c
	gcc -o rclient2 usrprg2.o client.c 
rserver:
	gcc -o reserver server.c
submission:
	gtar czvf prog5.tgz Makefile README client.c server.c usrprg1.c usrprg2.c
clean:
	rm *.o client rclient1 rclient2 rserver
