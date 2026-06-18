#!/bin/sh
make

R1=7.4
R2=15

./exampleWQ -m run1.mac -t 20
echo -n "En1MeV ${R1} ${R2} " >> En1Eff.txt
./neff >> En1Eff.txt
mv WQ.root En1R1${R1}R2${R2}.root

./exampleWQ -m run2.mac -t 20
echo -n "En2MeV ${R1} ${R2} " >> En2Eff.txt
./neff >> En2Eff.txt
mv WQ.root En2R1${R1}R2${R2}.root

./exampleWQ -m run3.mac -t 20
echo -n "En5MeV ${R1} ${R2} " >> En5Eff.txt
./neff >> En5Eff.txt
mv WQ.root En5R1${R1}R2${R2}.root

./exampleWQ -m run4.mac -t 20
echo -n "En8MeV ${R1} ${R2} " >> En8Eff.txt
./neff >> En8Eff.txt
mv WQ.root En8R1${R1}R2${R2}.root


    
	

