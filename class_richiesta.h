#include <iostream>
#include <sstream>
using namespace std;

class Richiesta
{
	private:
		// Dichiarazone attributi
		string id;
		string docente;
		string classe;
		string categoria;
		string data;
		int durataOre;
		string codiceAssociato;
	
	public:
		// -------------------Costruttori-------------------
		Richiesta()
		{
			id = "";
			docente = "";
			classe = "";
			categoria = "";
			data = "";
			durataOre = 0;
			codiceAssociato = "";
		}
		
		Richiesta(string i, string doc, string cl, string cat, string d, int dO)
		{
			id = i;
			docente = doc;
			classe = cl;
			categoria = cat;
			data = d;
			durataOre = dO;
			codiceAssociato = "";
		}
		
		Richiesta(string i, string doc, string cl, string cat, string d, int dO, string cA)
		{
			id = i;
			docente = doc;
			classe = cl;
			categoria = cat;
			data = d;
			durataOre = dO;
			codiceAssociato = cA;
		}
		// --------------------------------------------
		
		
		// -------------------Getter-------------------
		string getId()
		{
			return id;
		}
		string getDocente()
		{
			return docente;
		}
		
		string getClasse()
		{
			return classe;
		}
		
		string getCategoria()
		{
			return categoria;
		}
		
		string getData()
		{
			return data;
		}
		
		int getDurataOre()
		{
			return durataOre;
		}
		
		string getCodiceAssociato()
		{
			return codiceAssociato;
		}
		// --------------------------------------------
		
		
		// -------------------Setter-------------------
		void setId(string i)
		{
			id = i;
		}
		
		void setDocente(string d)
		{
			docente = d;
		}
		
		void setClasse(string c)
		{
			classe = c;
		}
		
		void setCategoria(string c)
		{
			categoria = c;
		}
		
		void setData(string d)
		{
			data = d;
		}
		
		void setDurataOre(int dO)
		{
			durataOre = dO;
		}
		
		void setCodiceAssociato(string cA)
		{
			codiceAssociato = cA;
		}
		// --------------------------------------------
		
		
		// ToString
		string toString()
		{
			stringstream ss;
			
			ss.clear();
			
			ss << "\nID: " << id << "\nDocente: " << docente << "\nClasse: " << classe << "\nCategoria: " << categoria << "\nData: " << data << "\nDurata (Ore): " << durataOre;
			
			return ss.str();
		}
};