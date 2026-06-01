#include <iostream>
#include "class_nodo.h"
using namespace std;

class BinTree
{
	private:
		// Dichiarazione attributo
		nodo *head;
		
		// Metodo per l'inserimento di un kit
		nodo *insBinRic(nodo *h, Kit d)
		{
			// Controllo se sono alla fine dell'albero
			if(h == NULL)
				return new nodo(d);
			
			// Memorizzo il kit a cui sta puntando h
			Kit aux = h -> getDato();
			
			// Controllo se codice e' piu' grande o piu' piccolo
			if(d.getCodice() < aux.getCodice())
				h -> setSx(insBinRic(h -> getSx(), d));
			else if(d.getCodice() > aux.getCodice())
				h -> setDx(insBinRic(h -> getDx(), d));
			
			return h;
		}
		
		void stpOSRic(nodo *h)
		{
			// Controllo se sono alla fine dell'albero
			if(h != NULL)
			{
				// Stampa parte sinistra dell'albero
				stpOSRic(h ->getSx());
				
				// Memorizzazione del kit puntato da h
				Kit aux = h -> getDato();
				
				// Stampa del kit
				cout << aux.toString() << "\n";
				
				// Stampa parte destra dell'albero
				stpOSRic(h -> getDx());
			}
		}
		
		bool ricRic(nodo *h, string c, int mot)
		{
			// Controllo di non essere alla fine dell'albero
			if(h)
			{
				// Memorizzo il kit puntato da h
				Kit aux = h -> getDato();
				
				// Controllo se ho trovato il codice
				if(aux.getCodice() == c)
				{
					// Controllo che stato devo inserire
					if(mot == 0) // Rendo non disponibile
					{
						aux.setStato("NON_DISPONIBILE");
					}
					else if(mot == 1) // Rendo disponibile
					{
						aux.setStato("DISPONIBILE");
					}
					else if(mot == 2) // Rendo in manutenzione
					{
						aux.setStato("IN_MANUTENZIONE");
					}
					
					// Modifica del dato puntato da h
					h -> setDato(aux);
					
					return true;
				}
				else
				{
					// Controllo se il codice e' piu' piccolo o piu' grande
					if(aux.getCodice() > c)
					{
						return ricRic(h -> getSx(), c, mot);
					}
					else
					{
						return ricRic(h -> getDx(), c, mot);
					}
				}
			}
			
			return false;
		}
	
	public:
		// Costruttore
		BinTree()
		{
			head = NULL;
		}
		
		// Inserimento di un nuovo kit
		void insBin(Kit d)
		{
			head = insBinRic(head, d);
		}
		
		// Stampa dell'albero
		void stampaOS()
		{
			stpOSRic(head);
		}
		
		// Ricerca e modifica dell'elemento
		bool ricercaKit(string d, int mot)
		{
			return ricRic(head, d, mot);
		}
};