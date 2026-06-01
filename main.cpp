#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <list>
#include "class_richiesta.h"
#include "class_BST.h"
using namespace std;

int menu()
{
	int r;
	
	// Richiesta azione da eseguire
	do
	{
		cout << "\nDigita:";
		cout << "\n0 - Esci";
		cout << "\n1 - Richiedi kit";
		cout << "\n2 - Restituisci kit";
		cout << "\n3 - Annullamento ultima operazione";
		cout << "\n4 - Scrittura su file";
		cout << "\n5 - Stampa kits";
		cout << "\n6 - Stampa richieste";
		cout << "\n7 - Stampa cronologia";
		cout << "\nValore: ";
		cin >> r;
	}while(r < 0 || r > 7);
	
	return r;
}

int main()
{
	// Dichiarazione variabili
	fstream fKits;
	fstream fRichieste;
	string rigaLetta;
	vector<string> righeSpazi;
	int pos;
	string codice, categoria, descrizione, stato;
	Kit auxK;
	BinTree kits;
	vector<Kit*> kitsCat;
	vector<Kit*>::iterator pV;
	int risp;
	string id, docente, classe, categoriaRichiesta, data, codiceAssociato;
	int durataOre;
	bool trovato;
	int iAux;
	string sAux;
	list<Richiesta*> richiesteAvvenute;
	list<Richiesta*> richiesteFallite;
	list<Richiesta*> restituzioniAvvenute;
	list<Richiesta*> restituzioniFallite; // FALLITO :)
	list<Richiesta*>::iterator pL;
	list<Richiesta*>::iterator pLAux;
	list<string>::iterator pS;
	Richiesta* pR;
	list<string> cronologia;
	
	// Apertura file di kits
	fKits.open("kits.json", ios::in);
	
	// Controllo apertura file
	if(!fKits)
	{
		cout << "\nErrore apertura file";
	}
	else
	{
		// Lettura riga
		while(fKits >> rigaLetta)
		{
			// Controllo tipo di dato da leggere
			if(rigaLetta == "\"codice\":")
			{
				// Estraggo solo il dato da leggere e lo memorizzo nella variabile codice
				fKits >> rigaLetta;
				rigaLetta = rigaLetta.substr(1, rigaLetta.size() - 3);
				codice = rigaLetta;
			}
			else if(rigaLetta == "\"descrizione\":")
			{
				// Controllo che abbia entrambe le virgolette
				fKits >> rigaLetta;
				pos = rigaLetta.find('"');
				rigaLetta = rigaLetta.substr(pos + 1, rigaLetta.size());
				pos = rigaLetta.find('"');
				
				// Se non ha entrambe le virgolette
				if(pos == -1)
				{
					// Memorizzo la riga letta
					righeSpazi.push_back(rigaLetta);
					
					// Memorizzo le righe fino a quand trovo la doppia virgoletta
					while(pos == -1)
					{
						fKits >> rigaLetta;
						pos = rigaLetta.find('"');
						righeSpazi.push_back(rigaLetta);
					}
					
					// Tolgo la doppia virgoletta
					righeSpazi.pop_back();
					rigaLetta = rigaLetta.substr(0, pos);
					righeSpazi.push_back(rigaLetta);
					
					rigaLetta = "";
					
					// Memorizzo nella variabile rigaLetta la stringa completa
					for(int i = 0; i < righeSpazi.size(); i++)
					{
						rigaLetta = rigaLetta + " " + righeSpazi[i];
					}
					
					rigaLetta = rigaLetta.substr(1, rigaLetta.size());
				}
				else
				{
					// Estraggo solo il dato da leggere
					rigaLetta = rigaLetta.substr(0, pos);
				}
				
				// Memorizzo la descrizione nella variabile
				descrizione = rigaLetta;
			}
			else if(rigaLetta == "\"categoria\":")
			{
				// Estraggo solo il dato effettivo e memorizzo la categoria nella sua variabile
				fKits >> rigaLetta;
				rigaLetta = rigaLetta.substr(1, rigaLetta.size() - 3);
				categoria = rigaLetta;
			}
			else if(rigaLetta == "\"stato\":")
			{
				// Estraggo solo il dato effettivo e memorizzo lo stato nella sua variabile
				fKits >> rigaLetta;
				rigaLetta = rigaLetta.substr(1, rigaLetta.size() - 2);
				stato = rigaLetta;
			}
			
			// Pulisco la lista di stringhe
			righeSpazi.clear();
			
			// Controllo di avere tutte le informazioni per creare il kit
			if(codice != "" && categoria != "" && descrizione != "" && stato != "")
			{
				// Setto le info per il kit
				auxK.setCodice(codice);
				auxK.setCategoria(categoria);
				auxK.setDescrizione(descrizione);
				auxK.setStato(stato);
				
				// Inserisco il kit nell'albero binario
				kits.insBin(auxK);
				
				// Inserisco il kit nel vector
				kitsCat.push_back(new Kit(codice, categoria, descrizione, stato));
				
				// Reset delle variabili
				codice = "";
				categoria = "";
				descrizione = "";
				stato = "";
			}
		}
		
		// Chiudo il file
		fKits.close();
	}
	
	do
	{
		// Lettura richiesta
		risp = menu();
		
		switch(risp)
		{
			case 0: // Fine del programma
				cout << "\nFine programma ;)";
				
				break;
			case 1: // Richiesta kit
				// Inserimento informazioni per la richiesta
				cout << "\nAggiunta";
				cout << "\nInformazioni richiesta:";
				cout << "\nID: ";
				cin >> id;
				cout << "Docente: ";
				cin >> docente;
				cout << "Classe: ";
				cin >> classe;
				cout << "Categoria: ";
				cin >> categoriaRichiesta;
				cout << "Data: ";
				cin >> data;
				cout << "Durata in ore: ";
				cin >> durataOre;
				
				trovato = false;
				
				// Cerco il kit disponibile nel vector kitsCat
				for(int i = 0; i < kitsCat.size() && trovato == false; i++)
				{
					if(kitsCat[i] -> getCategoria() == categoriaRichiesta)
					{
						if(kitsCat[i] -> getStato() == "DISPONIBILE")
						{
							// Modifico lo stato del kit
							trovato = true;
							kitsCat[i] -> setStato("NON_DISPONIBILE");
							codiceAssociato = kitsCat[i] -> getCodice();
							iAux = i;
						}
					}
				}
				
				// Controllo se ho trovato il kit
				if(trovato == false)
				{
					// Avviso della mancanza di kit
					cout << "\nNessun kit disponibile ora";
					
					// Aggiorno la lista richieste fallite
					richiesteFallite.push_back(new Richiesta(id, docente, classe, categoriaRichiesta, data, durataOre)); // SEI UN FALLITO :)
					
					// Aggiorno la cronologia
					cronologia.push_back("RICHIESTA_FALLITA");
				}
				else
				{
					// Modifico lo stato del kit nell'albero binario
					trovato = kits.ricercaKit(codiceAssociato, 0);
					
					// Controllo se lo stato del kit e' stato cambiato correttamente
					if(trovato == true)
					{
						// Avviso della richiesta avvenuta
						cout << "\nRichiesta registrata con successo\n";
						
						// Modifico la lista delle richieste avvenute
						richiesteAvvenute.push_back(new Richiesta(id, docente, classe, categoriaRichiesta, data, durataOre, codiceAssociato)); // NON SEI UN FALLITO :(
						
						// Cronologia modificata
						cronologia.push_back("RICHIESTA_AVVENUTA");
					}
					else
					{
						// Ritorno dello stato a disponibile nel vettore
						kitsCat[iAux] -> setStato("DISPONIBILE");
						
						// Avviso di errore
						cout << "\nErrore disponibilita'";
					}
				}
				
				break;
			case 2: // Restituzione kit
				// Informazioni restituzione
				cout << "\nRestituzione";
				cout << "\nInformazioni prestito:";
				cout << "\nID: ";
				cin >> id;
				
				// Inizializzazione itareatore inizio lista
				pL = richiesteAvvenute.begin();
				
				trovato = false;
				
				// Ricerca della richiesta
				while(trovato == false && pL != richiesteAvvenute.end())
				{
					// Ricerca dell'id della richiesta
					if((*pL) -> getId() == id)
					{
						trovato = true;
						
						// Memorizzazione del codice associato alla richiesta
						codiceAssociato = (*pL) -> getCodiceAssociato();
					}
					else
					{
						pL++;
					}
				}
				
				// ------- TAURIAN HA PARLATO DELL'AZIENDA -------
				
				// Controllo se esiste l'id indicato
				if(trovato == true)
				{
					trovato = false;
					
					// Ricerca kit nel vector
					for(int i = 0; i < kitsCat.size() && trovato == false; i++)
					{
						// Ricerca codice del kit
						if(kitsCat[i] -> getCodice() == codiceAssociato)
						{
							// Aggiornamento dello stato del kit
							kitsCat[i] -> setStato("DISPONIBILE");
							
							// Ricerca kit nell'albero e modifica dello stato
							if(kits.ricercaKit(codiceAssociato, 1))
								trovato = true;
							else
								cout << "\nErrore";
						}
					}
					
					// Aggiunta richiesta alle restituzioni avvenute
					restituzioniAvvenute.push_back(*pL);
					
					// Eliminazione della richiesta alle richieste avvenute
					richiesteAvvenute.erase(pL);
					
					// Aggiornamento della cronologia
					cronologia.push_back("RESTITUZIONE_AVVENUTA");
					
					// Avviso restituzione avvenuta
					cout << "\nRestituzione avvenuta con successo\n";
				}
				else
				{
					// Avviso id non trovato
					cout << "\nID non trovato nel catalogo delle richieste";
					
					// Aggiunta richiesta alle restituzioni fallite
					restituzioniFallite.push_back(*pL);
					
					// Aggiornamento della cronologia
					cronologia.push_back("RESTITUZIONE_FALLITA");
					
					// Avviso restituzione fallita
					cout << "\nRestituzione fallita con successo :)\n";
				}
				
				break;
			case 3: // Annullamento ultima operazione
				// Controllo se la cronologia e' vuota
				if(cronologia.empty())
				{
					// Avviso della cronologia vuota
					cout << "\nCronologia vuota\n";
					break;
				}
				
				// Lettura dell'ultimo elemento della cronologia
				sAux = cronologia.back();
				
				// Eliminazione ultimo elemento della cronologia
				cronologia.pop_back();
				
				// Controllo l'ultima azione eseguita
				if(sAux == "RICHIESTA_AVVENUTA")
				{
					// Lettura dell'ultima richiesta avvenuta
					pR = richiesteAvvenute.back();
					
					// Lettura del codice associato alla richiesta
					codiceAssociato = pR -> getCodiceAssociato();
					
					trovato = false;
					
					// Cerco codice nel vector kitsCat
					for(int i = 0; i < kitsCat.size() && trovato == false; i++)
					{
						if(kitsCat[i] -> getCodice() == codiceAssociato)
						{
							// Modifica dello stato del kit nel vector
							trovato = true;
							kitsCat[i] -> setStato("DISPONIBILE");
						}
					}
					
					// Modifica dello stato del kit nel BST
					kits.ricercaKit(codiceAssociato, 1);
					
					// Avviso di annullamento
					cout << "\nAnnullamento richiesta\n";
				}
				else if(sAux == "RICHIESTA_FALLITA")
				{
					// Eliminazione dell'ultimo elemento delle richieste fallite
					richiesteFallite.pop_back();
					
					// Avviso di annullamento
					cout << "\nAnnullamento richiesta\n";
				}
				else if(sAux == "RESTITUZIONE_AVVENUTA")
				{
					// Lettura ultimo elemento delle restituzioni avvenute
					pR = restituzioniAvvenute.back();
					
					// Lettura del codcie associato alla richiesta
					codiceAssociato = pR -> getCodiceAssociato();
					
					trovato = false;
					
					// Cerco codice nel vector kitsCat
					for(int i = 0; i < kitsCat.size() && trovato == false; i++)
					{
						if(kitsCat[i] -> getCodice() == codiceAssociato)
						{
							// Modifica dello stato del kit nel vector
							kitsCat[i] -> setStato("NON_DISPONIBILE");
							trovato = true;
						}
					}
					
					// Modifica dello stato del kit nel BST
					kits.ricercaKit(codiceAssociato, 0);
					
					// Avviso di annullamento
					cout << "\nAnnullamento restituzione\n";
				}
				else if(sAux == "RESTITUZIONE_FALLITA")
				{
					// Eliminazione ultimo elemento delle restituzioni fallite
					restituzioniFallite.pop_back();
					
					// Avviso di annullamento
					cout << "\nAnnullamento restituzione\n";
				}
				
				break;
			case 4: // Scrittura su file
				// Apertura file kits
				fKits.open("kits.json", ios::out);
				
				// Controllo apertura file
				if(!fKits)
				{
					cout << "\nErrore apertura file";
				}
				else
				{
					// Scrittura header
					fKits << "{";
					fKits << "\n  \"kits\": [";
					
					// Scrittura dati dei vari kits
					for(int i = 0; i < kitsCat.size(); i++)
					{
						fKits << "\n    {";
						fKits << "\n      \"codice\": \"" << kitsCat[i] -> getCodice() << "\",";
						fKits << "\n      \"categoria\": \"" << kitsCat[i] -> getCategoria() << "\",";
						fKits << "\n      \"descrizione\": \"" << kitsCat[i] -> getDescrizione() << "\",";
						fKits << "\n      \"stato\": \"" << kitsCat[i] -> getStato() << "\"";
						if(i == kitsCat.size() - 1)
							fKits << "\n    }";
						else
							fKits << "\n    },";
					}
					
					// Scrittura pedice
					fKits << "\n  ]";
					fKits << "\n}";
					
					// Chiusura file
					fKits.close();
				}
				
				// Apertura file richieste
				fRichieste.open("richieste.json", ios::out);
				
				// Controllo apertura file
				if(!fRichieste)
				{
					cout << "\nErrore apertura file";
				}
				else
				{
					// Scrittura header
					fRichieste << "{";
					fRichieste << "\n  \"richieste\": [";
					
					// Inizializzazione variabile per controllare di non essere all'ultimo elemento
					pLAux = richiesteAvvenute.end();
					pLAux--;
					
					// Scrittura dati delle varie richieste
					for(pL = richiesteAvvenute.begin(); pL != richiesteAvvenute.end(); pL++)
					{
						fRichieste << "\n    {";
						fRichieste << "\n      \"id\": \"" << (*pL) -> getId() << "\",";
						fRichieste << "\n      \"docente\": \"" << (*pL) -> getDocente() << "\",";
						fRichieste << "\n      \"classe\": \"" << (*pL) -> getClasse() << "\",";
						fRichieste << "\n      \"categoria\": \"" << (*pL) -> getCategoria() << "\"";
						fRichieste << "\n      \"data\": " << (*pL) -> getData() << "\",";
						fRichieste << "\n      \"durataOre\": " << (*pL) -> getDurataOre() << "\",";
						
						if(pL == pLAux)
							fRichieste << "\n    }";
						else
							fRichieste << "\n    },";
					}
					
					// Scrittura pedice
					fRichieste << "\n  ]";
					fRichieste << "\n}";
					
					// Chiusura file
					fRichieste.close();
				}
				
				break;
			case 5: // Stampa kits
				kits.stampaOS();
				
				break;
			case 6: // Stampa delle richieste avvenute
				iAux = 0;
				
				// Stampa delle richieste avvenute
				for(pL = richiesteAvvenute.begin(); pL != richiesteAvvenute.end(); pL++)
				{
					cout << "\nRichiesta " << iAux;
					cout << "\nID: " << (*pL) -> getId();
					cout << "\nDocente: " << (*pL) -> getDocente();
					cout << "\nClasse: " << (*pL) -> getClasse();
					cout << "\nCategoria: " << (*pL) -> getCategoria();
					cout << "\nData: " << (*pL) -> getData();
					cout << "\nDurata Ore: " << (*pL) -> getDurataOre();
					
					iAux++;
				}
				
				break;
			case 7:
				iAux = 0;
				
				// Stampa dei dati presenti nella cronologia
				for(pS = cronologia.begin(); pS != cronologia.end(); pS++)
				{
					cout << "\nOperazione " << iAux << ": " << (*pS);
					
					iAux++;
				}
				
				break;
			default:
				// Avviso errore
				cout << "\nErrore";
		}
	}while(risp != 0);
	
	return 0;
}