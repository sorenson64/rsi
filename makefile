alg1main : alg1.h alg1main.cpp
	g++ alg1main.cpp -o alg1main
alg2main : alg1.h alg2.h alg2main.cpp
	g++ alg2main.cpp -o alg2main
alg2demo :  alg2.h alg2demo.cpp
	g++ alg2demo.cpp -o alg2demo
alg2.h : ht.h smallprimes.h
	touch alg2.h
alg1.h : smallprimes.h
	touch alg1.h
btest : btest.cpp buchstab.h
	g++ btest.cpp -o btest -std=c++0x
rhotest : rhotest.cpp rho.h
	g++ rhotest.cpp -o rhotest -std=c++0x
httest : ht.h Primelist.h Bitvector.h util.h httest.cpp
	g++ httest.cpp -o httest -std=c++0x
htfasttest : htfast.h Primelist.h Bitvector.h util.h htfasttest.cpp
	g++ htfasttest.cpp -o htfasttest -std=c++0x
all : btest rhotest httest htfasttest alg2demo
