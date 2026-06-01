#include <iostream>
#include <sstream>
using namespace std;

class Kit
{
	private:
		// Dichiarazione attributi
		string codice;
		string categoria;
		string descrizione;
		string stato;
	
	public:
		// -------------------Costruttori-------------------
		Kit()
		{
			codice = "";
			categoria = "";
			descrizione = "";
			stato = "";
		}
		
		Kit(string cod, string cat, string d, string s)
		{
			codice = cod;
			categoria = cat;
			descrizione = d;
			stato = s;
		}
		// --------------------------------------------
		
		// -------------------Getter-------------------
		string getCodice()
		{
			return codice;
		}
		
		string getCategoria()
		{
			return categoria;
		}
		
		string getDescrizione()
		{
			return descrizione;
		}
		
		string getStato()
		{
			return stato;
		}
		// --------------------------------------------
		
		
		// -------------------Setter-------------------
		void setCodice(string c)
		{
			codice = c;
		}
		
		void setCategoria(string c)
		{
			categoria = c;
		}
		
		void setDescrizione(string d)
		{
			descrizione = d;
		}
		
		void setStato(string s)
		{
			stato = s;
		}
		// --------------------------------------------
		
		
		// ToString
		string toString()
		{
			stringstream ss;
			
			ss.clear();
			
			ss << "\nCodice: " << codice << "\nCategoria: " << categoria << "\nDescrizione: " << descrizione << "\nStato: " << stato;
			
			return ss.str();
		}
		
		// Ridefinizione operatore =
		Kit operator=(const Kit &k)
		{
			codice = k.codice;
			categoria = k.categoria;
			descrizione = k.descrizione;
			stato = k.stato;
			
			return *this;
		}
};