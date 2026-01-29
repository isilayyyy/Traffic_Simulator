#include "Fahrzeug.h"
#include "PKW.h"
#include "Verhalten.h"
#include "Streckende.h"

Verhalten::Verhalten(Weg& w1): p_Weg(w1){

}

Verhalten::~Verhalten() {

}

double Verhalten::dStrecke(Fahrzeug& fhrzg, double Zeitintervall) //fahren bu methodu inherite liyor parken ise override liyor
{

	bool flag = true;//flag false olursa sollama yapabilir!
	if(p_Weg.getUeberholverbot()!=1)
		{flag = false;}//eğer sollama yasağı yoksa flag false olur


	// kendi aracımızın listedeki  pozisyonunu bul
	vertagt::VListe<std::unique_ptr<Fahrzeug>>* liste = p_Weg.getpFahrzeuge();
    auto it = liste->begin();
    while (it != liste->end())
    {
    	if ((*it)->getID() == fhrzg.getID())
            break;
        ++it;
    }


    //önündeki aracı buluyo
    if (it != liste->begin())
    {
    	auto itVorne = std::prev(it);//önde benzin olmayan araba var mı diye bak
    	while((*itVorne)->getTankeninhalt() == 0 && itVorne != liste->begin()){
    		itVorne = std::prev(itVorne);
    	}
    	if((*itVorne)->getTankeninhalt() == 0 || (*itVorne)->getAbschnittStrecke() == 0){
    		flag = false;//sollama yapabilir
    	}

    	//sollama yasağı varsa ve önünde hareket eden araç varsa
        if (flag && fhrzg.dGeschwindigkeit() * Zeitintervall >= itVorne->get()->getAbschnittStrecke()-fhrzg.getAbschnittStrecke())
        {
            return itVorne->get()->getAbschnittStrecke()-fhrzg.getAbschnittStrecke();
        }
    }
    //sollama yoksa dümdüz gider
    if (fhrzg.dGeschwindigkeit() * Zeitintervall
        < p_Weg.getLaenge() - fhrzg.getAbschnittStrecke())
    {
        return fhrzg.dGeschwindigkeit() * Zeitintervall;
    }
    else
    {
        throw Streckenende(p_Weg, fhrzg);
    }
}


Weg& Verhalten::getWeg(){

	return p_Weg;


}
