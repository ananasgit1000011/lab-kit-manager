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
		
		// Conta foglie
		int contaFoglieRic(nodo* h)
		{
			int tot=0;
			
			if(h != NULL)
			{
				tot = contaFoglieRic(h->getSx()) + contaFoglieRic(h->getDx());
				
				if(h->getSx()==NULL && h->getDx()==NULL)
					tot++;					// ho trovato una foglia e la conto
			}
			
			return tot;
		}
	
		// Conta e restituisce l'altezza dell'albero
		int contaLivelliRic(nodo* h)
		{
			if(h == NULL)
				return -1;
			else
				return 1 + max(contaLivelliRic(h->getSx()), contaLivelliRic(h->getDx()));
		}
		
		void stpIntervalloRic(nodo* h, int min, int max)
		{
			if(h!=NULL)
			{
				Kit aux = h->getDato;
				string cod = aux.getCodice();
				
				if(cod > min)
					stpIntervalloRic(h->getSx(), min, max);
					
				if(cod>=min && cod<=max)
					cout<<aux.toString()<<"\n";
				
				if(cod < max)
					stpIntervalloRic(h->getDx(), min, max);	
				}
			}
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
		
		// Conta foglie
		int contaFoglie()
		{
			return contaFoglieRic(head);
		}
		
		// Conta l'altezza dell'albero
		int contaLivelli()
		{
			return contaLivelliRic(head);
		}
		
		// Stampa i nodi dato un intervallo
		void stpIntervallo(int min, int max)
		{
			stpIntervalloRic(head, min, max);
		}
};


/*		PARTE C3

differenza tra thread e processo:	
il processo è un programma in esecuzione che possiede il suo spazio di memoria (data segment, codice, stack, heap). Se crash non trascina con se
gli altri perchè sono isolati. E' un'entità pesante da creare e gestire per il SO.
Il thread invece è un'entità di esecuzione interna al processo. Un processo può avere più thread che lavorano in parallelo. Solo leggeri
perchè condividono la memoria del processo padre.

Le risorse che potrebbero diventare condivise sarebbero la lista dei kit o il BST, perchè sarebbero le strutture che memorizzano i dati quindi devono essere condivise ai vari thread.
La race condition si verifica quando l'esito finale di un'operazione dipende dall'ordine non prevedibile con cui i thread accedono e modificano un dato comune.
Se il thread delle richieste e quello delle restituzioni leggono contemporaneamente che un Kit è DISPONIBILE, entrambi potrebbero provare a cambiare lo stato.
Senza controllo, potremmo trovarci con dati inconsistenti o perdite di aggiornamenti.
Per risolvere questo problema si rende necessaria la mutua esclusione: si tratta di garantire che un solo thread alla volta possa usare la risorsa; gli altri thread che 
arrivano dovranno attendere finché il primo non la rilascia.
Deadlock: avviene quando due o più thread si bloccano a vicenda in un'attesa infinita, perché ognuno possiede una risorsa necessaria all'altro.
	esempio: il thread A (Salvataggio) blocca il file dei log e aspetta di accedere al BST. Contemporaneamente, il thread B (Ricerca) ha bloccato il BST e aspetta di scrivere sul file dei log.
	Nessuno dei due potrà mai procedere.
Starvation: si verifica quando un thread non riesce mai ad ottenere le risorse di cui ha bisogno perché altri thread hanno priorità più alta o continuano a "scavalcarlo".
Il sistema continua a funzionare, ma quel thread specifico rimane fermo.
	esempio: se il sistema dà sempre la precedenza ai thread che gestiscono le "Restituzioni" rispetto a quelli che fanno "Statistiche", in un momento di grande affollamento il thread delle statistiche
	potrebbe non essere mai eseguito, restando in attesa.
