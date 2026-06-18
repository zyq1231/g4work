#!/bin/sh
make



for En in 0.2 0.4 0.6 0.8 1.0 1.2 1.4 1.6 1.8 2.0 2.5 3.0 3.5 4.0 4.5 5.0 ;
do

sed -i "8c /gun/energy $En MeV" run1.mac
./exampleWQ -m run1.mac -t 15
echo -n "$En MeV " >> ./Single_energy_neutron_source/Eff.txt
./neff >> ./Single_energy_neutron_source/Eff.txt
mv WQ.root En$En.root
mv En$En.root ./Single_energy_neutron_source


done

#cp -r plot.c ./Single_energy_neutron_source
#cp -r devPlot.py ./Single_energy_neutron_source


    


